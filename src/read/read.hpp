#pragma once
#include <cstdint> // uint64_t
#include <filesystem>
#include <string>

struct CPU {
    double usage = 0;
    double temperature = 0;
    uint64_t total = 0;
    uint64_t idle = 0;
    std::filesystem::path path_to_cpu_temp = "";
    std::string temperature_type = "";
};
struct Swap{
    uint64_t total = 0; // kB
    uint64_t free = 0; // kB
};

struct RAM {
    uint64_t total = 0; // kB
    uint64_t free = 0; // kB
    uint64_t available = 0; // kB
    uint64_t buffers = 0; // kB
    uint64_t cached = 0; // kB
    uint64_t s_reclaimable = 0; // kB
};

struct Memory {
    RAM ram;
    Swap swap;
};

bool read_cpu(CPU& cpu);
bool calc_cpu_usage(const CPU& previous, CPU& current);
bool find_cpu_temp_sensor(CPU& cpu);
bool cpu_temperature(CPU& cpu);
bool read_memory(Memory& memory);