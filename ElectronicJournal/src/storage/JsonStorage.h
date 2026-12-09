/**
 * @file JsonStorage.h
 * @brief Header file for the JsonStorage class
 */

#pragma once

#include <string>

#include "core/JournalManager.h"

namespace journal
{
    /**
     * @class JsonStorage
     * @brief Saves and loads journal data using JSON
     *
     * Controls file input and output for students, subjects and grades
     * managed by journalManager
     */
    class JsonStorage
    {
    public:
        /**
         * @brief Default constructor
         */
        JsonStorage() = default;

        /**
         * @brief Default destuctor
         */
        ~JsonStorage() = default;

        /**
         * @brief Saves all journal data to a JSON file
         * @param manager JournalManager object that contains the data to save
         * @param file_path Path to the output JSON file
         */
        void save(const JournalManager &manager, const std::string &file_path) const;

        /**
         * @brief Loads journal data from a JSON file into JournalManager
         * @param manager JournalManager object to fill with loaded data
         * @param file_path Path to the input JSON file
         */
        void load(JournalManager &manager, const std::string &file_path) const;
    };
}