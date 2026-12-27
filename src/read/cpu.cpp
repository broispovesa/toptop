#include "read.hpp"
#include <fstream>
#include <sstream>
#include <cstdint>
#include <array>
#include <filesystem>
#include <string>

bool read_cpu(CPU& cpu)
{
    std::string cpu_line;
    std::ifstream file("/proc/stat");
    if (file.is_open() == false){
        return false;
    }
    std::getline(file, cpu_line);
    if (cpu_line.empty()){
        return false;
    }
    std::istringstream ss(cpu_line);
    std::array<uint64_t, 8> nums{};
    std::string label;
    ss >> label;
    if (label != "cpu"){
        return false;
    }
    for (auto& x : nums){
        if(!(ss >> x)){
            return false;
        }
    }
    cpu.total = nums[0] + nums[1] + nums[2] + nums[3] + nums[4] + nums[5] + nums[6] + nums[7];
    cpu.idle = nums[3] + nums[4];
    cpu.temperature = 1;
    return true;
}

bool calc_cpu_usage(const CPU& previous, CPU& current){
    uint64_t delta_total, delta_idle;
    if (current.total > previous.total && current.idle >= previous.idle && (current.total - previous.total) >= (current.idle - previous.idle)){
        delta_total = current.total - previous.total;
        delta_idle = current.idle - previous.idle;
        current.usage = (delta_total - delta_idle) / static_cast<double>(delta_total) * 100;
        return true;
    }
    return false;
}
/*
bool find_cpu_temp_sensor(CPU& cpu){
    std::filesystem::path hwmon = "/sys/class/hwmon";
    if(!std::filesystem::exists(hwmon)){
        return false;
    }
    std::filesystem::path path = "";
    for (const auto& dir : std::filesystem::directory_iterator(hwmon)){
        std::string name;
        std::ifstream namefile(dir.path() / "name");
        if (namefile.is_open() == false){
            return false;}
        std::getline(namefile, name);
        if (name.empty()){
            return false;
        }
        if (name == "coretemp" || name == "k10temp" || name == "zenpower"){
            for (const auto& tempxfile : std::filesystem::directory_iterator(dir.path())){
                if(tempxfile.is_regular_file()){
                }
            }
        }
        else{
            continue;
        }
    }

}
*/