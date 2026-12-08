#pragma once

#include "Entity.h"

namespace journal 
{
    class Subject : public Entity
    {
        private:
            int hours;
        
        public:
            Subject(int id = 0, const std::string& name = "", int hours = 0);
            ~Subject() override = default;

            int get_hours() const;
            void set_hours(int new_hours);
    };
}