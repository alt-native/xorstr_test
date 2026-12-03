
#pragma once
#include <string>
#include <iostream>
#include <fstream>
#include <ctime>

class logger
{
public:
    logger(const std::string& file_path) : log_file_path(file_path) {}
    void log(const std::string& message){
        write_line_to_file(message);
    }
private:
    std::string log_file_path;
    void write_line_to_file(const std::string& line){
        std::ofstream log_file(log_file_path, std::ios_base::app);
        if (log_file.is_open()) {
            log_file << get_current_time() << " " << line << std::endl;
        } else {
            std::cerr << "Failed to open log file: " << log_file_path << std::endl;
        }
    }
    std::string get_current_time() {
        std::time_t now = std::time(nullptr);
        char buf[20];
        std::strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", std::localtime(&now));
        return std::string(buf);
    }
};
