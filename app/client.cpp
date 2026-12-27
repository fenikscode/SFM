#include    "connection/connection.hpp"

int main(void) {

    Node client1(1000, "Genesis", "127.0.0.1");
    client1.createDiscovery();
    client1.findMaestroServer("127.255.255.255");



    client1.closeConnection(DISCOVERY);

    cpu Test;

    Test.queryHardware();

    logSys(INFO, Test.architecture);

    cpu Test2;

    Test2.fillTheStruct(Test.compressToString());

    logSys(INFO, Test2.architecture);

    // logSys(DEBUG, runCommand(
    //     R"(
    //     grep -m 1 'model name' /proc/cpuinfo | tr -d "\t"| cut -d " " -f3-
    //     )"));

    return 0;
}