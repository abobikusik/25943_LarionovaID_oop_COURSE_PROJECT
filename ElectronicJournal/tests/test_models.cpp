#include <memory>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <vector>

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

    TEST_F(ModelsFixture, EntityIsAbstractAndPolymorphic)
    {
        static_assert(std::is_abstract_v<Entity>, "Entity must be an abstract base class");

        std::vector<std::unique_ptr<Entity>> entities;
        entities.push_back(std::make_unique<Student>(1, "Ларионова Ирина", "25943"));
        entities.push_back(std::make_unique<Subject>(2, "ООП", 144));

        EXPECT_EQ(entities[0]->get_id(), 1);
        EXPECT_EQ(entities[0]->get_type(), "Student");
        EXPECT_NE(entities[0]->to_string().find("Ларионова Ирина"), std::string::npos);
        EXPECT_NE(entities[0]->to_string().find("25943"), std::string::npos);

        EXPECT_EQ(entities[1]->get_id(), 2);
        EXPECT_EQ(entities[1]->get_type(), "Subject");
        EXPECT_NE(entities[1]->to_string().find("ООП"), std::string::npos);
        EXPECT_NE(entities[1]->to_string().find("144"), std::string::npos);
    }

    TEST_F(ModelsFixture, DefaultConstructorsProduceValidPositiveIds)
    {
        Student s;
        EXPECT_GT(s.get_id(), 0);

        Subject sub;
        EXPECT_GT(sub.get_id(), 0);
        EXPECT_GT(sub.get_hours(), 0);

        Grade g;
        EXPECT_GT(g.get_id(), 0);
        EXPECT_GT(g.get_student_id(), 0);
        EXPECT_GT(g.get_subject_id(), 0);
    }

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
        EXPECT_THROW(Student(0, "Тест", "25943"), std::invalid_argument);
        EXPECT_THROW(Student(-1, "Тест", "25943"), std::invalid_argument);
        EXPECT_THROW(default_student.set_id(0), std::invalid_argument);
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

        EXPECT_THROW(Subject(0, "Физика", 100), std::invalid_argument);
        EXPECT_THROW(Subject(-2, "Физика", 100), std::invalid_argument);
        EXPECT_THROW(Subject(3, "Физика", 0), std::invalid_argument);
        EXPECT_THROW(default_subject.set_id(0), std::invalid_argument);
        EXPECT_THROW(default_subject.set_name(""), std::invalid_argument);
        EXPECT_THROW(default_subject.set_hours(0), std::invalid_argument);
        EXPECT_THROW(default_subject.set_hours(-10), std::invalid_argument);
    }

    TEST_F(ModelsFixture, GradeGettersAndBoundaryValues)
    {
        EXPECT_EQ(default_grade.get_id(), 10);
        EXPECT_EQ(default_grade.get_student_id(), 1);
        EXPECT_EQ(default_grade.get_subject_id(), 2);
        EXPECT_DOUBLE_EQ(default_grade.get_value(), 4.5);
        EXPECT_EQ(default_grade.get_date(), "2026-10-15");

        // Boundary values of the range [0, 5]
        EXPECT_NO_THROW(default_grade.set_value(0.0));
        EXPECT_DOUBLE_EQ(default_grade.get_value(), 0.0);

        EXPECT_NO_THROW(default_grade.set_value(5.0));
        EXPECT_DOUBLE_EQ(default_grade.get_value(), 5.0);

        // Out of range and non-positive IDs (id > 0 required)
        EXPECT_THROW(default_grade.set_value(-0.01), std::invalid_argument);
        EXPECT_THROW(default_grade.set_value(5.01), std::invalid_argument);
        EXPECT_THROW(Grade(0, 1, 2, 4.0, "2026-10-15"), std::invalid_argument);
        EXPECT_THROW(Grade(1, 0, 2, 4.0, "2026-10-15"), std::invalid_argument);
        EXPECT_THROW(Grade(1, 1, 0, 4.0, "2026-10-15"), std::invalid_argument);
        EXPECT_THROW(default_grade.set_id(0), std::invalid_argument);
        EXPECT_THROW(default_grade.set_id(-1), std::invalid_argument);
        EXPECT_THROW(default_grade.set_student_id(0), std::invalid_argument);
        EXPECT_THROW(default_grade.set_student_id(-1), std::invalid_argument);
        EXPECT_THROW(default_grade.set_subject_id(0), std::invalid_argument);
        EXPECT_THROW(default_grade.set_subject_id(-1), std::invalid_argument);
    }
}