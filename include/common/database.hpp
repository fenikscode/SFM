#pragma once

#include    "logSystem/logSystem.hpp"
#include    "common/tools.hpp"
#include    "common/dataset.hpp"

struct cpu
{
    std::string     model;
    std::string     architecture;

    uint16_t        coreCount;
    uint16_t        threadCount;

    float           activeUsage;

    private:
        static void trimEnd(std::string& s)
        {
            while (!s.empty() && (s.back() == '\n' || s.back() == '\r' || s.back() == '\0'))
            {
                s.pop_back();
            }
        }

        void queryStatCPU(uint64_t &sigmaTotal, uint64_t &sigmaWork)
        {
            std::string result = runCommand(
                R"(
                LC_ALL=C cat /proc/stat | head -n 1 | tr -s " " | cut -d " " -f2-8
                )");

            // logSys(DEBUG, result);

            auto cpuStats = split(result, " ");

            size_t counter = 0;
            
            for(auto stat : cpuStats)
            {
                if(counter < 3)
                {
                    sigmaWork += std::stoll(stat);
                }

                sigmaTotal += std::stoll(stat);
                ++counter;
            }

            // logSys(DEBUG, std::to_string(sigmaTotal));
            // logSys(DEBUG, std::to_string(sigmaWork));
        }
    
    public:

        std::string compressToStringStatic()
        {
            std::string fullTransfer;

            fullTransfer = model +
            UNIT_SEPARATOR + architecture +
            UNIT_SEPARATOR + std::to_string(coreCount) +
            UNIT_SEPARATOR + std::to_string(threadCount);

            return fullTransfer;
        }

        std::string compressToStringDynamic()
        {
            std::string fullTransfer;

            fullTransfer = std::to_string(activeUsage);

            return fullTransfer;
        }

        // This will get static value
        void runStaticQuery()
        {
            model = runCommand(
                R"(
                LC_ALL=C lscpu | grep 'Model name' | tr -s " "| cut -d " " -f3-
                )");
            trimEnd(model);

            architecture = runCommand(
                R"(
                LC_ALL=C lscpu | grep 'Architecture' | tr -s " "| cut -d " " -f2-
                )"
            );
            trimEnd(architecture);

            coreCount = std::stoi(runCommand(
                R"(
                LC_ALL=C lscpu | grep '^Core(s) per socket' | tr -s " " | cut -d " " -f4
                )"
            ));

            threadCount = coreCount * std::stoi(runCommand(
                R"(
                LC_ALL=C lscpu | grep '^Thread(s) per core:' | tr -s " " | cut -d " " -f4
                )"
            ));

        }

        // This will get dynamic changed value
        // Idea was taken from here https://stackoverflow.com/a/3017438
        void runDynamicQuery()
        {

            uint64_t work1 = 0, total1 = 0, work2 = 0, total2 = 0;

            queryStatCPU(total1, work1);
            std::this_thread::sleep_for(std::chrono::milliseconds(500));
            queryStatCPU(total2, work2);
            
            activeUsage = ((work2 - work1) * 100.0f) / (total2 - total1);

        }

        void fillTheStructStatic(const std::string& data)
        {
            auto keys = split(data, UNIT_SEPARATOR);

            if(keys.size() != 4)
            {
                logSys(ERROR, "CPU fillTheStruct() - Data missing or corrupted!");
                exit(1);
            }

            model = keys[0];
            architecture = keys[1];
            coreCount = std::stoi(keys[2]);
            threadCount = std::stoi(keys[3]);
        }

        void fillTheStructDynamic(const std::string& data)
        {
            auto keys = split(data, UNIT_SEPARATOR);

            if(keys.size() != 1)
            {
                logSys(ERROR, "CPU fillTheStruct() - Data missing or corrupted!");
                exit(1);
            }

            activeUsage = std::stof(keys[0]);
        }

};

struct memory  //Mebibytes 1024
{
    uint64_t      memTotal;
    uint64_t      memAvailable;

    uint64_t      swapTotal;
    uint64_t      swapFree;

    private:
        static void trimEnd(std::string& s)
        {
            while (!s.empty() && (s.back() == '\n' || s.back() == '\r' || s.back() == '\0'))
            {
                s.pop_back();
            }
        }
    
    public:

        std::string compressToString()
        {
            std::string fullTransfer;

            fullTransfer = std::to_string(memTotal)+ 
            UNIT_SEPARATOR + std::to_string(memAvailable) + 
            UNIT_SEPARATOR + std::to_string(swapTotal) +
            UNIT_SEPARATOR + std::to_string(swapFree);

            return fullTransfer;
        }

        void runQueryMemory()
        {
            std::string result = runCommand(
                R"(
                LC_ALL=C free -m | grep "Mem" | tr -s " " | cut -d " " -f2-
                )");

            // logSys(DEBUG, result);

            auto mem = split(result, " ");

            if(mem.size() < 6)
            {
                logSys(ERROR, "queryMemory() - Unexpected output");
                return;
            }

            memTotal = std::stoll(mem[0]);
            memAvailable = std::stoll(mem[5]);

        }

        void runQuerySwap()
        {
            std::string result = runCommand(
                R"(
                LC_ALL=C free -m | grep "Swap" | tr -s " " | cut -d " " -f2-
                )");

            // logSys(DEBUG, result);

            auto swap = split(result, " ");

            if(swap.size() < 6)
            {
                logSys(ERROR, "querySwap() - Unexpected output");
                return;
            }

            swapTotal = std::stoll(swap[0]);
            swapFree = std::stoll(swap[2]);

        }

        void fillTheStruct(const std::string& data)
        {
            auto keys = split(data, UNIT_SEPARATOR);

            if(keys.size() != 4)
            {
                logSys(ERROR, "Memory fillTheStruct() - Data missing or corrupted!");
                exit(1);
            }

            memTotal = std::stoll(keys[0]);
            memAvailable = std::stoll(keys[1]);
            swapTotal = std::stoll(keys[2]);
            swapFree = std::stoll(keys[3]);

        }

};

struct storage
{
    std::string     fileName;
    std::string     sizeOfDisk;
    std::string     spaceUsed;
    std::string     spaceAvailable;
    std::string     percentUsed;
    std::string     mountPoint;
};

struct interface
{
    std::string     name;
    std::string     macAddress;
    
    uint16_t        mtu;
    uint16_t        packetsReceived;
    uint16_t        packetsSend;
};

struct nodeTable
{
    uint16_t                nodeID;
    std::string             nodeName;

    std::string             machineName;
    std::string             osName;
    std::string             addressIP;

    status                  currentStatus;
    role                    currentRole;

    cpu                     cpuInfo;
    memory                  memoryInfo;
    std::vector<storage>    storageSet;
    std::vector<interface>  interfaceSet;
};