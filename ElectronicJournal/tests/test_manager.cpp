#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include <gtest/gtest.h>

#include "core/JournalManager.h"

namespace journal
{
    class JournalManagerFixture : public ::testing::Test
    {
    protected:
        JournalManager manager;

        int irina_id = 0;
        int alex_id = 0;
        int maria_id = 0;

        int oop_id = 0;
        int math_id = 0;

        void SetUp() override
        {
            irina_id = manager.add_student("Ларионова Ирина", "25943").get_id();
            alex_id = manager.add_student("Иванов Алексей", "25943").get_id();
            maria_id = manager.add_student("Петрова Мария", "25941").get_id();

            oop_id = manager.add_subject("ООП", 144).get_id();
            math_id = manager.add_subject("Математический анализ", 180).get_id();

            // Irina: (5.0 + 4.0) / 2 = 4.5
            manager.add_grade(irina_id, oop_id, 5.0, "2026-10-10");
            manager.add_grade(irina_id, math_id, 4.0, "2026-10-12");

            // Alex: (3.0 + 4.0) / 2 = 3.5
            manager.add_grade(alex_id, oop_id, 3.0, "2026-10-10");
            manager.add_grade(alex_id, math_id, 4.0, "2026-10-12");

            // Maria: 5.0
            manager.add_grade(maria_id, oop_id, 5.0, "2026-10-11");
        }
    };

    TEST_F(JournalManagerFixture, AutoIncrementAndFindOperations)
    {
        EXPECT_EQ(irina_id, 1);
        EXPECT_EQ(alex_id, 2);
        EXPECT_EQ(maria_id, 3);

        const Student *found_student = manager.find_student(alex_id);
        ASSERT_NE(found_student, nullptr);
        EXPECT_EQ(found_student->get_name(), "Иванов Алексей");
        EXPECT_EQ(manager.find_student(999), nullptr);

        const Subject *found_subject = manager.find_subject(oop_id);
        ASSERT_NE(found_subject, nullptr);
        EXPECT_EQ(found_subject->get_name(), "ООП");
        EXPECT_EQ(manager.find_subject(999), nullptr);
    }

    TEST_F(JournalManagerFixture, AddAndUpdateValidation)
    {
        EXPECT_THROW(manager.add_student("", "25943"), std::invalid_argument);
        EXPECT_THROW(manager.add_student("Сидоров", ""), std::invalid_argument);
        EXPECT_THROW(manager.add_subject("", 100), std::invalid_argument);
        EXPECT_THROW(manager.add_subject("Физика", 0), std::invalid_argument);
        EXPECT_THROW(manager.add_subject("Физика", -20), std::invalid_argument);

        EXPECT_TRUE(manager.update_student(irina_id, "Ларионова И.Д.", "25944"));
        const Student *updated_student = manager.find_student(irina_id);
        ASSERT_NE(updated_student, nullptr);
        EXPECT_EQ(updated_student->get_name(), "Ларионова И.Д.");
        EXPECT_EQ(updated_student->get_group(), "25944");

        EXPECT_FALSE(manager.update_student(999, "Несуществующий", "25943"));
        EXPECT_THROW(manager.update_student(irina_id, "", "25944"), std::invalid_argument);

        EXPECT_TRUE(manager.update_subject(oop_id, "Современное ООП", 180));
        const Subject *updated_subject = manager.find_subject(oop_id);
        ASSERT_NE(updated_subject, nullptr);
        EXPECT_EQ(updated_subject->get_name(), "Современное ООП");
        EXPECT_EQ(updated_subject->get_hours(), 180);

        EXPECT_FALSE(manager.update_subject(999, "Несуществующий", 100));
        EXPECT_THROW(manager.update_subject(oop_id, "Современное ООП", 0), std::invalid_argument);
    }

    TEST_F(JournalManagerFixture, AddGradeThrowsOnInvalidArguments)
    {
        EXPECT_THROW(manager.add_grade(999, oop_id, 5.0, "2026-11-01"), std::invalid_argument);
        EXPECT_THROW(manager.add_grade(irina_id, 999, 5.0, "2026-11-01"), std::invalid_argument);
        EXPECT_THROW(manager.add_grade(irina_id, oop_id, 6.0, "2026-11-01"), std::invalid_argument);
        EXPECT_THROW(manager.add_grade(irina_id, oop_id, -0.5, "2026-11-01"), std::invalid_argument);
    }

    TEST_F(JournalManagerFixture, DeleteStudentCascadesGrades)
    {
        EXPECT_EQ(manager.get_all_grades().size(), 5u);

        bool deleted = manager.delete_student(irina_id);
        EXPECT_TRUE(deleted);
        EXPECT_EQ(manager.find_student(irina_id), nullptr);
        EXPECT_EQ(manager.get_all_students().size(), 2u);

        // Irina had 2 grades, so 3 grades should remain
        EXPECT_EQ(manager.get_all_grades().size(), 3u);
        EXPECT_TRUE(manager.get_grades_by_student(irina_id).empty());

        // Attempting to delete a non-existent student again returns false
        EXPECT_FALSE(manager.delete_student(irina_id));
    }

    TEST_F(JournalManagerFixture, DeleteSubjectCascadesGrades)
    {
        bool deleted = manager.delete_subject(oop_id);
        EXPECT_TRUE(deleted);
        EXPECT_EQ(manager.find_subject(oop_id), nullptr);
        EXPECT_EQ(manager.get_all_subjects().size(), 1u);

        // There were 3 grades for OOP; 2 should remain for Calculus
        EXPECT_EQ(manager.get_all_grades().size(), 2u);
        EXPECT_FALSE(manager.delete_subject(oop_id));
    }

