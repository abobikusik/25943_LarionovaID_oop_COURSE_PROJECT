#include "Grade.h"
#include "Validation.h"

namespace journal
{
    Grade::Grade(int new_id, int new_student_id, int new_subject_id, double new_value, const std::string &new_date)
    {
        set_id(new_id);
        set_student_id(new_student_id);
        set_subject_id(new_subject_id);
        set_value(new_value);
        set_date(new_date);
    }

    int Grade::get_id() const
    {
        return id;
    }
    void Grade::set_id(int new_id)
    {
        validation::validate_id(new_id);
        id = new_id;
    }

    int Grade::get_student_id() const
    {
        return student_id;
    }
    void Grade::set_student_id(int new_student_id)
    {
        validation::validate_id(new_student_id, "Student Id");
        student_id = new_student_id;
    }

    int Grade::get_subject_id() const
    {
        return subject_id;
    }
    void Grade::set_subject_id(int new_subject_id)
    {
        validation::validate_id(new_subject_id, "Subject Id");

        subject_id = new_subject_id;
    }

    double Grade::get_value() const
    {
        return value;
    }
    void Grade::set_value(double new_value)
    {
        validation::validate_grade_value(new_value);
        value = new_value;
    }

    std::string Grade::get_date() const
    {
        return date;
    }
    void Grade::set_date(const std::string &new_date)
    {
        validation::validate_date(new_date);
        date = new_date;
    }

}