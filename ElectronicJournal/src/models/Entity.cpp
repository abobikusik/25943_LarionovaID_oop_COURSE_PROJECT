#include "Entity.h"
#include "Validation.h"

namespace journal
{
    Entity::Entity(int new_id, const std::string &new_name) : id(new_id), name(new_name)
    {
        validation::validate_id(id);
        validation::validate_non_empty_str(name, "Name");
    }

    int Entity::get_id() const
    {
        return id;
    }

    std::string Entity::get_name() const
    {
        return name;
    }

    void Entity::set_id(int new_id)
    {
        validation::validate_id(new_id);
        id = new_id;
    }

    void Entity::set_name(const std::string &new_name)
    {
        validation::validate_non_empty_str(new_name, "Name");
        name = new_name;
    }
}
