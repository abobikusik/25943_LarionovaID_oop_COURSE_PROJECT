#include "Entity.h"

namespace journal
{
    Entity::Entity(int new_id, const std::string& new_name) : id(new_id), name(new_name)
    {
        if (id < 0)
        {
            throw std::invalid_argument("Id must be positive");
        }
    }

    int Entity::get_id() const
    {
        return id;
    }

    std::string Entity::get_name() const
    {
        return name;
    }

    void  Entity::set_id(int new_id)
    {
        if (new_id < 0)
        {
            throw std::invalid_argument("Id must be positive");
        }
        id = new_id;
    }

    void Entity::set_name(const std::string &new_name )
    {
        if (new_name.empty())
        {
            throw std::invalid_argument("Name must not be empty");
        }
        name = new_name;
    }
}
