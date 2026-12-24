#pragma once

#include    "common/common.hpp"    //Contain all useful libs

#define     DISCOVERY_PORT      56650
#define     COMMUNICATION_PORT  56651
#define     MAX_QUEUE           10
#define     MAX_BUFFER          2048
#define     HEADER_SIZE         6

enum role
{
    GENERAL,
    COMPUTION,
    STORAGE,
    IOT         //InternetOfThings
};

enum connectionType
{
    DISCOVERY,
    COMMUNICATION
};

enum status
{
    HEALTHY,
    PROBLEM,
    DOWN
};

enum logLevel
{
    INFO,
    WARNING,
    ERROR,
    DEBUG
};

enum class messageTypes : uint8_t
{
    UNDEFINED,
    DISCOVERY_REQUEST,
    DISCOVERY_REPLAY,
    COMMUNICATION_INFO,
    COMMUNICATION_CPU,
    COMMUNICATION_MEMORY,
    COMMUNICATION_STORAGE,
    COMMUNICATION_INTERFACE
};

enum class messageVersion : uint8_t
{
    UNDEFINED,
    ALPHA
};

struct cpu
{
    std::string     model;
    std::string     architecture;

    uint16_t        coreSockets;
    uint16_t        coreCount;
    uint16_t        threadCount;

    float           activeUsage;
    float           avgUsage;
    float           frequency;

    std::string compressToString()
    {
        std::string fullTransfer;

        fullTransfer = "MODEL=" + model +
        "!ARCH=" + architecture + "!CS=" +
        std::to_string(coreSockets) + "!CC=" +
        std::to_string(coreCount) + "!TC=" +
        std::to_string(threadCount) + "!AU=" +
        std::to_string(activeUsage) + "!AVGU=" +
        std::to_string(avgUsage) + "!F=" +
        std::to_string(frequency) + "!";

        return fullTransfer;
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