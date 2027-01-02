#include "connection/connection.hpp"

/**
 * @brief Class connection::connection method section
 */

Connection::Connection()
{
    // This default constructor setup all values

    std::memset(&socketAddr, 0, sizeof(sockaddr_in6));   // Clean memory
    std::memset(&peerAddr, 0, sizeof(sockaddr_in6));   // Clean memory

    this->socketAddr.sin6_family = AF_INET6;
    this->socketAddr.sin6_addr = in6addr_any;
    this->socketAddr.sin6_port = htons(0);    //Default value WILL be change in creation of FD

    this->peerAddr.sin6_family = AF_INET6;

    //Small workaround for C
    //Function below requierd char * pointer

    inet_ntop(AF_INET6, &(socketAddr.sin6_addr), ipAddress.data(), INET6_ADDRSTRLEN);   
}

Connection::Connection(std::string ipToSet)
{
    /**
     * @brief   Constrator will check which values are set to specified 
     *          mode of operation.
     */

    std::memset(&socketAddr, 0, sizeof(sockaddr_in6));   // Clean memory
    std::memset(&peerAddr, 0, sizeof(sockaddr_in6));   // Clean memory
    this->socketAddr.sin6_family = AF_INET6;
    this->ipAddress = ipToSet;

    this->peerAddr.sin6_family = AF_INET6;

    setSocketStruct(ipToSet);
    
}

Connection::~Connection()
{
    this->closeAllConnection();
}

void Connection::createDiscovery()
{
    if(FD[DISCOVERY] != -1)
        logSys(WARNING, "Connection: createDiscovery() failed - File descriptor exist!");
    else
    {
        int cacheFD;

        if((cacheFD = socket(AF_INET6, SOCK_DGRAM, 0)) < 0)
        {
            logSys(ERROR, "Connection: Socket creation failed!");
        }
        else
        {
            FD[DISCOVERY] = cacheFD;
        }
    }
}
void Connection::createCommunication()
{

    if(FD[COMMUNICATION] != -1)
        logSys(WARNING, "Communication FD already exist");
    else
    {
        int cacheFD;
        if((cacheFD = socket(AF_INET6, SOCK_STREAM, 0)) < 0)
        {
            logSys(ERROR, "Connection: Socket creation failed!");
        }
        else
        {
            FD[COMMUNICATION] = cacheFD;
        }
    }
}
void Connection::closeConnection(connectionType choosen)
{
    switch (choosen)
    {
    case DISCOVERY:
        if(FD[DISCOVERY] != -1)
        {
            shutdown(FD[DISCOVERY], SHUT_RDWR);
            close(FD[DISCOVERY]);
            FD[DISCOVERY] = -1;
            logSys(INFO, "Connection: DISCOVERY closing");
        }
        else
            logSys(INFO, "Connection: DISCOVERY is closed");
        break;
    case COMMUNICATION:
        if(FD[COMMUNICATION] != -1)
        {
            shutdown(FD[COMMUNICATION], SHUT_RDWR);
            close(FD[COMMUNICATION]);
            FD[COMMUNICATION] = -1;
            logSys(INFO, "Connection: COMMUNICATION closing");
        }
        else
            logSys(INFO, "Connection: COMMUNICATION is closed");
        break;
    default:
        logSys(ERROR, "Connection: closeConnection() - Invalid argument!");
        break;
    }
}

void Connection::closeAllConnection()
{
    this->closeConnection(DISCOVERY);
    this->closeConnection(COMMUNICATION);
}

int Connection::getDiscoveryFD()
{
    return FD[0];
}

int Connection::getCommunicationFD()
{
    return FD[1];
}

std::string Connection::getIPaddress()
{
    return ipAddress;
}

void Connection::setSocketStruct(std::string ipToSet)
{
    if(ipToSet.empty())
    {
        throw std::invalid_argument("Connection: setSocketStruct() failed - Empty IP");
    }
    else
    {
        in_addr v4Cache;
        // Here is check what IP version will be used
        if(inet_pton(AF_INET6, ipToSet.c_str(), &(socketAddr.sin6_addr)))
        {
            logSys(DEBUG, "IPv6");
        }
        else if(inet_pton(AF_INET, ipToSet.c_str(), &v4Cache))
        {
            logSys(DEBUG, "IPv4");
            socketAddr.sin6_addr.s6_addr[10] = 0xff;
            socketAddr.sin6_addr.s6_addr[11] = 0xff;
            std::memcpy(&socketAddr.sin6_addr.s6_addr[12], &v4Cache, sizeof(v4Cache));
        }
        else
        {
            throw std::invalid_argument("Connection: setSocketStruct() failed - Invalid IPv4/IPv6 address");
        }
    }
}

