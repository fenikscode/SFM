#include    "connection/connection.hpp"

void simpleTEST();

int main(int argc, char *argv[]) {

    Maestro server(std::stoi(argv[1]), "Test", 20, argv[2]);

    server.createCommunication();
    server.createDiscovery();

    server.bindConnection(DISCOVERY, "::");
    server.bindConnection(COMMUNICATION, "::");

    server.startServer(DISCOVERY);
    server.startServer(COMMUNICATION);

    while (true)
    {
        unsigned int microsecond = 1000000;
        usleep(100 * microsecond);//sleeps for 3 second
        logSys(DEBUG, "Main Loop: Sleep 1s");

        // communicationWorker.join();
    }


    server.closeConnection(DISCOVERY);
    server.closeConnection(COMMUNICATION);


    return 0;
}

// void simpleTEST()
// {
//     Connection server3;
//     Connection server4("::ffff:192.168.10.2");

//     std::cout << "SERVER IP: " << server3.getIPaddress() << std::endl;

//     std::cout << "SERVER IP: " << server4.getIPaddress() << std::endl;

//     server3.createCommunication();
//     server4.createCommunication();

//     server3.createDiscovery();
//     server4.createDiscovery();

//     server4.createDiscovery();

//     std::cout << "DISCOVERY FD: " << server3.getDiscoveryFD() << std::endl;
//     std::cout << "DISCOVERY FD: " << server4.getDiscoveryFD() << std::endl;

//     std::cout << "COMMUNICATION FD: " << server3.getCommunicationFD() << std::endl;
//     std::cout << "COMMUNICATION FD: " << server4.getCommunicationFD() << std::endl;

//     server3.closeAllConnection();
//     server4.closeAllConnection();
// }