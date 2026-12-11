#include "Validation.h"

#include <stdexcept>
#include <cctype>

namespace journal::validation
{
    void validate_id(int id, const std::string &field_name)
    {
        if (id <= 0)
        {
            throw std::invalid_argument(field_name + " must be greater than 0");
        }
    }

    void validate_non_empty_str(const std::string &value, const std::string &field_name)
    {
        if (value.find_first_not_of(" \t\n\r") == std::string::npos)
        {
            throw std::invalid_argument(field_name + " must not be empty");
        }
    }

    void validate_hours(int hours)
    {
        if (hours <= 0)
        {
            throw std::invalid_argument("Hours must be positive");
        }
    }

    void validate_grade_value(double value)
    {
        if (value < 0.0 || value > 5.0)
        {
            throw std::invalid_argument("Grade value must be between 0.0 and 5.0");
        }
    }

    void validate_date(const std::string &date_str)
    {
        if (date_str.size() != 10 || date_str[4] != '-' || date_str[7] != '-')
        {
            throw std::invalid_argument("Invalid date. Expected format: YYYY-MM-DD");
        }

        for (size_t i = 0; i < date_str.size(); ++i)
        {
            if (i == 4 || i == 7)
            {
                continue;
            }
            if (!std::isdigit(static_cast<unsigned char>(date_str[i])))
            {
                throw std::invalid_argument("Invalid date. Expected format: YYYY-MM-DD");
            }
        }

        int year = std::stoi(date_str.substr(0, 4));
        int month = std::stoi(date_str.substr(5, 2));
        int day = std::stoi(date_str.substr(8, 2));

        if (year < 2000 || year > 2100 || month < 1 || month > 12 || day < 1)
        {
            throw std::invalid_argument("Invalid date values. Expected format: YYYY-MM-DD");
        }

        int days_in_month[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
        bool is_leap = (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
        if (is_leap)
        {
            days_in_month[2] = 29;
        }

        if (day > days_in_month[month])
        {
            throw std::invalid_argument("Invalid day for the given month");
        }
    }
}