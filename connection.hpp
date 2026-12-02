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

        std::vector<int>            FD;

        std::string                 ipAddress;
        int                         port;
        size_t                      counterFD;
        bool                        isConnectionOpen;

        struct sockaddr_in          socketAddr, peerAddr;
        struct sockaddr_in6         socketAddr6, peerAddr6;
        socketTyp                   sockType;

    public:

        connection();
        connection(socketTyp typeToSet, std::string ipToSet, int portToSet);
        virtual ~connection();

        void createConnection(socketTyp choosen);
        void sendMessage();
        void recvMessage();
        void closeConnection();
        
        int getFD(int index);
        int getPort();
        std::string getIPAddress();

        void setIPAddress();
        void setPort(int portToSet);

};

class maestro : public connection
{
    private:
        int             clusterID;
        std::string     clusterName;

    public:

        maestro();
        maestro(int ID, std::string name, socketTyp typeToSet, std::string ipToSet, int portToSet);
        ~maestro();

        void bindConnection();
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
