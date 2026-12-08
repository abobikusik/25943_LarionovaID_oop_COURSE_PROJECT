#include "Subject.h"

namespace journal
{
    Subject::Subject(int new_id, const std::string &new_name, int new_hours) : Entity(new_id, new_name), hours(new_hours)
    {
    }

    int Subject::get_hours() const
    {
        return hours;
    }

    void Subject::set_hours(int new_hours)
    {
        if (new_hours < 0)
        {
            throw std::invalid_argument("Hours must be positive");
        }

        hours = new_hours;
    }
}