void Connection::setSocketStruct(std::string ipToSet, int portToSet)
{
    if(ipToSet.empty())
    {
        throw std::invalid_argument("Connection: setSocketStruct() failed - Empty IP");
    }
    else if(portToSet >= 1 && portToSet <= 65535)
    {
        in_addr v4Cache;
        socketAddr.sin6_port = htons(portToSet);
        // Here is check what IP version will be used
        if(inet_pton(AF_INET6, ipToSet.c_str(), &(socketAddr.sin6_addr)))
        {
            logSys(DEBUG, "IPv6");
        }
        else if(inet_pton(AF_INET, ipToSet.c_str(), &v4Cache))
        {
            logSys(DEBUG, "IPv4");
            socketAddr.sin6_addr.s6_addr[10] = 0xff;
            socketAddr.sin6_addr.s6_addr[11] = 0xff;
            std::memcpy(&socketAddr.sin6_addr.s6_addr[12], &v4Cache, sizeof(v4Cache));
        }
        else
        {
            throw std::invalid_argument("Connection: setSocketStruct() failed - Invalid IPv4/IPv6 address");
        }
    }
    else
    {
        throw std::invalid_argument("Connection: setSocketStruct() failed - Port number out of range");
    }
}

void Connection::setPeerStruct(std::string ipToSet)
{
    if(ipToSet.empty())
    {
        throw std::invalid_argument("Connection: setSocketStruct() failed - Empty IP");
    }
    else
    {
        in_addr v4Cache;
        // Here is check what IP version will be used
        if(inet_pton(AF_INET6, ipToSet.c_str(), &(peerAddr.sin6_addr)))
        {
            logSys(DEBUG, "IPv6");
        }
        else if(inet_pton(AF_INET, ipToSet.c_str(), &v4Cache))
        {
            logSys(DEBUG, "IPv4");
            peerAddr.sin6_addr.s6_addr[10] = 0xff;
            peerAddr.sin6_addr.s6_addr[11] = 0xff;
            std::memcpy(&peerAddr.sin6_addr.s6_addr[12], &v4Cache, sizeof(v4Cache));
        }
        else
        {
            throw std::invalid_argument("Connection: setSocketStruct() failed - Invalid IPv4/IPv6 address");
        }
    }
}

void Connection::setPeerStruct(std::string ipToSet, int portToSet)
{
    if(ipToSet.empty())
    {
        throw std::invalid_argument("Connection: setSocketStruct() failed - Empty IP");
    }
    else if(portToSet >= 1 && portToSet <= 65535)
    {
        in_addr v4Cache;
        peerAddr.sin6_port = htons(portToSet);
        // Here is check what IP version will be used
        if(inet_pton(AF_INET6, ipToSet.c_str(), &(peerAddr.sin6_addr)))
        {
            logSys(DEBUG, "IPv6");
        }
        else if(inet_pton(AF_INET, ipToSet.c_str(), &v4Cache))
        {
            logSys(DEBUG, "IPv4");
            peerAddr.sin6_addr.s6_addr[10] = 0xff;
            peerAddr.sin6_addr.s6_addr[11] = 0xff;
            std::memcpy(&peerAddr.sin6_addr.s6_addr[12], &v4Cache, sizeof(v4Cache));
        }
        else
        {
            throw std::invalid_argument("Connection: setSocketStruct() failed - Invalid IPv4/IPv6 address");
        }
    }
    else
    {
        throw std::invalid_argument("Connection: setSocketStruct() failed - Port number out of range");
    }
}

/**
 * @brief Class maestro::maestro method section
 */

Maestro::Maestro() : Connection(), cluster(0, "undefined", NODE_DATABASE_SIZE) {}

Maestro::Maestro(
    int ID,
    std::string name,
    u_int16_t sizeOfDatabase
) : Connection(), cluster(ID, name, sizeOfDatabase) {}

Maestro::Maestro(
    int ID,
    std::string name,
    u_int16_t sizeOfDatabase,
    std::string ipToSet
) : Connection(ipToSet), cluster(ID, name, sizeOfDatabase) {}

Maestro::~Maestro()
{

}

