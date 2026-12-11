#include "Student.h"
#include "Validation.h"

namespace journal
{
    Student::Student(int new_id, const std::string &new_name, const std::string &new_group) : Entity(new_id, new_name), group(new_group)
    {
        validation::validate_non_empty_str(group, "Group");
    }

    std::string Student::get_group() const
    {
        return group;
    }

    void Student::set_group(const std::string &new_group)
    {
        validation::validate_non_empty_str(new_group, "Group");
        group = new_group;
    }


    std::string Student::get_type() const
    {
        return "Student";
    }

    std::string Student::to_string() const
    {
        return name + " (Группа: " + group + ")";
    }
}