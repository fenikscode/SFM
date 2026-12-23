#include    "connection/connection.hpp"

void simpleTEST();

int main(void) {

    //simpleTEST();

    // unsigned int microsecond = 1000000;

    // Maestro server(1000, "Test", "::");

    // server.createCommunication();
    // server.createDiscovery();

    // server.bindConnection(DISCOVERY);
    // // server.bindConnection(COMMUNICATION);

    // server.startServer(DISCOVERY);

    // while (true)
    // {
    //     unsigned int microsecond = 1000000;
    //     usleep(10 * microsecond);//sleeps for 3 second
    //     logSys(DEBUG, "Main Loop: Sleep 1s");

    //     // communicationWorker.join();
    // }
    

    // server.closeConnection(DISCOVERY);
    // server.closeConnection(COMMUNICATION);

    Message test(
        messageTypes::COMMUNICATION_INFO,
        messageVersion::ALPHA,
        "Hello World from Linux"
    );

    Message test2;

    std::vector<uint8_t> msg = test.hostToNetwork();

    for (uint8_t b : msg)
    {
        std::cout << static_cast<int>(b) << ' ';
    }

    std::cout << std::endl;

    test2.networkToHost(msg);

    std::vector<uint8_t> msg2 = test2.hostToNetwork();

    for (uint8_t b : msg2)
    {
        std::cout << static_cast<int>(b) << ' ';
    }
        
    std::cout << std::endl;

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