void Maestro::bindConnection(connectionType choosen, const std::string& ipToSet)
{

    const int enabler = 1;  //This line exist because can't use &(int){1} in setsockopt
    switch (choosen)
    {
    case DISCOVERY:
        setSocketStruct(ipToSet, DISCOVERY_PORT); //This line is for testing
        
        if (setsockopt(FD[DISCOVERY], SOL_SOCKET, SO_REUSEADDR, &enabler, sizeof(enabler)) < 0)
        {
            logSys(ERROR, "Maestro: bindConnection(DISCOVERY) - Setsockopt (SO_REUSEADDR) operation failed!");
        }

        if (setsockopt(FD[DISCOVERY], SOL_SOCKET, SO_BROADCAST, &enabler, sizeof(enabler)) < 0)
        {
            logSys(ERROR, "Maestro: bindConnection(DISCOVERY) - Setsockopt (SO_BROADCAST) operation failed!");
        }
        
        if((FD[DISCOVERY] == -1) || (bind(FD[DISCOVERY], (const sockaddr *)(&socketAddr), sizeof(socketAddr))))
        {
            logSys(ERROR, "Maestro: bindConnection(DISCOVERY) failed!");
        }
        
        break;
    case COMMUNICATION:
        socketAddr.sin6_port = htons(COMMUNICATION_PORT);
        
        if (setsockopt(FD[COMMUNICATION], SOL_SOCKET, SO_REUSEADDR, &enabler, sizeof(enabler)) < 0)
        {
            logSys(ERROR, "Maestro: bindConnection(COMMUNICATION) - Setsockopt operation failed!");
        }
        
        if((FD[COMMUNICATION] == -1) || (bind(FD[COMMUNICATION], (const sockaddr *)(&socketAddr), sizeof(socketAddr))))
        {
            logSys(ERROR, "Maestro: bindConnection(COMMUNICATION) failed!");
        }    
        break;
    default:
        logSys(ERROR, "Maestro: bindConnection() - Invalid argument!");
        break;
    }
}

void Maestro::startServer(connectionType choosen)
{
    switch (choosen)
    {
    case DISCOVERY:
        discoveryThreadFlag = true;
        discoveryWorker = std::thread(&Maestro::discoveryHandler, this);
        break;
    
    case COMMUNICATION:
        communicationThreadFlag = true;
        communicationWorker = std::thread(&Maestro::startListening, this);
        break;
    
    default:
        logSys(ERROR, "Maestro: startServer() - Invalid argument!");
        break;
    }
}

void Maestro::showDashboard()
{
    while(true)
    {
        clearAndSet();
        drawBoundry();
        drawText("MAESTRO - CLUSTER DASHBOARD");

        for(const auto& n : cluster.getNodes())
        {
            drawFiller(1);

            const auto& m = n.memoryInfo;
            double swapUsed = 0.0;

            if(m.swapTotal > 0)
                swapUsed = 100.0 * (m.swapTotal - m.swapFree) / m.swapTotal;

            drawText("ID: " + std::to_string(n.nodeID));
            drawText("NAME: " + n.nodeName);
            drawText("STATUS: " + std::string(n.currentStatus == HEALTHY ? "UP" : "DOWN"));
            drawText("MODEL: " + n.cpuInfo.model);
            drawText("CPU LOAD: " + std::to_string(n.cpuInfo.activeUsage) + "%");
            drawText("RAM USAGE: " + std::to_string((100.0f * n.memoryInfo.memAvailable) / n.memoryInfo.memTotal) + "%");
            drawText("SWAP USAGE: " + std::to_string(swapUsed) + "%");
        }

        drawFiller(1);
        drawText("Ctrl+C to quit");
        drawBoundry();
        
        sleep(1);
    }
}

void Maestro::startListening()
{
    logSys(INFO, "COMMUNICATION: Listening...");

    if(listen(FD[COMMUNICATION], MAX_QUEUE))
    {
        logSys(ERROR, "Maestro: startListening() failed!");
    }
    while (true)
    {
        sockaddr_in6 nodeAddr{};
        socklen_t nodeLen = sizeof(nodeAddr);

        int clientFD = accept(FD[COMMUNICATION], (sockaddr *)&nodeAddr, &nodeLen);

        if(clientFD < 0)
        {
            logSysError(errno);
            logSys(ERROR, "Maestro: startListening() - accept failed!");
            break;
        }

        logSys(INFO, "Maestro: New request - COMMUNICATION");

        std::thread(&Maestro::communicationHandler, this, clientFD, nodeAddr).detach();
    }
}

