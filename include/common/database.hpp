#pragma once

#include    "logSystem/logSystem.hpp"
#include    "common/tools.hpp"
#include    "common/dataset.hpp"

struct cpu
{
    std::string     model;
    std::string     architecture;

    // uint16_t        coreSockets;
    // uint16_t        coreCount;
    // uint16_t        threadCount;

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
            UNIT_SEPARATOR + architecture;
            // std::to_string(coreSockets) + "!CC=" +
            // std::to_string(coreCount) + "!TC=" +
            // std::to_string(threadCount) + "!AU=" +
            // std::to_string(activeUsage) + "!AVGU=" +
            // std::to_string(avgUsage) + "!F=" +
            // std::to_string(frequency) + "!";

            return fullTransfer;
        }

        void queryHardware()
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
        }

        void fillTheStruct(const std::string& data)
        {
            auto keys = split(data, UNIT_SEPARATOR);

            if(keys.size() != 2)
            {
                logSys(ERROR, "CPU fillTheStruct() - Data missing or corrupted!");
                exit(1);
            }

            model = keys[0];
            architecture = keys[1];
        }

};

struct memory
{
    uint16_t        memTotal;
    uint16_t        memFree;
    uint16_t        memAvailable;

    uint16_t        swapTotal;
    uint16_t        swapFree;
    uint16_t        swapCached;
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