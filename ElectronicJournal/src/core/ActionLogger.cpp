#include "ActionLogger.h"

#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>

namespace
{
    std::string format_current_time()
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
        oss << std::put_time(&local_tm, "%H:%M:%S");
        return oss.str();
    }
}

namespace journal
{
    void ActionLogger::log(const std::string &action, const Entity &entity)
    {
        std::ostringstream oss;
        oss << "[" << format_current_time() << "] "
            << "[" << entity.get_type() << " #" << entity.get_id() << "] "
            << action << ": " << entity.to_string();

        history.push_back(oss.str());
    }

    void ActionLogger::log(const std::string &action, int grade_id, const std::string &details)
    {
        std::ostringstream oss;
        oss << "[" << format_current_time() << "] "
            << "[Grade #" << grade_id << "] "
            << action << ": " << details;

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