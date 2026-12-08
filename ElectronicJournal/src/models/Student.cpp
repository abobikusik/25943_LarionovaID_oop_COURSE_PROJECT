#include "Student.h"

namespace journal
{
    Student::Student(int new_id, const std::string &new_name, const std::string &new_group) : Entity(new_id, new_name), group(new_group)
    {

    }

    std::string Student::get_group() const
    {
        return group;
    }

    void Student::set_group(const std::string & new_group)
    {
        if (new_group.empty())
        {
            throw std::invalid_argument("Group must not be empty");
        }
        group = new_group;
    }
}