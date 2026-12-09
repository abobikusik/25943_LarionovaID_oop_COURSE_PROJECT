#pragma once

#include "Entity.h"

namespace journal
{
    class Student : public Entity
    {
    private:
        std::string group;

    public:
        Student(int id = 1, const std::string &name = "unknown", const std::string &group = "unknown");
        ~Student() override = default;

        std::string get_group() const;
        void set_group(const std::string &new_group);
    };
}