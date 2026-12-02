#include "connection.hpp"

/**
 * @brief Class connection::connection method section
 */

connection::connection()
{

    port = DISCOVERY_PORT;
    isConnectionOpen = 0;

    socketAddr.sin_family = AF_INET;
    socketAddr.sin_addr.s_addr = htonl(INADDR_ANY);
    socketAddr.sin_port = htonl(port); //Main port for communitation

    socketAddr6.sin6_family = AF_INET6;
    socketAddr6.sin6_addr = in6addr_any;
    socketAddr.sin_port = htonl(port); //Main port for communitation

    //Small workaround for C
    //Function below requierd char * pointer fuck hell!
    inet_ntop(AF_INET, &(socketAddr.sin_addr), ipAddress.data(), INET_ADDRSTRLEN);
}

connection::connection(socketTyp typeToSet, std::string ipToSet, int portToSet)
{
    isConnectionOpen = 0;

    if(portToSet == DISCOVERY_PORT)
        port = DISCOVERY_PORT;
    else if(portToSet == COMMUNICATION_PORT)
        port = COMMUNICATION_PORT;
    else
        throw std::invalid_argument("PORT NUMBER INVALID");
    
    sockType = typeToSet;
    ipAddress = ipToSet;
    
    if(typeToSet == IPV4_COMMUNICATION || typeToSet == IPV4_DISCOVERY)
    {
        inet_pton(AF_INET, ipToSet.data(), &(socketAddr.sin_addr));
        socketAddr.sin_family = AF_INET;
        socketAddr.sin_port = htonl(port); //Main port for communitation
    }

    if(typeToSet == IPV6_COMMUNICATION || typeToSet == IPV6_DISCOVERY)
    {
        inet_pton(AF_INET6, ipToSet.data(), &(socketAddr6.sin6_addr));
        socketAddr6.sin6_family = AF_INET6;
        socketAddr6.sin6_addr = in6addr_any;
        socketAddr6.sin6_port = htonl(port); //Main port for communitation
    }    
}

connection::~connection()
{
    if(isConnectionOpen)
    {
        shutdown(FD, SHUT_RDWR);
        logSys(WARNING, "Socket closed on destruction");
    }
}

void connection::createConnection(socketTyp choosen)
{
    switch (choosen)
    {
    case IPV4_COMMUNICATION:
        if((FD = socket(AF_INET, SOCK_STREAM, 0)) < 0)
        {
            logSys(ERROR, "Socket creation failed!");
        }
        else
            isConnectionOpen = 1;
        break;
    case IPV6_COMMUNICATION:
        if((FD = socket(AF_INET6, SOCK_STREAM, 0)) < 0)
        {
            logSys(ERROR, "Socket creation failed!");
        }
        else
            isConnectionOpen = 1;
        break;
    case IPV4_DISCOVERY:
        if((FD = socket(AF_INET, SOCK_DGRAM, 0)) < 0)
        {
            logSys(ERROR, "Socket creation failed!");
        }
        else
            isConnectionOpen = 1;
        break;
    case IPV6_DISCOVERY:
        if((FD = socket(AF_INET6, SOCK_DGRAM, 0)) < 0)
        {
            logSys(ERROR, "Socket creation failed!");
        }
        else
            isConnectionOpen = 1;
        break;
    default:
        logSys(ERROR, "Type not definied!");
        break;
    }
    
}

void connection::sendMessage()
{
    
}
void connection::recvMessage()
{
    
}
void connection::closeConnection()
{
    if(isConnectionOpen)
    {
        shutdown(FD, SHUT_RDWR);
        isConnectionOpen = 0;
    }
    else
        logSys(WARNING, "Socket is close");

}

int connection::getFD()
{
    return FD;
}

int connection::getPort()
{
    return port;
}

std::string connection::getIPAddress()
{
    return ipAddress;
}

void connection::setIPAddress()
{

}

void connection::setPort(int portToSet)
{
    switch (portToSet)
    {
    case DISCOVERY_PORT:
        port = DISCOVERY_PORT;
        break;
    
    case COMMUNICATION_PORT:
        port = COMMUNICATION_PORT;
        break;

    default:
        logSys(ERROR, "Port number invaild!");
        break;
    }
}

/**
 * @brief Class maestro::maestro method section
 */

maestro::maestro()
{

}
maestro::~maestro()
{

}

void maestro::bindConnection()
{

}

void maestro::startListening()
{

}

void maestro::acceptRequest()
{

}

void maestro::createCluster()
{

}

void maestro::modifiedCluster()
{

}

void maestro::deleteCluster()
{

}

void maestro::addNodeToCluster()
{

}

void maestro::deleteNodeFromCluster()
{

}

void maestro::checkNodeStatus()
{

}

/**
 * @brief Class node::node method section
 */

node::node()
{

}

node::~node()
{

}

void node::findMaestroServer()
{

}

void node::joinCluster()
{

}

void node::leaveCluster()
{

}

void node::queryHardware()
{

}

void node::querySystemInfo()
{

}

void node::queryLoad()
{

}

void node::executeCommand()
{

}
