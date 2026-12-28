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

inline void readStat(uint64_t& idle, uint64_t& total)
{
    std::ifstream f("/proc/stat");
    std::string label;
    f >> label;

    uint64_t v[8] = {0};
    for (auto& x : v) f >> x;

    idle  = v[3] + v[4];
    total = 0;
    for (auto x : v) total += x;
}

inline float cpuUsagePercent()
{
    uint64_t idle1, total1, idle2, total2;

    readStat(idle1, total1);
    std::this_thread::sleep_for(std::chrono::milliseconds(500));
    readStat(idle2, total2);

    uint64_t dTotal = total2 - total1;
    uint64_t dIdle  = idle2 - idle1;
    return dTotal ? 100.0f * (dTotal - dIdle) / dTotal : 0.0f;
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