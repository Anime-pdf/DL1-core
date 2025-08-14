#pragma once

#include <string>

namespace Utility {
    inline std::string rtrim(std::string s);
    inline std::string ltrim(std::string s);
    inline std::string trim(std::string s);

    std::string current_date_time();
}
