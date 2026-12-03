#pragma once

#include    <iostream>
#include    <vector>
#include    <sys/socket.h>
#include    <netinet/in.h>
#include    <arpa/inet.h>

#include    "dataset.hpp"
#include    "logSystem.hpp"

class connection
{
    protected:

        std::vector<int>            FD = {-1, -1};  //0 - DISCOVERY, 1 - COMMUNICATION
        int                         cacheFD = -1;   //For creating sockets

        std::string                 ipV4;
        std::string                 ipV6;

        int                         port;
        bool                        isDiscoveryOpen = false;
        bool                        isCommunicationOpen = false;

        struct sockaddr_in          socketAddr, peerAddr;
        struct sockaddr_in6         socketAddr6, peerAddr6;

    public:

        connection();
        connection(std::string ipToSet);
        virtual ~connection();

        void createDiscovery();
        void createCommunication();
        void createDiscovery6();
        void createCommunication6();
        void closeConnection(connectionType choosen);
        
        int getDiscoveryFD();
        int getCommunicationFD();
        std::string getIPv4();
        std::string getIPv6();

        // void setIPv4();
        // void setIPv6();

};

class maestro : public connection
{
    private:
        int             clusterID;
        std::string     clusterName;

    public:

        maestro();
        maestro(int ID, std::string name, std::string ipToSet);
        ~maestro();

        void bindConnection(connectionType choosen);
        void bindConnection6(connectionType choosen);
        void startListening();
        void acceptRequest();

        void createCluster();
        void modifiedCluster();
        void deleteCluster();

        void addNodeToCluster();
        void deleteNodeFromCluster();
        void checkNodeStatus();

};

class node : public connection
{
    private:
        int                     nodeID;
        std::string             nodeName;

        std::string             machineName;
        std::string             osName;
        std::string             addressIP;

        status                  currentStatus;
        role                    currentRole;

        cpu                     cpuInfo;
        memory                  memoryInfo;
        std::vector<storage>    storageSet;
        std::vector<interface>  interfaceSet;

    public:
        node();
        ~node();

        void findMaestroServer();
        void joinCluster();
        void leaveCluster();

        void querySystemInfo();
        void queryHardware();
        void queryLoad();

        void executeCommand();      

};
