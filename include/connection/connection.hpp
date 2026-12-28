#pragma once

#include    "common/common.hpp"    //Contain all useful libs

#include    "logSystem/logSystem.hpp"
#include    "common/tools.hpp"
#include    "common/dataset.hpp"
#include    "common/database.hpp"
#include    "message/message.hpp"

class Connection
{
    protected:

        std::vector<int>            FD = {-1, -1};  // 0 - DISCOVERY, 1 - COMMUNICATION
        uint16_t                    clientFD = 0;

        std::string                 ipAddress;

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
        void setPeerStruct(std::string ipToSet);
        void setPeerStruct(std::string ipToSet, int portToSet);
        // void setIPv6();

};

class Maestro : public Connection
{
    private:
        uint16_t                    clusterID;
        uint16_t                    clusterSize;
        std::string                 clusterName;
        std::thread                 discoveryWorker; // This variable contains discovery server Thread;
        std::thread                 communicationWorker; // This variable contains communication server Thread;

        bool                        discoveryThreadFlag = false;
        bool                        communicationThreadFlag = false;
        
        std::vector<nodeTable>      nodeDatabase;

    public:

        Maestro();
        Maestro(int ID, std::string name, u_int16_t sizeOfDatabase);
        Maestro(int ID, std::string name, u_int16_t sizeOfDatabase, std::string ipToSet);
        ~Maestro();

        void bindConnection(connectionType choosen, const std::string& ipToSet);
        void startServer(connectionType choosen);

        void createCluster();
        void modifiedCluster();
        void deleteCluster();

        void addNodeToCluster();
        void deleteNodeFromCluster();
        void checkNodeStatus();

    private:

        void startListening();
        void discoveryHandler();
        void communicationHandler(uint16_t requestFD, sockaddr_in6 peerAddr);

};

class Node : public Connection
{
    private:
        uint16_t                nodeID;
        std::string             nodeName;

        std::string             machineName;
        std::string             osName;

        status                  currentStatus;
        role                    currentRole;

        cpu                     cpuInfo;
        memory                  memoryInfo;
        std::vector<storage>    storageSet;
        std::vector<interface>  interfaceSet;

        uint16_t                    clusterID;
        std::string                 clusterName;
        std::string                 clusterIP;

    public:
        Node();
        Node(int ID, std::string name);
        Node(int ID, std::string name, std::string ipToSet);
        ~Node();

        void findMaestroServer(std::string broadcastAddress);
        void connectToMaestro(messageTypes mTyp);
        void leaveCluster();

        void querySystemInfo();
        void queryLoad();

        void executeCommand();      

};
