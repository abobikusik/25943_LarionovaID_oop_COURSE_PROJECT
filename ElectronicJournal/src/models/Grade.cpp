#include "Grade.h"

#include <cctype>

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

    bool Grade::is_valid_date(const std::string &date_str)
    {
        if (date_str.size() != 10 || date_str[4] != '-' || date_str[7] != '-')
        {
            return false;
        }

        for (size_t i = 0; i < date_str.size(); ++i)
        {
            if (i == 4 || i == 7)
            {
                continue;
            }
            if (!std::isdigit(static_cast<unsigned char>(date_str[i])))
            {
                return false;
            }
        }

        int year = std::stoi(date_str.substr(0, 4));
        int month = std::stoi(date_str.substr(5, 2));
        int day = std::stoi(date_str.substr(8, 2));

        if (year < 2000 || year > 2100 || month < 1 || month > 12 || day < 1)
        {
            return false;
        }

        int days_in_month[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
        bool is_leap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
        if (is_leap)
        {
            days_in_month[2] = 29;
        }

        return day <= days_in_month[month];
    }

    std::string Grade::get_date() const
    {
        return date;
    }
    void Grade::set_date(const std::string &new_date)
    {
        if (!is_valid_date(new_date))
        {
            throw std::invalid_argument("Invalid date. Expected format: YYYY-MM-DD");
        }
        date = new_date;
    }

}