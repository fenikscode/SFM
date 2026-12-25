#include    "common/common.hpp"    //Contain all useful libs

#include    "logSystem/logSystem.hpp"

void logSys(logLevel level, const std::string& msg)
{
    switch (level)
    {
    case INFO:
        std::cout << std::endl << "[INFO] " << msg << std::endl;
        break;
    
    case WARNING:
        std::cout << std::endl << "[WARNING] " << msg << std::endl;
        break;

    case ERROR:
        std::cout << std::endl << "[ERROR] " << msg << std::endl;
        break;
    
    case DEBUG:
        std::cout << std::endl << "[DEBUG] " << msg << std::endl;
        break;
    
    default:
        break;
    }
}

void logSysError(int err)
{
    std::cout << std::endl << "[SYSTEM ERROR] " <<  std::string(strerror(err)) << " - " << std::to_string(err) << std::endl;
}