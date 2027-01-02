#include    "connection/connection.hpp"

int main(int argc, char *argv[]) {

    Node client1(std::stoi(argv[1]), "Genesis", argv[2]);
    client1.createDiscovery();
    client1.createCommunication();
    client1.findMaestroServer(argv[3]);
    client1.closeConnection(DISCOVERY);

    client1.querySystemInfo();

    client1.connectToMaestro();

    client1.sendUpdateToMaestro(messageTypes::COMMUNICATION_CPU_STATIC);

    while(true)
    {
        client1.queryLoad();
        client1.sendUpdateToMaestro(messageTypes::COMMUNICATION_CPU_DYNAMIC);
        sleep(2);
    }

    return 0;
}