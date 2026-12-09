#pragma once

#include <string>
#include <stdexcept>


namespace journal
{
    /**
     * @brief Base class
     * 
     */
    class Entity
    {
    protected:
        int id;
        std::string name;

    public:
        /**
         * @brief Construct a new Entity object
         * 
         * @param id 
         * @param name 
         */
        Entity(int id = 1, const std::string &name = "unknown");
        virtual ~Entity() = default;

        /**
         * @brief Get the id of the Entity
         * 
         * @return int 
         */
        int get_id() const;

        /**
         * @brief Set the id of the Entity
         * 
         * @param new_id 
         */
        void set_id(int new_id);

        /**
         * @brief Get the name of the Entity
         * 
         * @return std::string 
         */
        std::string get_name() const;

        /**
         * @brief Set the name of the Entity
         * 
         * @param new_name 
         */
        void set_name(const std::string &new_name);
    };
}