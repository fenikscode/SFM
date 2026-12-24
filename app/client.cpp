#include    "connection/connection.hpp"

int main(void) {

    Node client1(1000, "AAA", "192.168.10.203");
    client1.createDiscovery();
    client1.findMaestroServer("192.168.10.255");
    client1.closeConnection(DISCOVERY);

    // logSys(DEBUG, runCommand(
    //     R"(
    //     grep -m 1 'model name' /proc/cpuinfo | tr -d "\t"| cut -d " " -f3-
    //     )"));

    return 0;
}