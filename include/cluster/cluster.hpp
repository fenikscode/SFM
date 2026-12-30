#pragma once

#include    "common/common.hpp"
#include    "common/database.hpp"

class Cluster
{
    private:
        uint16_t                            id;
        uint16_t                            capacity;
        std::string                         name;
        std::map<uint16_t, nodeTable>       nodes;      // key = nodeID, entry = nodeTable
        mutable std::mutex                  mutex;      // mutex is needed for sharing in threads

        // This section is foundation of way to influence dataset
        template<typename Dataset>
        
        bool update(uint16_t nodeID, Dataset change);

    public:

        Cluster(uint16_t id, std::string name, uint16_t capacity);
        ~Cluster();

        bool addNode(const nodeTable& node);     // false if full or already there
        bool removeNode(uint16_t nodeID);
        bool updateCPU(uint16_t nodeID, const cpu& info);
        bool updateMemory(uint16_t nodeID, const memory& info);
        bool updateStorage(uint16_t nodeID, const std::vector<storage>& disks);
        bool updateInterfaces(uint16_t nodeID, const std::vector<interface>& list);

        uint16_t getID();
        std::string getName();

        std::vector<nodeTable> getNodes();
};