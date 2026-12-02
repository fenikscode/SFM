#include "connection.hpp"

/**
 * @brief Class connection::connection method section
 */

connection::connection()
{
    // This default constructor setup all values
    port = 0;

    socketAddr.sin_family = AF_INET;
    socketAddr.sin_addr.s_addr = htonl(INADDR_ANY);
    socketAddr.sin_port = htons(port); //Main port for communitation

    socketAddr6.sin6_family = AF_INET6;
    socketAddr6.sin6_addr = in6addr_any;
    socketAddr.sin_port = htons(port); //Main port for communitation

    //Small workaround for C
    //Function below requierd char * pointer fuck hell!
    inet_ntop(AF_INET, &(socketAddr.sin_addr), ipV4.data(), INET_ADDRSTRLEN);
    inet_ntop(AF_INET6, &(socketAddr6.sin6_addr), ipV6.data(), INET6_ADDRSTRLEN);
}

connection::connection(std::string ipToSet)
{
    //Another workaround for C
    //Function below requierd char * pointer fuck hell!

    if(inet_pton(AF_INET6, ipToSet.data(), &(socketAddr6.sin6_addr)))
    {
        socketAddr6.sin6_family = AF_INET6;
        socketAddr6.sin6_addr = in6addr_any;
        socketAddr6.sin6_port = htons(port); //Main port for communitation
        ipV6 = ipToSet;
    }
    // Here again :(
    else if(inet_pton(AF_INET, ipToSet.data(), &(socketAddr.sin_addr)))
    {
        socketAddr.sin_family = AF_INET;
        socketAddr.sin_port = htons(port); //Main port for communitation
        ipV4 = ipToSet;
    }
}

connection::~connection()
{
    closeConnection(DISCOVERY);
    closeConnection(COMMUNICATION);
}

void connection::createDiscovery()
{
    if(isDiscoveryOpen)
        logSys(WARNING, "Discovery FD already exist");
    else
    {
        if((cacheFD = socket(AF_INET, SOCK_DGRAM, 0)) < 0)
        {
            logSys(ERROR, "Socket creation failed!");
        }
        else
        {
            isDiscoveryOpen = true;
            FD[DISCOVERY] = cacheFD;
        }
        cacheFD = -1;
    }
}
void connection::createCommunication()
{

    if(isCommunicationOpen)
        logSys(WARNING, "Communication FD already exist");
    else
    {
        if((cacheFD = socket(AF_INET, SOCK_DGRAM, 0)) < 0)
        {
            logSys(ERROR, "Socket creation failed!");
        }
        else
        {
            isCommunicationOpen = true;
            FD[COMMUNICATION] = cacheFD;
        }
        cacheFD = -1;
    }
}
void connection::createDiscovery6()
{
    if(isDiscoveryOpen)
        logSys(WARNING, "Discovery FD already exist");
    else
    {
        if((cacheFD = socket(AF_INET, SOCK_DGRAM, 0)) < 0)
        {
            logSys(ERROR, "Socket creation failed!");
        }
        else
        {
            isDiscoveryOpen = true;
            FD[DISCOVERY] = cacheFD;
        }
        cacheFD = -1;
    }
}
void connection::createCommunication6()
{
    if(isCommunicationOpen)
        logSys(WARNING, "Communication FD already exist");
    else
    {
        if((cacheFD = socket(AF_INET, SOCK_DGRAM, 0)) < 0)
        {
            logSys(ERROR, "Socket creation failed!");
        }
        else
        {
            isCommunicationOpen = true;
            FD[COMMUNICATION] = cacheFD;
        }
        cacheFD = -1;
    }
}
void connection::closeConnection(connectionType choosen)
{
    switch (choosen)
    {
    case DISCOVERY:
        if(isDiscoveryOpen)
        {
            shutdown(FD[DISCOVERY], SHUT_RDWR);
            FD[DISCOVERY] = -1;
            logSys(INFO, "DISCOVERY closing");
        }
        else
            logSys(INFO, "DISCOVERY is closed");
        break;
    case COMMUNICATION:
        if(isCommunicationOpen)
        {
            shutdown(FD[COMMUNICATION], SHUT_RDWR);
            FD[COMMUNICATION] = -1;
            logSys(INFO, "COMMUNICATION closing");
        }
        else
            logSys(INFO, "COMMUNICATION is closed");
        break;
    default:
        logSys(ERROR, "Invalid argument!");
        break;
    }
}

int connection::getDiscoveryFD()
{
    return FD[0];
}

int connection::getCommunicationFD()
{
    return FD[1];
}

std::string connection::getIPv4()
{
    return ipV4;
}

std::string connection::getIPv6()
{
    return ipV6;
}

/**
 * @brief Class maestro::maestro method section
 */

maestro::maestro() : connection::connection()
{
    clusterID = 0;
    clusterName = "undefined";
}

// maestro::maestro(
//     int ID,
//     std::string name,
//     socketTyp typeToSet,
//     std::string ipToSet,
//     int portToSet
// ) : connection::connection(typeToSet, ipToSet, portToSet)
// {
//     clusterID = ID;
//     clusterName = name;
// }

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
