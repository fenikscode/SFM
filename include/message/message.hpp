#pragma once

#include    "common/common.hpp"    //Contain all useful libs

#include    "common/dataset.hpp"

class Message
{
    private:
        messageTypes            msgTyp;
        messageVersion          version;
        uint32_t                length;
        std::string             data;

        uint8_t                 cacheBuffer;
        
    public:
        Message();
        Message(messageTypes mType, messageVersion mVersion, std::string data);
        ~Message();

        bool networkToHost(const std::vector<uint8_t>& recvMessage);   //This function overwrites the content of the object
        std::vector<uint8_t> hostToNetwork();    //This function generate byte-stream for sending

        void changeTyp(const messageTypes &newTyp);
        void changeVersion(const messageVersion newVersion);
        void changeData(const std::string &newData);

        messageTypes getTyp();
        messageVersion getVersion();
        std::string getData();

};