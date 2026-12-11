#include "Subject.h"
#include "Validation.h"

namespace journal
{
    Subject::Subject(int new_id, const std::string &new_name, int new_hours) : Entity(new_id, new_name), hours(new_hours)
    {
        validation::validate_hours(hours);
    }

    int Subject::get_hours() const
    {
        return hours;
    }

    void Subject::set_hours(int new_hours)
    {
        validation::validate_hours(new_hours);
        hours = new_hours;
    }


    std::string Subject::get_type() const
    {
        return "Subject";
    }

    std::string Subject::to_string() const
    {
        return name + " (" + std::to_string(hours) + " ч.)";
    }
}