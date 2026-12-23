#include    "connection/connection.hpp"

int main(void) {

    Node client1(1000, "AAA", "192.168.10.203");
    client1.createDiscovery();
    client1.findMaestroServer("192.168.10.255");
    client1.closeConnection(DISCOVERY);

    return 0;
}