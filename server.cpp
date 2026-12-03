#include    "connection.hpp"
#include    <unistd.h>


void simpleTEST();

int main(void) {

    //simpleTEST();

    unsigned int microsecond = 1000000;

    maestro server(1000, "Test", "127.0.0.1");

    server.createCommunication();
    server.createDiscovery();

    server.bindConnection(DISCOVERY);
    server.bindConnection(COMMUNICATION);

    server.startListening();

    usleep(30 * microsecond);//sleeps for 3 second

    server.closeConnection(DISCOVERY);
    server.closeConnection(COMMUNICATION);

    return 0;
}

void simpleTEST()
{
    connection server1;
    connection server2("192.168.10.1");
    connection server3("::ffff:192.168.10.1");
    connection server4("2001:db8:7a31:4c2f:91d6:2b80:5e43:a107");

    std::cout << "SERVER IPv4: " << server1.getIPv4() << std::endl;
    std::cout << "SERVER IPv6: " << server1.getIPv6() << std::endl;

    std::cout << "SERVER IPv4: " << server2.getIPv4() << std::endl;
    std::cout << "SERVER IPv6: " << server2.getIPv6() << std::endl;

    std::cout << "SERVER IPv4: " << server3.getIPv4() << std::endl;
    std::cout << "SERVER IPv6: " << server3.getIPv6() << std::endl;

    std::cout << "SERVER IPv4: " << server4.getIPv4() << std::endl;
    std::cout << "SERVER IPv6: " << server4.getIPv6() << std::endl;

    server1.createCommunication();
    server2.createCommunication();
    server3.createCommunication();
    server4.createCommunication();

    server1.createDiscovery6();
    server2.createDiscovery6();
    server3.createDiscovery6();
    server4.createDiscovery6();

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