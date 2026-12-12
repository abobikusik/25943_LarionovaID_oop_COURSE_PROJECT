/**
 * @file ActionLogger.h
 * @brief Header file for the ActionLogger class
 */

#pragma once

#include "models/Entity.h"
#include <string>
#include <vector>

namespace journal
{
    /**
     * @class ActionLogger
     * @brief Logs actions performed on domain entities using polymorphism
     */
    class ActionLogger
    {
    private:
        std::vector<std::string> history; ///< In-memory log of actions

    public:
        /**
         * @brief Default constructor
         */
        ActionLogger() = default;

        /**
         * @brief Default destuctor
         */
        ~ActionLogger() = default;

        /**
         * @brief Record an action performed on any Entity
         * @param action Description of the action
         * @param entity Polymorphic reference to the entity
         */
        void log(const std::string &action, const Entity &entity);

        /**
         * @brief Overloaded method to record an action performed on an associative Grade object
         * @param action Description of the action
         * @param grade_id Unique identifier of the grade
         * @param details Formatted description of student, subject, and grade value
         */
        void log(const std::string &action, int grade_id, const std::string &details);

        /**
         * @brief Get all recorded log entries
         * @return const std::vector<std::string>& List of formatted log messages
         */
        const std::vector<std::string> &get_history() const;

        /**
         * @brief Clear the action history
         */
        void clear();
    };
}