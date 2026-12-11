/**
 * @file Entity.h
 * @brief Header file for the Entity class
 */

#pragma once

#include <string>
#include <stdexcept>

namespace journal
{
    /**
     * @class Entity
     * @brief Base class for objects with an Id and a name
     *
     * Provides common fields and methods for entities (Student, Subject)
     */
    class Entity
    {
    protected:
        int id;           ///< Unique Id of the entity
        std::string name; ///< Name of the entity

    public:
        /**
         * @brief Construct a new Entity object
         * @param id Unique Id (must be graeter than 0)
         * @param name Name of the entity (not empty)
         * @throws std::invalid_argument If the Id or name is not valid
         */
        explicit Entity(int id = 1, const std::string &name = "unknown");

        /**
         * @brief Default virtual destructor
         */
        virtual ~Entity() = default;

        /**
         * @brief Get the id of the Entity
         * @return int Entity Id
         */
        int get_id() const;

        /**
         * @brief Set a new Id of the Entity
         * @param new_id New Id (must be graeter than 0)
         * @throws std::invalid_argument If the new Id is not valid
         */
        void set_id(int new_id);

        /**
         * @brief Get the name of the Entity
         * @return std::string Entity name
         */
        std::string get_name() const;

        /**
         * @brief Set a new name of the Entity
         * @param new_name New name (not empty)
         * @throws std::invalid_argument If the new name is not valid
         */
        void set_name(const std::string &new_name);


        /**
         * @brief Get the runtime type name of the entity
         * @return std::string Entity type
         */
        virtual std::string get_type() const = 0;

        /**
         * @brief Get a string representation of the entity
         * @return std::string Formatted entity description
         */
        virtual std::string to_string() const = 0;
    };
}