#include "connection.hpp"

/**
 * @brief Class connection::connection method section
 */

Connection::Connection()
{
    // This default constructor setup all values

    socketAddr.sin6_family = AF_INET6;
    socketAddr.sin6_addr = in6addr_any;
    socketAddr.sin6_port = htons(0);    //Default value WILL be change in creation of FD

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
    socketAddr.sin6_family = AF_INET6;

    if(ipToSet.empty())
    {
        throw std::invalid_argument("Connection: Constrator failed - Empty IP");
    }
    else
    {
        in_addr v4Cache;
        // Here is check what IP version will be used
        if(inet_pton(AF_INET6, ipToSet.c_str(), &(socketAddr.sin6_addr)))
        {
            logSys(DEBUG, "IPv6");
            ipAddress = ipToSet;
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
            throw std::invalid_argument("Connection: Constrator failed - Invalid IPv4/IPv6 address");
        }
    }
    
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
            close(FD[DISCOVERY]);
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

/**
 * @brief Class maestro::maestro method section
 */

Maestro::Maestro() : Connection::Connection()
{
    clusterID = 0;
    clusterName = "undefined";
}

Maestro::Maestro(
    int ID,
    std::string name
) : Connection::Connection()
{
    clusterID = ID;
    clusterName = name;
}

Maestro::Maestro(
    int ID,
    std::string name,
    std::string ipToSet
) : Connection::Connection(ipToSet)
{
    clusterID = ID;
    clusterName = name;
}

Maestro::~Maestro()
{

}

void Maestro::bindConnection(connectionType choosen)
{

    const int enabler = 1;  //This line exist because can't use &(int){1} in setsockopt
    switch (choosen)
    {
    case DISCOVERY:
        socketAddr.sin6_port = htons(DISCOVERY_PORT);
        if((FD[DISCOVERY] == -1) || (bind(FD[DISCOVERY], (const sockaddr *)(&socketAddr), sizeof(socketAddr))))
        {
            logSys(ERROR, "Maestro: bindConnection(DISCOVERY) failed!");
        }
        
        if (setsockopt(FD[DISCOVERY], SOL_SOCKET, SO_REUSEADDR, &enabler, sizeof(enabler)) < 0)
        {
            logSys(ERROR, "Maestro: bindConnection(DISCOVERY) - Setsockopt operation failed!");
        }
        
        break;
    case COMMUNICATION:
        socketAddr.sin6_port = htons(COMMUNICATION_PORT);
        if((FD[COMMUNICATION] == -1) || (bind(FD[COMMUNICATION], (const sockaddr *)(&socketAddr), sizeof(socketAddr))))
        {
            logSys(ERROR, "Maestro: bindConnection(COMMUNICATION) failed!");
        }    
        
        if (setsockopt(FD[COMMUNICATION], SOL_SOCKET, SO_REUSEADDR, &enabler, sizeof(enabler)) < 0)
        {
            logSys(ERROR, "Maestro: bindConnection(COMMUNICATION) - Setsockopt operation failed!");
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
        // mainWorkers[DISCOVERY] = std::thread(&Maestro::startListening, this);
        break;
    
    case COMMUNICATION:
        communicationWorker = std::thread(&Maestro::startListening, this);
        break;
    
    default:
        break;
    }
}

void Maestro::startListening()
{
    if(listen(FD[COMMUNICATION], MAX_QUEUE))
    {
        logSys(ERROR, "Listen operation failed!");
    }
    while (true)
    {
        logSys(DEBUG, "Maestro: Inside Thread");
    }
    
    
    // unsigned int microsecond = 1000000;
    // usleep(30 * microsecond);//sleeps for 3 second

    // communicationWorker.join();
}

void Maestro::acceptRequest()
{

}

void Maestro::createCluster()
{

}

void Maestro::modifiedCluster()
{

}

void Maestro::deleteCluster()
{

}

void Maestro::addNodeToCluster()
{

}

void Maestro::deleteNodeFromCluster()
{

}

void Maestro::checkNodeStatus()
{

}

/**
 * @brief Class node::node method section
 */

Node::Node()
{

}

Node::~Node()
{

}

void Node::findMaestroServer()
{

}

void Node::joinCluster()
{

}

void Node::leaveCluster()
{

}

void Node::queryHardware()
{

}

void Node::querySystemInfo()
{

}

void Node::queryLoad()
{

}

void Node::executeCommand()
{

}
