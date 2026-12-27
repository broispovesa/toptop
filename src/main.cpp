#include <iomanip>
#include <iostream>
#include "read/read.hpp"
#include <thread>
#include <chrono>

int main(){
    CPU previous, current;
    if (!read_cpu(previous)){
        std::cerr << "Can't read CPU status";
        return -1;
    }
    std::this_thread::sleep_for(std::chrono::milliseconds(50));
    if (!read_cpu(current)){
        std::cerr << "Can't read CPU status";
        return -1;
    }
    if(!calc_cpu_usage(previous, current)){
        std::cerr << "Can't calculate CPU usage";
        return -1;
    }
    std::cout << "Total: " << current.total << std::endl;
    std::cout << "Idle: " << current.idle << std::endl;
    std::cout << "Temp: " << current.temperature << std::endl;
    std::cout << "Usage: " << std::fixed << std::setprecision(2) << current.usage << "%" << std::endl;
}