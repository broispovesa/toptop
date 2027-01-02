#include <iomanip>
#include <iostream>
#include "read/read.hpp"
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
    std::cout << "Total: " << current.total << std::endl;
    std::cout << "Idle: " << current.idle << std::endl;
    std::cout << "Usage: " << std::fixed << std::setprecision(2) << current.usage << "%" << std::endl;
    std::cout << "Temperature sensor path: " << current.path_to_cpu_temp << std::endl;
    std::cout << "Temperature: " << current.temperature << " °C (" << current.temperature_type << ")" << std::endl;
}
