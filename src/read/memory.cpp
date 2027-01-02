#include <fstream>
#include <map>
#include <cstdint>
#include <string>
#include "read.hpp"
#include <sstream>

bool read_memory(Memory& memory){
    std::map<std::string, uint64_t*> trackers
    {
        {"MemTotal:", &memory.ram.total}, {"MemFree:", &memory.ram.free}, {"MemAvailable:", &memory.ram.available},
        {"Buffers:", &memory.ram.buffers}, {"Cached:", &memory.ram.cached}, {"SReclaimable:", &memory.ram.s_reclaimable}, {"SwapTotal:", &memory.swap.total}, {"SwapFree:", &memory.swap.free}
    };
    std::ifstream mem_file("/proc/meminfo");
    if (!mem_file.is_open()){
        return false;
    }
    std::string line;
    while (std::getline(mem_file, line)){
        std::istringstream iss(line);
        std::string statname;
        uint64_t statnum;
        if (iss >> statname >> statnum){
            auto it = trackers.find(statname);
            if (it != trackers.end())
            {
                *it->second = statnum;
                trackers.erase(it);
                if (trackers.empty()){
                    break;
                }
            }
        }
        else {
            return false;
        }
    }
    return trackers.empty();
}