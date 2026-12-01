#include "connection.hpp"

/**
 * @brief Class connection::connection method section
 */

connection::connection()
{

    char cache[INET_ADDRSTRLEN];
    port = 56650;
    isConnectionOpen = 0;

    socketAddr.sin_family = AF_INET;
    socketAddr.sin_addr.s_addr = htonl(INADDR_ANY);
    socketAddr.sin_port = htonl(port); //Main port for communitation

    socketAddr6.sin6_family = AF_INET6;
    socketAddr6.sin6_addr = in6addr_any;
    socketAddr.sin_port = htonl(port); //Main port for communitation

    inet_ntop(AF_INET, &(socketAddr.sin_addr), cache, INET_ADDRSTRLEN);
    ipAddress = *cache;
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
    case IPV4:
        if((FD = socket(AF_INET, SOCK_STREAM, 0)) < 0)
        {
            logSys(ERROR, "Socket creation failed!");
        }
        else
            isConnectionOpen = 1;
        break;
    case IPV6:
        if((FD = socket(AF_INET6, SOCK_STREAM, 0)) < 0)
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

void connection::setPort()
{

}

/**
 * @brief Class maestro::mamethod estro section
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
