#include    "common/common.hpp"    //Contain all useful libs

#include    "logSystem/logSystem.hpp"

void logSys(logLevel level, const std::string& msg)
{
    switch (level)
    {
    case INFO:
        syslog(LOG_INFO, "%s", msg.c_str());
        break;
    
    case WARNING:
        syslog(LOG_WARNING, "%s", msg.c_str());
        break;

    case ERROR:
        syslog(LOG_ERR, "%s", msg.c_str());
        break;
    
    case DEBUG:
        syslog(LOG_DEBUG, "%s", msg.c_str());
        break;
    
    default:
        break;
    }
}

void logSysError(int err)
{
    std::string errMSG = std::string(strerror(err)) + " - " + std::to_string(err);

    syslog(LOG_WARNING, "%s", errMSG.c_str());
}