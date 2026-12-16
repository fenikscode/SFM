#pragma once

#define     DISCOVERY_PORT      56650
#define     COMMUNICATION_PORT  56651
#define     MAX_QUEUE           10
#define     MAX_BUFFER          1024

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

struct cpu
{
    std::string     model;
    std::string     architecture;

    int             coreSockets;
    int             coreCount;
    int             threadCount;

    float           activeUsage;
    float           avgUsage;
    float           frequency;

};

struct memory
{
    int             memTotal;
    int             memFree;
    int             memAvailable;

    int             swapTotal;
    int             swapFree;
    int             swapCached;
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
    
    int             mtu;
    int             packetsReceived;
    int             packetsSend;
};