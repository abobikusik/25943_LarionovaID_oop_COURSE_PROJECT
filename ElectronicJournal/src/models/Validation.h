/**
 * @file Validation.h
 * @brief Header file for the validation functions for model fields
 */

#pragma once

#include <string>

namespace journal::validation
{
    /**
     * @brief Validation that an Id is greater than 0
     * @param id Id value to check
     * @param field_name Name of the field for error report
     * @throws std::invalid_argument If Id is negative
     */
    void validate_id(int id, const std::string &field_name = "Id");
    /**
     * @brief Validation that a string is not empty
     * @param value String value to check
     * @param field_name Name of the field for error report
     * @throws std::invalid_argument If name is not valid
     */
    void validate_non_empty_str(const std::string &value, const std::string &field_name);
    /**
     * @brief Validation that an studying hours amount is positive
     * @param hours Hours value to check
     * @throws std::invalid_argument If hours <= 0
     */
    void validate_hours(int hours);
    /**
     * @brief Validation that a grade is in a range from 0 to 5
     * @param value grade value to check
     * @throws std::invalid_argument If hours not in a range [0, 5]
     */
    void validate_grade_value(double value);
    /**
     * @brief Validation that a date is in a right format YYYY-MM-DD
     * @param date_str Date to check
     * @throws std::invalid_argument If date is not valid
     */
    void validate_date(const std::string &date_str);

}