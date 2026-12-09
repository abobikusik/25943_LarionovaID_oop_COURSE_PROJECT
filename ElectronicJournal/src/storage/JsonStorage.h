#pragma once

#include <string>

#include "core/JournalManager.h"

namespace journal
{
    class JsonStorage
    {
    public:
        JsonStorage() = default;
        ~JsonStorage() = default;

        void save(const JournalManager &manager, const std::string &file_path) const;
        void load(JournalManager &manager, const std::string &file_path) const;
    };
}