void Maestro::discoveryHandler()
{

    std::vector<uint8_t> mainBuffer;

    while (true)
    {
        int n;
        std::memset(&peerAddr, 0, sizeof(sockaddr_in6));   // Clean memory

        mainBuffer.resize(MAX_BUFFER);

        logSys(INFO, "DISCOVERY: Waiting for message...");

        Message newRespond;     //This is empty object

        socklen_t peerLen = sizeof(peerAddr);

        n = recvfrom(FD[DISCOVERY], mainBuffer.data(), mainBuffer.size(), 0, (sockaddr *)(&peerAddr), &peerLen);

        logSys(DEBUG, "Recived data");
        logSys(DEBUG, "N value is: " + std::to_string(n));

        if(n < 0)
        {
            logSysError(errno);
            logSys(ERROR, "Maestro: discoveryHandler - recv failed!");
            continue;
        }

        mainBuffer.resize(n);

        if(!newRespond.networkToHost(mainBuffer))
        {
            continue;
        }

        logSys(DEBUG, newRespond.getData());

        auto nodeData = split(newRespond.getData(), UNIT_SEPARATOR);
        
        switch(newRespond.getTyp())
        {
            case messageTypes::DISCOVERY_REQUEST:
            {
                if(nodeData.size() != 3)
                {
                    logSys(WARNING, "Maestro: discoveryHandler - bad discovery payload");
                    continue;
                }

                int id;
                
                try
                {
                    id = std::stoi(nodeData[0]);
                }
                catch(const std::exception&)
                {
                    continue;
                }

                nodeTable newNode{};

                newNode.nodeID    = id;
                newNode.nodeName  = nodeData[1];
                newNode.addressIP = nodeData[2];
                cluster.addNode(newNode);

                break;
            }
            default:
            {
                logSys(ERROR, "Maestro: discoveryHandler - messageTyp invalid!");
                break;
            }

        }
        
        logSys(INFO, "DISCOVERY: Message recv!");
        logSys(DEBUG, newRespond.getData());

        std::string maestroPayload;

        maestroPayload = std::to_string(cluster.getID()) + UNIT_SEPARATOR + cluster.getName() + UNIT_SEPARATOR + ipAddress; 

        newRespond.changeTyp(messageTypes::DISCOVERY_REPLAY);
        newRespond.changeData(maestroPayload);
        
        mainBuffer = newRespond.hostToNetwork();

        if (sendto(FD[DISCOVERY], mainBuffer.data(), mainBuffer.size(), 0, (const sockaddr *)(&peerAddr), (sizeof(peerAddr))) < 0)
        {
            logSys(ERROR, "Maestro: discoveryHandler() - Sendto failed!");
        }

    }
    
}

