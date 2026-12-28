#include    "message/message.hpp"
#include    "logSystem/logSystem.hpp"

Message::Message()
{
    msgTyp = messageTypes::UNDEFINED;
    version = messageVersion::UNDEFINED;
    length = 0;
    data = "";
}

Message::Message(
    messageTypes mType,
    messageVersion mVersion,
    std::string data
)
{
    this->msgTyp = mType;
    this->version = mVersion;
    this->length = 0;
    this->data = data;
}

Message::~Message()
{

}

bool Message::networkToHost(const std::vector<uint8_t>& recvMessage)
{
    if(recvMessage.size() < HEADER_SIZE)
    {
        logSys(ERROR, "Message: networkToHost - Data size invalid!");
        return false;
    }

    uint8_t _mTyp;
    uint8_t _ver;
    uint32_t _len;

    std::memcpy(&_mTyp, recvMessage.data() + 0, sizeof(_mTyp));
    std::memcpy(&_ver, recvMessage.data() + 1, sizeof(_ver));
    std::memcpy(&_len, recvMessage.data() + 2, sizeof(_len));

    _len = ntohl(_len);

    if(_mTyp == 0 || _mTyp > static_cast<uint8_t>(messageTypes::COMMUNICATION_SUCCESS))
    {
        logSys(ERROR, "Message: networkToHost - messageTypes invalid!");
        return false;
    }

    if(_ver == 0 || _ver > static_cast<uint8_t>(messageVersion::ALPHA))
    {
        logSys(ERROR, "Message: networkToHost - messageVersion invalid!");
        return false;
    }

    if(_len != (recvMessage.size() - HEADER_SIZE))
    {
        logSys(ERROR, "Message: networkToHost - length mismatch!");
        return false;
    }

    msgTyp = static_cast<messageTypes>(_mTyp);
    version = static_cast<messageVersion>(_ver);
    length  = _len;
    data.assign(recvMessage.begin() + HEADER_SIZE, recvMessage.begin() + HEADER_SIZE + length);

    return true;
}

std::vector<uint8_t> Message::hostToNetwork()
{
    std::vector<uint8_t> cacheBuffer;
    size_t payloadSize = data.size();

    // 0 = msgTyp   1 = version     2-5 = length    6-2047 = data 
    // 1 byte       1 byte          4 bytes         2041 bytes <- limit

    if(data.size() > (MAX_BUFFER-HEADER_SIZE))
    {
        logSys(WARNING, "Message: hostToNetwork() - Data exceeds MAX_BUFFER!");
        logSys(INFO, "Message: hostToNetwork() - Data will be trim");
        payloadSize = MAX_BUFFER-HEADER_SIZE;
    }

    length = htonl(static_cast<uint32_t>(payloadSize));

    cacheBuffer.resize(HEADER_SIZE + payloadSize);

    std::memcpy(cacheBuffer.data() + 0, &msgTyp, sizeof(msgTyp));
    std::memcpy(cacheBuffer.data() + 1, &version, sizeof(version));
    std::memcpy(cacheBuffer.data() + 2, &length, sizeof(length));
    std::memcpy(cacheBuffer.data() + HEADER_SIZE, data.data(), data.size());

    return cacheBuffer;
}

void Message::changeTyp(const messageTypes &newTyp)
{
    msgTyp = newTyp;
}

void Message::changeVersion(const messageVersion newVersion)
{
    version = newVersion;
}

void Message::changeData(const std::string &newData)
{
    if(newData.empty())
    {
        logSys(ERROR, "Message: changeData() - Data can't be empty!");
    }
    else
    {
        data = newData;
    }
}

messageTypes Message::getTyp()
{
    return msgTyp;
}

messageVersion Message::getVersion()
{
    return version;
}

std::string Message::getData()
{
    return data;
}