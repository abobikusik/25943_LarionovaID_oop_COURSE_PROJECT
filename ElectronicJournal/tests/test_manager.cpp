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

    TEST_F(JournalManagerFixture, AddGradeThrowsOnNonExistentStudentOrSubject)
    {
        EXPECT_THROW(manager.add_grade(999, oop_id, 5.0, "2026-11-01"), std::invalid_argument);
        EXPECT_THROW(manager.add_grade(irina_id, 999, 5.0, "2026-11-01"), std::invalid_argument);
        EXPECT_THROW(manager.add_grade(irina_id, oop_id, 6.0, "2026-11-01"), std::invalid_argument);
    }

    TEST_F(JournalManagerFixture, DeleteStudentCascadesGrades)
    {
        EXPECT_EQ(manager.get_all_grades().size(), 5u);

        bool deleted = manager.delete_student(irina_id);
        EXPECT_TRUE(deleted);
        EXPECT_EQ(manager.find_student(irina_id), nullptr);
        EXPECT_EQ(manager.get_all_students().size(), 2u);

        // Irina had 2 grades and should end up with 3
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

        // Empty selections and non-existent Ids return 0.0
        EXPECT_DOUBLE_EQ(manager.get_student_avg_grade(999), 0.0);
        EXPECT_DOUBLE_EQ(manager.get_student_subject_avg_grade(maria_id, math_id), 0.0);
        EXPECT_DOUBLE_EQ(manager.get_group_avg_grade("00000"), 0.0);
    }

    TEST_F(JournalManagerFixture, StudentsRankingSortedDescending)
    {
        std::vector<std::pair<Student, double>> ranking = manager.get_students_ranking();
        ASSERT_EQ(ranking.size(), 3u);

        // Maria (5.0) -> Irina (4.5) -> Alex (3.5)
        EXPECT_EQ(ranking[0].first.get_id(), maria_id);
        EXPECT_DOUBLE_EQ(ranking[0].second, 5.0);

        EXPECT_EQ(ranking[1].first.get_id(), irina_id);
        EXPECT_DOUBLE_EQ(ranking[1].second, 4.5);

        EXPECT_EQ(ranking[2].first.get_id(), alex_id);
        EXPECT_DOUBLE_EQ(ranking[2].second, 3.5);
    }
}