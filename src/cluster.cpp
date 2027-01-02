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

bool Cluster::updateCPUStatic(uint16_t nodeID, const cpu& info)
{
    std::lock_guard<std::mutex> lock(mutex);

    auto currentNode = nodes.find(nodeID);

    if(currentNode == nodes.end())
    {
        return false;
    }

    currentNode->second.cpuInfo.model = info.model;
    currentNode->second.cpuInfo.architecture = info.architecture;
    currentNode->second.cpuInfo.coreCount = info.coreCount;
    currentNode->second.cpuInfo.threadCount = info.threadCount;
    currentNode->second.cpuInfo.activeUsage = info.activeUsage;

    currentNode->second.currentStatus = HEALTHY;

    return true;
}

bool Cluster::updateCPUDynamic(uint16_t nodeID, const float usage)
{
    std::lock_guard<std::mutex> lock(mutex);

    auto currentNode = nodes.find(nodeID);

    if(currentNode == nodes.end())
    {
        return false;
    }

    currentNode->second.cpuInfo.activeUsage = usage;

    currentNode->second.currentStatus = HEALTHY;

    return true;
}

bool Cluster::updateMemory(uint16_t nodeID, const memory& info)
{
    std::lock_guard<std::mutex> lock(mutex);

    auto currentNode = nodes.find(nodeID);

    if(currentNode == nodes.end())
    {
        return false;
    }

    currentNode->second.memoryInfo.memTotal = info.memTotal;
    currentNode->second.memoryInfo.memAvailable = info.memAvailable;

    currentNode->second.memoryInfo.swapTotal = info.swapTotal;
    currentNode->second.memoryInfo.swapFree = info.swapFree;

    currentNode->second.currentStatus = HEALTHY;

    return true;
}

bool Cluster::updateStorage(uint16_t nodeID, const std::vector<storage>& disks)
{
}

bool Cluster::updateInterfaces(uint16_t nodeID, const std::vector<interface>& list)
{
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