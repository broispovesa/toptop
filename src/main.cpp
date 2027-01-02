// this file is a testing file while developing

#include <iomanip>
#include <iostream>
#include "read/read.hpp"
#include <ostream>
#include <thread>
#include <chrono>

int main(){
    CPU previous, current;
    if (!read_cpu(previous)){
        std::cerr << "Can't read CPU status\n";
        return -1;
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    if (!read_cpu(current)){
        std::cerr << "Can't read CPU status\n";
        return -1;
    }
    if (!calc_cpu_usage(previous, current)){
        std::cerr << "Can't calculate CPU usage\n";
        return -1;
    }
    if (!find_cpu_temp_sensor(current)){
        std::cerr << "Can't find the CPU temperature sensor\n";
        return -1;
    }
    if (!cpu_temperature(current)){
        std::cerr << "Can't read the CPU temperature\n";
        return -1;
    }
    std::cout << "CPU:------------------------------------------------------------" << std::endl;
    std::cout << "Total: " << current.total << std::endl;
    std::cout << "Idle: " << current.idle << std::endl;
    std::cout << "Usage: " << std::fixed << std::setprecision(2) << current.usage << "%" << std::endl;
    std::cout << "Temperature sensor path: " << current.path_to_cpu_temp << std::endl;
    std::cout << "Temperature: " << current.temperature << " °C (" << current.temperature_type << ")" << std::endl;
    Memory memory;
    if (!read_memory(memory)){
        std::cerr << "Can't read memory status\n";
        return -1;
    }
    std::cout << "Memory:---------------------------------------------------------" << std::endl;
    std::cout << "RAM Total: " << memory.ram.total / 1048576.0 << " GiB" << std::endl;
    std::cout << "RAM Used: " << (memory.ram.total - memory.ram.available) / 1048576.0 << " GiB" << std::endl;
    std::cout << "RAM Available: " << memory.ram.available / 1048576.0 << " GiB" << std::endl;
    std::cout << "RAM Free: " << memory.ram.free / 1048576.0 << " GiB" << std::endl;
    std::cout << "RAM Usage: " << (memory.ram.total - memory.ram.available) * 100.0 / memory.ram.total << " %" << std::endl;
    std::cout << "Buffers: " << memory.ram.buffers << " KiB" << std::endl;
    std::cout << "Cache: " << (memory.ram.cached + memory.ram.s_reclaimable) / 1048576.0 << " GiB" << std::endl;
    if (memory.swap.total == 0){
        std::cout << "Swap turned off\n";
    }
    else {
        std::cout << "Swap Total: " << memory.swap.total / 1048576.0 << " GiB" << std::endl;
        std::cout << "Swap Used: " << (memory.swap.total - memory.swap.free) / 1048576.0 << " GiB" << std::endl;
        std::cout << "Swap Usage: " << (memory.swap.total - memory.swap.free) * 100.0 / memory.swap.total << " %" << std::endl;
    }
}
