#pragma once

#include <string>
#include <stdexcept>

namespace journal
{
    class Entity
    {
        protected: 
            int id;
            std::string name;
        public:
            Entity(int id=0, const std::string& name="");
            virtual ~Entity() = default;

            int get_id() const;
            std::string get_name() const;
            void set_id(int new_id);
            void set_name(const std::string & new_name);
    };
}