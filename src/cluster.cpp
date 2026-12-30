#include "cluster/cluster.hpp"

Cluster::Cluster(uint16_t id, std::string name, uint16_t capacity)
{
    this->id = id;
    this->name = name;
    this->capacity = capacity;
}

Cluster::~Cluster()
{
    
}

template<typename Dataset>

bool Cluster::update(uint16_t nodeID, Dataset change)
{
    std::lock_guard<std::mutex> lock(mutex);
    auto foundNode = nodes.find(nodeID);

    if(foundNode == nodes.end())
    {
        return false;
    }
    
    change(foundNode->second);
    foundNode->second.currentStatus = HEALTHY;
    return true;
}

bool Cluster::addNode(const nodeTable& node)
{
    std::lock_guard<std::mutex> lock(mutex);

    if(nodes.size() >= capacity)
    {
        return false;
    }
    return nodes.emplace(node.nodeID, node).second;
}

bool Cluster::removeNode(uint16_t nodeID)
{
    std::lock_guard<std::mutex> lock(mutex);

    return nodes.erase(nodeID) > 0;
}

bool Cluster::updateCPU(uint16_t nodeID, const cpu& info)
{
    return update(nodeID, [&](nodeTable& n)
    {
        n.cpuInfo = info;
    }
);
}

bool Cluster::updateMemory(uint16_t nodeID, const memory& info)
{
    return update(nodeID, [&](nodeTable& n)
    {
        n.memoryInfo = info;
    }
);
}

bool Cluster::updateStorage(uint16_t nodeID, const std::vector<storage>& disks)
{
    return update(nodeID, [&](nodeTable& n)
    {
        n.storageSet = disks;
    }
);
}

bool Cluster::updateInterfaces(uint16_t nodeID, const std::vector<interface>& list)
{
    return update(nodeID, [&](nodeTable& n)
    {
        n.interfaceSet = list;
    }
);
}

uint16_t Cluster::getID()
{ 
    return id;
}
std::string Cluster::getName()
{
    return name;
}

std::vector<nodeTable> Cluster::getNodes()
{
    std::lock_guard<std::mutex> lock(mutex);
    std::vector<nodeTable> result;

    for(const auto& entry : nodes)
    {
        result.push_back(entry.second);
    }
    return result;
}