/**
 * @file Student.h
 * @brief Header file for the Student class
 */

#pragma once

#include "Entity.h"

namespace journal
{
    /**
     * @class Student
     * @brief Represents a student 
     * 
     * Inherits Id and name from the Entity base class and adds studying group
     */
    class Student : public Entity
    {
    private:
        std::string group; ///< Studying group

    public:
        /**
         * @brief Construct a new Student object
         * @param id Unique Id of the student (must be graeter than 0)
         * @param name Name of the student (not empty)
         * @param group Studying group of the student (not empty)
         * @throws std::invalid_argument If the parameters are not valid
         */
        explicit Student(int id = 1, const std::string &name = "unknown", const std::string &group = "unknown");
        
        /**
         * @brief Default virtual destructor
         */
        ~Student() override = default;

        /**
         * @brief Get the group of the student
         * @return std::string Studying group
         */
        std::string get_group() const;

        /**
         * @brief Set the studying group of the student 
         * @param new_group New studying group
         * @throws std::invalid_argument If the group is empty
         */
        void set_group(const std::string &new_group);


        /**
         * @brief Get the entity type name
         * @return std::string "Student"
         */
        std::string get_type() const override;

        /**
         * @brief Format student details as a string
         * @return std::string Formatted student info
         */
        std::string to_string() const override;
    };
}