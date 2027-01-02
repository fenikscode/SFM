#include    "connection/connection.hpp"

int main(int argc, char *argv[]) {

    openlog("SFM", LOG_PID, LOG_USER);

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
        client1.sendUpdateToMaestro(messageTypes::COMMUNICATION_MEMORY);
        sleep(2);
    }

    closelog();

    return 0;
}