/**
 * @file Subject.h
 * @brief Header file for the Subject class
 */

#pragma once

#include "Entity.h"

namespace journal
{
    /**
     * @class Subject
     * @brief Represents a university subject
     *
     * Inherits Id and name from the Entity base class and adds strudying hours
     */
    class Subject : public Entity
    {
    private:
        int hours; ///< Amount of studying hours of the sunject

    public:
        /**
         * @brief Construct a new Subject object
         * @param id Unique Id of the subject (must be graeter than 0)
         * @param name Name of the subject (not empty)
         * @param hours Amount of studying hours (must be graeter than 0)
         * @throws std::invalid_argument If the parameters are not valid
         */
        explicit Subject(int id = 1, const std::string &name = "unknown", int hours = 1);

        /**
         * @brief Default virtual destructor
         */
        ~Subject() override = default;

        /**
         * @brief Get the studying hours of the subject
         * @return int Number of hours
         */
        int get_hours() const;

        /**
         * @brief Set a new amount of studing hours
         * @param new_hours New amount of hours
         * @throws std::invalid_argument If the new value is not valid
         */
        void set_hours(int new_hours);


        /**
         * @brief Get the entity type name
         * @return std::string "Subject"
         */
        std::string get_type() const override;

        /**
         * @brief Format subject details as a string
         * @return std::string Formatted subject info
         */
        std::string to_string() const override;
    };
}