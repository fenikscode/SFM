#pragma once

#include    "common/common.hpp"    //Contain all useful libs

#include    "common/dataset.hpp"

class Message
{
    private:
        messageTypes        msgTyp;
        messageVersion      version;
        uint32_t            length;
        std::string         data;
        
    public:
        Message();
        Message(messageTypes mType, messageVersion mVersion, uint32_t len, std::string data);
        ~Message();

        std::string networkToHost();
        std::string hostToNetwork();
};