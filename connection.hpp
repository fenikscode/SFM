#pragma once

#include    <iostream>
#include    <vector>
#include    <sys/socket.h>
#include    <netinet/in.h>
#include    <arpa/inet.h>
#include    <bits/stdc++.h>
#include    <thread>
#include    <unistd.h>

#include    "dataset.hpp"
#include    "logSystem.hpp"

class Connection
{
    protected:

        std::vector<int>            FD = {-1, -1};  // 0 - DISCOVERY, 1 - COMMUNICATION

        std::string                 ipAddress;
        std::string                 mainBuffer;

        sockaddr_in6                socketAddr, peerAddr;

        bool                        version6Only = 0;   // If true only IPv6 will be used

    public:

        Connection();   //Default constractor will bound ip address to ::
        Connection(std::string ipToSet);
        virtual ~Connection();

        void createDiscovery();
        void createCommunication();
        void closeConnection(connectionType choosen);
        void closeAllConnection();
        
        int getDiscoveryFD();
        int getCommunicationFD();
        std::string getIPaddress();

        void setSocketStruct(std::string ipToSet);
        void setSocketStruct(std::string ipToSet, int portToSet);
        // void setIPv6();

};

class Maestro : public Connection
{
    private:
        int                         clusterID;
        std::string                 clusterName;
        std::thread                 discoveryWorker; // This variable contains discovery server Thread;
        std::thread                 communicationWorker; // This variable contains communication server Thread;

        bool                        discoveryThreadFlag = false;
        bool                        communicationThreadFlag = false;

    public:

        Maestro();
        Maestro(int ID, std::string name);
        Maestro(int ID, std::string name, std::string ipToSet);
        ~Maestro();

        void bindConnection(connectionType choosen);
        void startServer(connectionType choosen);

        void createCluster();
        void modifiedCluster();
        void deleteCluster();

        void addNodeToCluster();
        void deleteNodeFromCluster();
        void checkNodeStatus();

    private:

        void startListening();
        void acceptRequest();
        void discoveryHandler();

};

class Node : public Connection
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
        Node();
        Node(int ID, std::string name);
        Node(int ID, std::string name, std::string ipToSet);
        ~Node();

        void findMaestroServer(std::string broadcastAddress);
        void joinCluster();
        void leaveCluster();

        void querySystemInfo();
        void queryHardware();
        void queryLoad();

        void executeCommand();      

};
