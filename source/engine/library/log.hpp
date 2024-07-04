#include <string>
#include <ctime>

#pragma once

#ifndef LOG_HPP
#define LOG_HPP

class Log
{
    private:
        bool saveToFile = false;
    public:
        std::string filename;
        bool printConsole = false;

        Log(bool const saveToFile = false);
        ~Log();

        bool initialization();
        bool append(const std::string text);
        bool append(const std::string text, const long int id);
        bool appendCritical(const std::string text);
        std::string getFileName();
};

#endif

