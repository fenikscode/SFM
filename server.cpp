#include    "connection.hpp"
#include    <unistd.h>


void simpleTEST();

int main(void) {

    simpleTEST();

    // unsigned int microsecond = 1000000;

    // Maestro server(1000, "Test", "127.0.0.1");

    // server.createCommunication();
    // server.createDiscovery();

    // server.bindConnection(DISCOVERY);
    // server.bindConnection(COMMUNICATION);

    // server.startListening();

    // usleep(30 * microsecond);//sleeps for 3 second

    // server.closeConnection(DISCOVERY);
    // server.closeConnection(COMMUNICATION);

    return 0;
}

void simpleTEST()
{
    Connection server1;
    Connection server2("192.168.10.1");
    Connection server3("::ffff:192.168.10.1");
    Connection server4("200dasdasdwdasdwdd6:2b80:5e43:a107");

    std::cout << "SERVER IP: " << server1.getIPaddress() << std::endl;

    std::cout << "SERVER IP: " << server2.getIPaddress() << std::endl;

    std::cout << "SERVER IP: " << server3.getIPaddress() << std::endl;

    std::cout << "SERVER IP: " << server4.getIPaddress() << std::endl;

    server1.createCommunication();
    server2.createCommunication();
    server3.createCommunication();
    server4.createCommunication();

    server1.createDiscovery();
    server2.createDiscovery();
    server3.createDiscovery();
    server4.createDiscovery();

    server4.createDiscovery();

    std::cout << "DISCOVERY FD: " << server1.getDiscoveryFD() << std::endl;
    std::cout << "DISCOVERY FD: " << server2.getDiscoveryFD() << std::endl;
    std::cout << "DISCOVERY FD: " << server3.getDiscoveryFD() << std::endl;
    std::cout << "DISCOVERY FD: " << server4.getDiscoveryFD() << std::endl;

    std::cout << "COMMUNICATION FD: " << server1.getCommunicationFD() << std::endl;
    std::cout << "COMMUNICATION FD: " << server2.getCommunicationFD() << std::endl;
    std::cout << "COMMUNICATION FD: " << server3.getCommunicationFD() << std::endl;
    std::cout << "COMMUNICATION FD: " << server4.getCommunicationFD() << std::endl;
}