void Maestro::communicationHandler(int requestFD, sockaddr_in6 peerAddr)
{
    std::vector<uint8_t> mainBuffer;

    while (true)
    {
        int n;
        Message msgRequest;

        mainBuffer.resize(MAX_BUFFER);
        n = recv(requestFD, mainBuffer.data(), mainBuffer.size(), 0);
        if(n <= 0)
        {
            if(n < 0)
            {
                logSysError(errno);
                logSys(ERROR, "Maestro: communicationHandler - recv failed!");
            }
            else
            {
                logSys(INFO, "Maestro: Client closed the connection");
            }
            break;
        }
        mainBuffer.resize(n);

        if(!msgRequest.networkToHost(mainBuffer))
        {
            break;
        }

        logSys(DEBUG, msgRequest.getData());

        auto nodeData = split(msgRequest.getData(), UNIT_SEPARATOR);
        
        switch(msgRequest.getTyp())
        {
            case messageTypes::COMMUNICATION_INFO:
            {
                
            }
            case messageTypes::COMMUNICATION_CPU_STATIC:
            {
                try
                {
                    cpu cpuData{};
                    cpuData.model = nodeData[1];
                    cpuData.architecture = nodeData[2];
                    cpuData.coreCount = std::stoi(nodeData[3]);
                    cpuData.threadCount = std::stoi(nodeData[4]);
                    cpuData.activeUsage = 0.0f;

                    if(!cluster.updateCPUStatic(std::stoi(nodeData[0]), cpuData))
                    {
                        logSys(WARNING, "Maestro: CPU update from unknown node");
                    }
                }
                catch(const std::exception&)
                {
                    logSys(WARNING, "Maestro: CPU update - Bad node ID");
                }
                break;
            }
            case messageTypes::COMMUNICATION_CPU_DYNAMIC:
            {
                try
                {
                    if(!cluster.updateCPUDynamic(std::stoi(nodeData[0]), std::stof(nodeData[1])))
                    {
                        logSys(WARNING, "Maestro: CPU update from unknown node");
                    }
                }
                catch(const std::exception&)
                {
                    logSys(WARNING, "Maestro: CPU update - Bad node ID");
                }
                break;
            }
            case messageTypes::COMMUNICATION_MEMORY:
            {
                try
                {
                    memory memData{};
                    memData.memTotal = std::stoll(nodeData[1]);
                    memData.memAvailable = std::stoll(nodeData[2]);
                    memData.swapTotal = std::stoll(nodeData[3]);
                    memData.swapFree = std::stoll(nodeData[4]);

                    if(!cluster.updateMemory(std::stoi(nodeData[0]), memData))
                    {
                        logSys(WARNING, "Maestro: Memory update from unknown node");
                    }
                }
                catch(const std::exception&)
                {
                    logSys(WARNING, "Maestro: Memory update - Bad node ID");
                }
                break;
            }
            case messageTypes::COMMUNICATION_STORAGE:
            {
                
            }
            case messageTypes::COMMUNICATION_INTERFACE:
            {
                
            }
            default:
            {
                logSys(ERROR, "Maestro: communicationHandler - messageTyp invalid!");
                break;
            }

        }

        msgRequest.changeTyp(messageTypes::COMMUNICATION_SUCCESS);
        msgRequest.changeData("OK");

        mainBuffer = msgRequest.hostToNetwork();

        if(send(requestFD, mainBuffer.data(), mainBuffer.size(), MSG_NOSIGNAL) < 0)
        {
            logSysError(errno);
            break;
        }
    }
    close(requestFD);
}

/**
 * @brief Class node::node method section
 */

Node::Node() : Connection()
{
    this->nodeID = 0;
    this->nodeName = "undefined";
}

Node::Node(
    int ID,
    std::string name
) : Connection()
{
    this->nodeID = ID;
    this->nodeName = name;
}

Node::Node(
    int ID,
    std::string name,
    std::string ipToSet
) : Connection(ipToSet)
{
    this->nodeID = ID;
    this->nodeName = name;
}

Node::~Node()
{

}

void Node::findMaestroServer(std::string broadcastAddress)
{
    const int enabler = 1;  //This line exist because can't use &(int){1} in setsockopt again!
    std::vector<uint8_t> mainBuffer;

    int n;

    if (setsockopt(FD[DISCOVERY], SOL_SOCKET, SO_BROADCAST, &enabler, sizeof(enabler)) < 0)
    {
        logSys(ERROR, "Node: findMaestroServer() - Setsockopt operation failed!");
    }

    timeval tv{};
    tv.tv_sec = 2;
    if (setsockopt(FD[DISCOVERY], SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv)) < 0)
    {
        logSys(ERROR, "Node: findMaestroServer() - Setsockopt operation failed!");
    }

    setSocketStruct(broadcastAddress, DISCOVERY_PORT);

    std::string nodePayload;

    logSys(INFO, ipAddress);

    nodePayload = std::to_string(nodeID) + UNIT_SEPARATOR + nodeName + UNIT_SEPARATOR + ipAddress; 

    Message newRequest(
        messageTypes::DISCOVERY_REQUEST,
        messageVersion::ALPHA,
        nodePayload
    );

    // logSys(DEBUG, "Payload: " + nodePayload);

    mainBuffer = newRequest.hostToNetwork();

    if (sendto(FD[DISCOVERY], mainBuffer.data(), mainBuffer.size(), 0, (const sockaddr *)(&socketAddr), (sizeof(socketAddr))) < 0)
    {
        logSys(ERROR, "Node: findMaestroServer() - Sendto failed!");
    }

    mainBuffer.resize(MAX_BUFFER);

    n = recv(FD[DISCOVERY], mainBuffer.data(), mainBuffer.size(), 0);

    // logSys(DEBUG, "Recived data");
    // logSys(DEBUG, "N value is: " + std::to_string(n));

    if(n < 0)
    {
        logSysError(errno);
        logSys(ERROR, "Node: discoveryHandler - Recv failed!");
        return;
    }

    mainBuffer.resize(n);
    if(!newRequest.networkToHost(mainBuffer))
    {
        return;
    }

    // logSys(DEBUG, newRequest.getData());

    auto clusterData = split(newRequest.getData(), UNIT_SEPARATOR);

    switch(newRequest.getTyp())
    {
        case messageTypes::DISCOVERY_REPLAY:
        {
            clusterID = std::stoi(clusterData[0]);
            clusterName = clusterData[1];
            clusterIP = clusterData[2];
            
            break;
        }
        default:
        {
            logSys(ERROR, "Node: findMaestroServer - messageTyp invalid!");
            break;
        }

    }

}

