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
        ActionLogger() = default;
        ~ActionLogger() = default;

        /**
         * @brief Record an action performed on any Entity
         * @param action Description of the action
         * @param entity Polymorphic reference to the entity
         */
        void log(const std::string &action, const Entity &entity);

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