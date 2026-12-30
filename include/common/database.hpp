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

    // float           activeUsage;
    // float           avgUsage;
    // float           frequency;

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

            fullTransfer = model +
            UNIT_SEPARATOR + architecture +
            UNIT_SEPARATOR + std::to_string(coreCount) +
            UNIT_SEPARATOR + std::to_string(threadCount);

            return fullTransfer;
        }

        void runQuery()
        {
            model = runCommand(
                R"(
                lscpu | grep 'Model name' | tr -s " "| cut -d " " -f3-
                )");
            trimEnd(model);

            architecture = runCommand(
                R"(
                lscpu | grep 'Architecture' | tr -s " "| cut -d " " -f2-
                )"
            );
            trimEnd(architecture);

            coreCount = std::stoi(runCommand(
                R"(
                lscpu | grep '^Core(s) per socket' | tr -s " " | cut -d " " -f4
                )"
            ));

            threadCount = coreCount * std::stoi(runCommand(
                R"(
                lscpu | grep '^Thread(s) per core:' | tr -s " " | cut -d " " -f4
                )"
            ));

        }

        void fillTheStruct(const std::string& data)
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

};

struct memory
{
    uint64_t      memTotal;
    uint64_t      memFree;
    uint64_t      memAvailable;

    uint64_t      swapTotal;
    uint64_t      swapFree;
    uint64_t      swapCached;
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