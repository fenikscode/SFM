#include    "connection.hpp"

int main(void) {
    connection server1;
    connection server2;

    server1.createConnection(IPV4);
    server2.createConnection(IPV4);

    std::cout << "Server address IP: " << server1.getIPAddress() << std::endl;
    std::cout << "Server port: " << server1.getPort() << std::endl;
    std::cout << "FD: " << server1.getFD() << std::endl;

    std::cout << "Server address IP: " << server2.getIPAddress() << std::endl;
    std::cout << "Server port: " << server2.getPort() << std::endl;
    std::cout << "FD: " << server2.getFD() << std::endl;

    server1.closeConnection();
    
    return 0;
}