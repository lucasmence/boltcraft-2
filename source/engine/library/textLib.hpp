#include <string>
#include "../external/RichText/RichText.hpp"

#pragma once

class Language;

class Manager;

#ifndef TEXTLIB_HPP
#define TEXTLIB_HPP

namespace TextLib
{
    tm* getCurrentTimeData();
    std::string wordWrap(std::string value, int sizeBreak);
    std::wstring wordWrapW(std::string value, int sizeBreak);
    std::string splitText (const std::string& description, int splitSize, int limit);
    std::string removeAllKeywords(const std::string text);
    std::string getDamageType (const int value, Language *language);
    std::string floatToString(float value, int decimal, bool truncate = true);
    std::string floatToStringDamage(float value, int decimal, bool truncate = true, Manager* manager = nullptr);
    std::string getCurrentDateTime();
    std::string getCurrentTime();
    std::string getString(std::string value);
    std::string splitDateTime(std::string value);
    std::string updateTextPrefix(std::string value, std::string group, Language* language);
    std::string getHeroName(std::string value, Language* language);
    std::string getStageName(std::string value, Language* language);
    std::string fixedSize(std::string value, int size, std::string emptyValue = " ");
    std::wstring fixedSizeW(std::string value, int size, std::string emptyValue = " ");
    std::wstring fixedSizeW(std::wstring value, int size, std::wstring emptyValue = L" ");
    std::string getLastSlashItem(std::string value);
    sf::Color stringToColor(std::string value, Manager* manager);
    sf::Color stringToColor(std::wstring value, Manager* manager);
    int updateLabelColor(sfe::RichText* label, std::string description, Manager* manager, sf::Color defaultColor = sf::Color::White, int textSize = 80, bool sequencial = false);
    int updateLabelColor(sfe::RichText* label, std::wstring description, Manager* manager, sf::Color defaultColor = sf::Color::White, int textSize = 80, bool sequencial = false);
    std::vector<std::string> getSplit(std::string value, std::string key);
    std::string checkCharStandard(std::string value);
    int onlyNumbers(std::string value);
    std::wstring stringToWideString(std::string value);
    std::string wideStringToString(std::wstring value);
    std::string removeFileExtension(std::string value);
    bool numbersOnly(std::string value);
    bool openUrl(std::string url);
    std::string uppercase(std::string value);
    
}

#endif
