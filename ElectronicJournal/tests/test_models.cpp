#include <stdexcept>
#include <string>

#include <gtest/gtest.h>

#include "models/Entity.h"
#include "models/Grade.h"
#include "models/Student.h"
#include "models/Subject.h"

namespace journal
{
    class ModelsFixture : public ::testing::Test
    {
    protected:
        Student default_student;
        Subject default_subject;
        Grade default_grade;

        void SetUp() override
        {
            default_student = Student(1, "Ларионова Ирина", "25943");
            default_subject = Subject(2, "ООП", 144);
            default_grade = Grade(10, 1, 2, 4.5, "2026-10-15");
        }
    };

    TEST_F(ModelsFixture, StudentGettersAndSetters)
    {
        EXPECT_EQ(default_student.get_id(), 1);
        EXPECT_EQ(default_student.get_name(), "Ларионова Ирина");
        EXPECT_EQ(default_student.get_group(), "25943");

        default_student.set_id(5);
        default_student.set_name("Иванов Алексей");
        default_student.set_group("25941");

        EXPECT_EQ(default_student.get_id(), 5);
        EXPECT_EQ(default_student.get_name(), "Иванов Алексей");
        EXPECT_EQ(default_student.get_group(), "25941");
    }

    TEST_F(ModelsFixture, StudentValidationThrowsOnInvalidInput)
    {
        EXPECT_THROW(Student(-1, "Тест", "25943"), std::invalid_argument);
        EXPECT_THROW(default_student.set_id(-5), std::invalid_argument);
        EXPECT_THROW(default_student.set_name(""), std::invalid_argument);
        EXPECT_THROW(default_student.set_group(""), std::invalid_argument);
    }

    TEST_F(ModelsFixture, SubjectGettersAndValidation)
    {
        EXPECT_EQ(default_subject.get_id(), 2);
        EXPECT_EQ(default_subject.get_name(), "ООП");
        EXPECT_EQ(default_subject.get_hours(), 144);

        default_subject.set_hours(72);
        EXPECT_EQ(default_subject.get_hours(), 72);

        EXPECT_THROW(Subject(-2, "Физика", 100), std::invalid_argument);
        EXPECT_THROW(default_subject.set_name(""), std::invalid_argument);
        EXPECT_THROW(default_subject.set_hours(-10), std::invalid_argument);
    }

    TEST_F(ModelsFixture, GradeGettersAndBoundaryValues)
    {
        EXPECT_EQ(default_grade.get_id(), 10);
        EXPECT_EQ(default_grade.get_student_id(), 1);
        EXPECT_EQ(default_grade.get_subject_id(), 2);
        EXPECT_DOUBLE_EQ(default_grade.get_value(), 4.5);
        EXPECT_EQ(default_grade.get_date(), "2026-10-15");

        // Values ​​of the range [0, 5]
        EXPECT_NO_THROW(default_grade.set_value(0.0));
        EXPECT_DOUBLE_EQ(default_grade.get_value(), 0.0);

        EXPECT_NO_THROW(default_grade.set_value(5.0));
        EXPECT_DOUBLE_EQ(default_grade.get_value(), 5.0);

        // Out of range and negative IDs
        EXPECT_THROW(default_grade.set_value(-0.01), std::invalid_argument);
        EXPECT_THROW(default_grade.set_value(5.01), std::invalid_argument);
        EXPECT_THROW(default_grade.set_id(-1), std::invalid_argument);
        EXPECT_THROW(default_grade.set_student_id(-1), std::invalid_argument);
        EXPECT_THROW(default_grade.set_subject_id(-1), std::invalid_argument);
    }
}