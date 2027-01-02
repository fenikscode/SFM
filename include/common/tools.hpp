#pragma once

inline std::string runCommand(const std::string& command)
{
    std::string shellRespond;
    std::string buffer;

    buffer.resize(2048);
    
    FILE* pipe = popen(command.c_str(), "r");

    if(!pipe)
    {
        logSys(ERROR, "runCommand() - Failed!");
        exit(1);
    }

    while(fgets(buffer.data(), buffer.size(), pipe))
    {
        shellRespond.append(buffer.c_str());
    }

    pclose(pipe);
    return shellRespond;

}

// Source - https://stackoverflow.com/a/14266139
// Posted by Vincenzo Pii, modified by community. See post 'Timeline' for change history
// Retrieved 2026-12-25, License - CC BY-SA 4.0

inline std::vector<std::string> split(std::string s, const std::string& delimiter) {
    std::vector<std::string> tokens;
    size_t pos = 0;
    std::string token;
    while ((pos = s.find(delimiter)) != std::string::npos) {
        token = s.substr(0, pos);
        tokens.push_back(token);
        s.erase(0, pos + delimiter.length());
    }
    tokens.push_back(s);

    return tokens;
}