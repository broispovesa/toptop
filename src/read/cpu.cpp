#include "read.hpp"
#include <fstream>
#include <sstream>
#include <cstdint>
#include <array>
#include <filesystem>
#include <string>

bool read_cpu(CPU& cpu){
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
        if (!(ss >> x)){
            return false;
        }
    }
    cpu.total = nums[0] + nums[1] + nums[2] + nums[3] + nums[4] + nums[5] + nums[6] + nums[7];
    cpu.idle = nums[3] + nums[4];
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

bool find_cpu_temp_sensor(CPU& cpu){
    std::filesystem::path hwmon = "/sys/class/hwmon";
    if (!std::filesystem::exists(hwmon)){
        return false;
    }
    std::filesystem::path temp_amd_path = "";
    for (const auto& dir : std::filesystem::directory_iterator(hwmon)){
        std::string name;
        std::ifstream namefile(dir.path() / "name");
        if (namefile.is_open() == false){
            continue;
        }
        std::getline(namefile, name);
        if (name.empty()){
            continue;
        }
        if (name == "coretemp" || name == "k10temp" || name == "zenpower"){
            for (const auto& tempxfile : std::filesystem::directory_iterator(dir.path())){
                if (tempxfile.is_regular_file()){
                    std::string candidate = tempxfile.path().filename().string();
                    if (candidate.size() >= 6){
                        if (candidate.substr(candidate.size() - 5) == "label"){
                            std::string sensor_name;
                            std::ifstream sensorfile(tempxfile.path());
                            if (sensorfile.is_open() == false){
                                return false;
                            }
                            std::getline(sensorfile, sensor_name);
                            if (sensor_name.empty()){
                                return false;
                            }
                            std::filesystem::path temperature_path = dir.path() / (candidate.substr(0, candidate.size() - 5) + "input");
                            if (sensor_name == "Package id 0" || sensor_name == "Tdie"){
                                cpu.path_to_cpu_temp = temperature_path;
                                cpu.temperature_type = sensor_name;
                                return true;
                            }
                            else if (sensor_name == "Tctl"){
                                temp_amd_path = temperature_path;
                            }
                        }
                        else{
                            continue;
                        }
                    }
                    else{
                        continue;
                    }
                }
            }
        }
        else{
            continue;
        }
    }
    if (temp_amd_path != ""){
        cpu.path_to_cpu_temp = temp_amd_path;
        cpu.temperature_type = "Tctl";
        return true;
    }
    return false;
}

bool cpu_temperature(CPU& cpu){
    std::ifstream temperature_file(cpu.path_to_cpu_temp);
    if (!temperature_file.is_open()){
        return false;
    }
    double temp;
    if (temperature_file >> temp){
        cpu.temperature = temp / 1000.0;
        return true;
    }
    return false;
}
