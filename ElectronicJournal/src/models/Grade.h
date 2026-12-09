/**
 * @file Grade.h
 * @brief Header file for the Grade class
 */

#pragma once

#include <string>
#include <stdexcept>

namespace journal
{
    /**
     * @class Grade
     * @brief Represents a student's grade for a subject
     * 
     * Stores the grade value with date and Ids for the student and subject
     */
    class Grade
    {
    private:
        int id;         ///< Unique Id of the grade
        int student_id; ///< Id of the student who received the grade
        int subject_id; ///< Id og the subject for this grade

        double value;     ///< Grade value
        std::string date; ///< Date of the grade (YYYY-MM-DD)

        /**
         * @brief Check if a date is valid
         * @param date_str Date to check
         * @return true If the date is valid
         * @return false Otherwise
         */
        static bool is_valid_date(const std::string &date_str);

    public:
        /**
         * @brief Construct a new Grade object
         * @param id Unique Id of the grade (must be graeter than 0)
         * @param student_id Id of the student (must be graeter than 0)
         * @param subject_id Id if the subject (must be graeter than 0)
         * @param value Grade value
         * @param date Date of the grade
         * @throws std::invalid_argument If the parameters are not valid
         */
        Grade(int id = 1, int student_id = 0, int subject_id = 0, double value = 0, const std::string &date = "unknown");

        /**
         * @brief Default destructor
         */
        ~Grade() = default;

        /**
         * @brief Get the Id of the grade
         * @return int Grade Id
         */
        int get_id() const;

        /**
         * @brief Set a new Id for the grade
         * @param new_id New grade Id (must be graeter than 0)
         * @throws std::invalid_argument If the new Id is not valid
         */
        void set_id(int new_id);

        /**
         * @brief Get the student Id
         * @return int Student Id
         */
        int get_student_id() const;
        /**
         * @brief Set a new student Id
         * @param new_student_id New student Id (must be graeter than 0)
         * @throws std::invalid_argument If the new student Id is not valid
         */
        void set_student_id(int new_student_id);

        /**
         * @brief Get the subject Id
         * @return int Subject Id
         */
        int get_subject_id() const;
        /**
         * @brief Set a new subject Id
         * @param new_subject_id New subject Id (must be graeter than 0)
         * @throws std::invalid_argument If the new subject Id is not valid
         */
        void set_subject_id(int new_subject_id);

        /**
         * @brief Get the value of the grade
         * @return double Grade value
         */
        double get_value() const;
        /**
         * @brief Set a new grade value
         * @param new_value New grade value
         * @throws std::invalid_argument If the new value Id is out of range from 0 to 5
         */
        void set_value(double new_value);

        /**
         * @brief Get the date of the grade
         * @return std::string Date of the grade
         */
        std::string get_date() const;
        /**
         * @brief Set a new date of the grade
         * @param new_date New date
         * @throws std::invalid_argument If the new date Id is not valid
         */
        void set_date(const std::string &new_date);
    };
}