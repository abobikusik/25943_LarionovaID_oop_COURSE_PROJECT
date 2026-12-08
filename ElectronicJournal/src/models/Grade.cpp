#include "Grade.h"

#include <stdexcept>

namespace journal
{
    Grade::Grade(int new_id, int new_student_id, int new_subject_id, double new_value, const std::string& new_date)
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
        if (new_id < 0)
        {
            throw std::invalid_argument("Id must be positive");
        }
        id = new_id;
    }

    int Grade::get_student_id() const
    {
        return student_id;
    }
    void Grade::set_student_id(int new_student_id)
    {
        if (new_student_id < 0)
        {
            throw std::invalid_argument("Student Id must be positive");
        }
        student_id = new_student_id;
    }

    int Grade::get_subject_id() const
    {
        return subject_id;
    }
    void Grade::set_subject_id(int new_subject_id)
    {
        if (new_subject_id < 0)
        {
            throw std::invalid_argument("Subject Id must be positive");
        }
        subject_id = new_subject_id;
    }

    double Grade::get_value() const
    {
        return value;
    }
    void Grade::set_value(double new_value)
    {
        if (new_value < 0 || new_value > 5)
        {
            throw std::invalid_argument("Value must be in a range [0, 5]");
        }
        value = new_value;
    }          
    
    std::string Grade::get_date() const
    {
        return date;
    }
    void Grade::set_date(const std::string& new_date)
    {
        date = new_date;
    }

}