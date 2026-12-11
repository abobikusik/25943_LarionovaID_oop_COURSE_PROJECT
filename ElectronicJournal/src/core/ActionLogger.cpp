#include "ActionLogger.h"

#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

namespace journal
{
    void ActionLogger::log(const std::string &action, const Entity &entity)
    {
        auto now = std::chrono::system_clock::now();
        std::time_t now_time = std::chrono::system_clock::to_time_t(now);
        std::tm local_tm{};

#ifdef _WIN32
        localtime_s(&local_tm, &now_time);
#else
        localtime_r(&now_time, &local_tm);
#endif

        std::ostringstream oss;
        oss << "[" << std::put_time(&local_tm, "%H:%M:%S") << "] "
            << "[" << entity.get_type() << " #" << entity.get_id() << "] "
            << action << ": " << entity.to_string();

        history.push_back(oss.str());
    }

    const std::vector<std::string> &ActionLogger::get_history() const
    {
        return history;
    }

    void ActionLogger::clear()
    {
        history.clear();
    }
}