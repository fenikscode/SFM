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

std::string runCommand(const std::string& command)
{
    std::string shellRespond;
    std::string buffer;

    buffer.resize(MAX_BUFFER);
    
    FILE* pipe = popen(command.c_str(), "r");

    if(!pipe)
    {
        logSys(ERROR, "runCommand() - Failed!");
        exit(1);
    }

    while(fgets(buffer.data(), buffer.size(), pipe))
    {
        shellRespond.append(buffer);
    }

    pclose(pipe);
    return shellRespond;

}