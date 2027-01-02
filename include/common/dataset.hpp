#pragma once

#include    "common/common.hpp"    //Contain all useful libs

#define     DISCOVERY_PORT      56650
#define     COMMUNICATION_PORT  56651
#define     MAX_QUEUE           10
#define     MAX_BUFFER          2048
#define     HEADER_SIZE         6
#define     NODE_DATABASE_SIZE  16

#define     UNIT_SEPARATOR      "\x1F"  //This character is crusial for serialization!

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
    COMMUNICATION_CPU_STATIC,
    COMMUNICATION_CPU_DYNAMIC,
    COMMUNICATION_MEMORY,
    COMMUNICATION_STORAGE,
    COMMUNICATION_INTERFACE,
    COMMUNICATION_SUCCESS
};

enum class messageVersion : uint8_t
{
    UNDEFINED,
    ALPHA
};