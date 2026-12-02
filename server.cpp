#include    "connection.hpp"

int main(void) {
    connection server1(IPV4_COMMUNICATION, "192.168.10.1", COMMUNICATION_PORT);
    connection server2(IPV4_DISCOVERY, "192.168.20.1", DISCOVERY_PORT);

    server1.createConnection(IPV4_COMMUNICATION);
    server2.createConnection(IPV6_DISCOVERY);

    std::cout << "Server address IP: " << server1.getIPAddress() << std::endl;
    std::cout << "Server port: " << server1.getPort() << std::endl;
    std::cout << "FD: " << server1.getFD() << std::endl;

    std::cout << "Server address IP: " << server2.getIPAddress() << std::endl;
    std::cout << "Server port: " << server2.getPort() << std::endl;
    std::cout << "FD: " << server2.getFD() << std::endl;

    server1.closeConnection();
    
    return 0;
}