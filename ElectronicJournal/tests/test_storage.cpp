#include <cstdio>
#include <fstream>
#include <stdexcept>
#include <string>

#include <gtest/gtest.h>

#include "core/JournalManager.h"
#include "storage/JsonStorage.h"

namespace journal
{
    class JsonStorageFixture : public ::testing::Test
    {
    protected:
        JsonStorage storage;
        JournalManager original_manager;
        const std::string test_file = "gtest_journal_temp.json";

        void SetUp() override
        {
            int s1 = original_manager.add_student("Ларионова Ирина", "25943").get_id();
            int s2 = original_manager.add_student("Петрова Мария", "25941").get_id();
            int sub1 = original_manager.add_subject("ООП", 144).get_id();

            original_manager.add_grade(s1, sub1, 5.0, "2026-10-10");
            original_manager.add_grade(s2, sub1, 4.5, "2026-10-11");
        }

        void TearDown() override
        {
            std::remove(test_file.c_str());
        }
    };

    TEST_F(JsonStorageFixture, SaveAndLoadPreservesDataAndCounters)
    {
        ASSERT_NO_THROW(storage.save(original_manager, test_file));

        JournalManager restored_manager;
        ASSERT_NO_THROW(storage.load(restored_manager, test_file));

        EXPECT_EQ(restored_manager.get_all_students().size(), 2u);
        EXPECT_EQ(restored_manager.get_all_subjects().size(), 1u);
        EXPECT_EQ(restored_manager.get_all_grades().size(), 2u);

        EXPECT_EQ(restored_manager.get_next_student_id(), 3);
        EXPECT_EQ(restored_manager.get_next_subject_id(), 2);
        EXPECT_EQ(restored_manager.get_next_grade_id(), 3);

        const Student *restored_irina = restored_manager.find_student(1);
        ASSERT_NE(restored_irina, nullptr);
        EXPECT_EQ(restored_irina->get_name(), "Ларионова Ирина");
        EXPECT_EQ(restored_irina->get_group(), "25943");

        // After loading, the next student should get ID = 3 and log polymorphically
        int next_id = restored_manager.add_student("Новый Студент", "25943").get_id();
        EXPECT_EQ(next_id, 3);
        EXPECT_NE(restored_manager.get_last_action().find("[Student #3]"), std::string::npos);
    }

    TEST_F(JsonStorageFixture, LoadReplacesExistingManagerState)
    {
        ASSERT_NO_THROW(storage.save(original_manager, test_file));

        JournalManager target_manager;
        target_manager.add_student("Старый Студент", "00000");
        target_manager.add_subject("Старый Предмет", 36);

        ASSERT_NO_THROW(storage.load(target_manager, test_file));

        EXPECT_EQ(target_manager.get_all_students().size(), 2u);
        EXPECT_EQ(target_manager.get_all_subjects().size(), 1u);
        EXPECT_EQ(target_manager.get_all_grades().size(), 2u);
    }

    TEST_F(JsonStorageFixture, LoadNonExistentFileThrowsRuntimeError)
    {
        JournalManager target;
        EXPECT_THROW(storage.load(target, "non_existent_file_12345.json"), std::runtime_error);
    }

    TEST_F(JsonStorageFixture, SaveToInvalidPathThrowsRuntimeError)
    {
        EXPECT_THROW(storage.save(original_manager, "/non_existent_dir_xyz/data.json"), std::runtime_error);
    }

    TEST_F(JsonStorageFixture, LoadCorruptedJsonThrowsRuntimeError)
    {
        std::ofstream broken(test_file);
        broken << "{ \"students\": [ { broken_json ";
        broken.close();

        JournalManager target;
        EXPECT_THROW(storage.load(target, test_file), std::runtime_error);
    }

    TEST_F(JsonStorageFixture, LoadJsonWithInvalidEntityDataThrows)
    {
        std::ofstream invalid_data(test_file);
        invalid_data << R"({
            "next_student_id": 2,
            "next_subject_id": 1,
            "next_grade_id": 1,
            "students": [
                { "id": 0, "name": "Невалидный ID", "group": "25943" }
            ],
            "subjects": [],
            "grades": []
        })";
        invalid_data.close();

        JournalManager target;
        EXPECT_THROW(storage.load(target, test_file), std::exception);
    }
}