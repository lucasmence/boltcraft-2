#include "log.hpp"
#include "textLib.hpp"
#include <iostream>
#include <fstream>
#include <sstream>

Log::Log(bool const saveToFile)
{
    this->saveToFile = saveToFile;
    if (this->saveToFile)
        this->filename = this->getFileName();
    this->printConsole = false;
    this->initialization();
}

Log::~Log()
{

}

bool Log::initialization()
{
    if (this->saveToFile)
    {
        std::ofstream fileLog;
        fileLog.open (this->filename);
        fileLog.close();
    }

    return true;
}

bool Log::appendCritical(const std::string text)
{
    if (this->saveToFile)
    {
        std::ofstream fileLog;
        fileLog.open (this->filename, std::ios::app);
        fileLog << "[" << TextLib::getCurrentTime() << "]: " << text << "\n";
        fileLog.close();
    }

    std::cout << "[" << TextLib::getCurrentTime() << "]: " << text << "\n";

    return true;
}

bool Log::append(const std::string text)
{
    if (this->saveToFile)
    {
        std::ofstream fileLog;
        fileLog.open (this->filename, std::ios::app);
        fileLog << "[" << TextLib::getCurrentTime() << "]: " << text << "\n";
        fileLog.close();
    }

    if (this->printConsole)
        std::cout << "[" << TextLib::getCurrentTime() << "]: " << text << "\n";

    return true;
}

bool Log::append(const std::string text, const long int id)
{
    std::stringstream textStream;
    textStream << "ID: " << id << " - " << text;

    return this->append(textStream.str());
}

std::string Log::getFileName()
{
    std::stringstream pathStream;
    pathStream << "log/" << TextLib::getCurrentDateTime() << ".log";

    return pathStream.str();
}