void Node::connectToMaestro()
{
    setPeerStruct(clusterIP, COMMUNICATION_PORT);

    logSys(INFO, clusterIP);
    logSys(INFO, "COMMUNICATION: Try to connect...");

    socklen_t peerLen = sizeof(peerAddr);


    if(connect(FD[COMMUNICATION], (sockaddr *)(&peerAddr), peerLen) < 0)
    {
        logSysError(errno);
        logSys(ERROR, "Node: connectToMaestro() - failed!");
        exit(1);
    }

    logSys(INFO, "COMMUNICATION: Channel Established!");

}

void Node::sendUpdateToMaestro(messageTypes mTyp)
{
    
    int n;
    std::vector<uint8_t> mainBuffer;
    std::string payload;

    Message newPacket;

    mainBuffer.resize(MAX_BUFFER);
    newPacket.changeTyp(mTyp);
    newPacket.changeVersion(messageVersion::ALPHA);

    switch(mTyp)
    {
        case messageTypes::COMMUNICATION_INFO:
        {
            
            break;
        }
        case messageTypes::COMMUNICATION_CPU_STATIC:
        {
            logSys(ERROR, "Node: Sending COMMUNICATION_CPU_STATIC");
            payload = std::to_string(nodeID) + UNIT_SEPARATOR + cpuInfo.compressToStringStatic();
            break;
        }
        case messageTypes::COMMUNICATION_CPU_DYNAMIC:
        {
            logSys(ERROR, "Node: Sending COMMUNICATION_CPU_DYNAMIC");
            payload = std::to_string(nodeID) + UNIT_SEPARATOR + cpuInfo.compressToStringDynamic();
            break;
        }
        case messageTypes::COMMUNICATION_MEMORY:
        {
            logSys(ERROR, "Node: Sending COMMUNICATION_MEMORY");
            payload = std::to_string(nodeID) + UNIT_SEPARATOR + memoryInfo.compressToString();
            break;
        }
        case messageTypes::COMMUNICATION_STORAGE:
        {
            
            break;
        }
        case messageTypes::COMMUNICATION_INTERFACE:
        {
            
            break;
        }
        default:
        {
            logSys(ERROR, "Node: sendUpdateToMaestro - messageTyp invalid!");
            return;
        }

    }

    newPacket.changeData(payload);
    mainBuffer = newPacket.hostToNetwork();

    if(send(FD[COMMUNICATION], mainBuffer.data(), mainBuffer.size(), MSG_NOSIGNAL) < 0)
    {
        logSysError(errno);
        logSys(ERROR, "Node: sendUpdateToMaestro - Send failed!");
        return;
    }

    timeval tv{};
    tv.tv_sec = 3;
    setsockopt(FD[COMMUNICATION], SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));

    mainBuffer.resize(MAX_BUFFER);

    n = recv(FD[COMMUNICATION], mainBuffer.data(), mainBuffer.size(), 0);

    if(n < 0)
    {
        if(n < 0)
        {
            logSysError(errno);
        }
        logSys(ERROR, "Node: sendUpdateToMaestro - No reply");
        return;
    }

    mainBuffer.resize(n);

    Message reply;
    if(!reply.networkToHost(mainBuffer))
    {
        return;
    }

    if(reply.getTyp() != messageTypes::COMMUNICATION_SUCCESS)
    {
        logSys(ERROR, "Node: sendUpdateToMaestro - Unexpected reply");
        return;
    }

    logSys(INFO, "COMMUNICATION: Succesful Update!");
}

// void Node::staticUpdate()
// {

// }

// void Node::dynamicUpdate()
// {

// }

void Node::leaveCluster()
{

}

void Node::querySystemInfo()
{
    cpuInfo.runStaticQuery();
}

void Node::queryLoad()
{
    cpuInfo.runDynamicQuery();
    memoryInfo.runQueryMemory();
    memoryInfo.runQuerySwap();
}

void Node::executeCommand()
{

}