    TEST_F(JournalManagerFixture, DeleteSingleGrade)
    {
        std::vector<Grade> irina_grades = manager.get_grades_by_student(irina_id);
        ASSERT_EQ(irina_grades.size(), 2u);

        int target_grade_id = irina_grades[0].get_id();
        EXPECT_TRUE(manager.delete_grade(target_grade_id));
        EXPECT_EQ(manager.get_all_grades().size(), 4u);
        EXPECT_FALSE(manager.delete_grade(target_grade_id));
    }

    TEST_F(JournalManagerFixture, FilterGradesByStudentAndSubject)
    {
        std::vector<Grade> filtered = manager.get_grades_by_student_and_subject(irina_id, math_id);
        ASSERT_EQ(filtered.size(), 1u);
        EXPECT_DOUBLE_EQ(filtered[0].get_value(), 4.0);

        std::vector<Grade> empty_filtered = manager.get_grades_by_student_and_subject(maria_id, math_id);
        EXPECT_TRUE(empty_filtered.empty());
    }

    TEST_F(JournalManagerFixture, AveragesCalculationAndEmptyCases)
    {
        EXPECT_DOUBLE_EQ(manager.get_student_avg_grade(irina_id), 4.5);
        EXPECT_DOUBLE_EQ(manager.get_student_subject_avg_grade(irina_id, oop_id), 5.0);

        // Group 25943: Irina (5.0, 4.0) and Alex (3.0, 4.0) -> 16.0 / 4 = 4.0
        EXPECT_DOUBLE_EQ(manager.get_group_avg_grade("25943"), 4.0);

        // Overall: (5.0 + 4.0 + 3.0 + 4.0 + 5.0) / 5 = 4.2
        EXPECT_DOUBLE_EQ(manager.get_overall_avg_grade(), 4.2);

        // Empty selections and non-existent IDs return 0.0
        JournalManager empty_manager;
        EXPECT_DOUBLE_EQ(empty_manager.get_overall_avg_grade(), 0.0);
        EXPECT_DOUBLE_EQ(manager.get_student_avg_grade(999), 0.0);
        EXPECT_DOUBLE_EQ(manager.get_student_subject_avg_grade(maria_id, math_id), 0.0);
        EXPECT_DOUBLE_EQ(manager.get_group_avg_grade("00000"), 0.0);
    }

    TEST_F(JournalManagerFixture, StudentsRankingSortedDescending)
    {
        int newcomer_id = manager.add_student("Новиков Дмитрий", "25943").get_id();

        std::vector<std::pair<Student, double>> ranking = manager.get_students_ranking();
        ASSERT_EQ(ranking.size(), 4u);

        // Maria (5.0) -> Irina (4.5) -> Alex (3.5) -> Dmitry (0.0)
        EXPECT_EQ(ranking[0].first.get_id(), maria_id);
        EXPECT_DOUBLE_EQ(ranking[0].second, 5.0);

        EXPECT_EQ(ranking[1].first.get_id(), irina_id);
        EXPECT_DOUBLE_EQ(ranking[1].second, 4.5);

        EXPECT_EQ(ranking[2].first.get_id(), alex_id);
        EXPECT_DOUBLE_EQ(ranking[2].second, 3.5);

        EXPECT_EQ(ranking[3].first.get_id(), newcomer_id);
        EXPECT_DOUBLE_EQ(ranking[3].second, 0.0);
    }

    TEST_F(JournalManagerFixture, PolymorphicActionHistoryTracking)
    {
        JournalManager empty_manager;
        EXPECT_TRUE(empty_manager.get_action_history().empty());
        EXPECT_TRUE(empty_manager.get_last_action().empty());

        // SetUp added 3 students and 2 subjects = 5 polymorphic log entries
        const auto &initial_history = manager.get_action_history();
        ASSERT_EQ(initial_history.size(), 5u);
        EXPECT_NE(initial_history[0].find("[Student #1]"), std::string::npos);
        EXPECT_NE(initial_history[3].find("[Subject #1]"), std::string::npos);
        EXPECT_EQ(manager.get_last_action(), initial_history.back());

        // Update and delete operations append entries for both entity types
        manager.update_student(alex_id, "Иванов А.С.", "25942");
        EXPECT_EQ(manager.get_action_history().size(), 6u);
        EXPECT_NE(manager.get_last_action().find("[Student #2]"), std::string::npos);
        EXPECT_NE(manager.get_last_action().find("Иванов А.С."), std::string::npos);

        manager.update_subject(math_id, "Высшая математика", 216);
        EXPECT_EQ(manager.get_action_history().size(), 7u);
        EXPECT_NE(manager.get_last_action().find("[Subject #2]"), std::string::npos);
        EXPECT_NE(manager.get_last_action().find("Высшая математика"), std::string::npos);

        manager.delete_student(maria_id);
        EXPECT_EQ(manager.get_action_history().size(), 8u);
        EXPECT_NE(manager.get_last_action().find("[Student #3]"), std::string::npos);

        manager.delete_subject(oop_id);
        EXPECT_EQ(manager.get_action_history().size(), 9u);
        EXPECT_NE(manager.get_last_action().find("[Subject #1]"), std::string::npos);
    }
}