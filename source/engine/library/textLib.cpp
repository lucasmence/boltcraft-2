#include <cstring>
#include <iostream>
#include <iomanip>
#include <sstream>
#include <type_traits>
#include <codecvt>
#include <locale>
#include <boost/algorithm/string.hpp>
#include <SFML/Graphics.hpp>
#include "textLib.hpp"
#include "../text/language.hpp"
#include "../manager.hpp"

namespace TextLib
{
    tm* getCurrentTimeData()
    {
        time_t now = time(0);
        return localtime(&now);
    }

    std::wstring wordWrapW(std::string value, int sizeBreak)
    {
        if (sizeBreak <= 0)
            return stringToWideString(value);

        std::wstring formatedText = stringToWideString(removeAllKeywords(value));
        std::wstring originalText = stringToWideString(value);

        wchar_t separator = ' ';
        int index = 0;
        int lineCount = 0;

        for (wchar_t& charIndex : formatedText)
        {
            index++;

            if (charIndex == separator && lineCount >= sizeBreak)
            {
                originalText.insert(index, L"\n");

                lineCount = 1;
            }
            else if (charIndex == '\n')
                lineCount = 1;
            else
                lineCount++;
        }

        boost::replace_all(originalText, "\n ", "\n");

        return originalText;
    }

    std::string wordWrap(std::string value, int sizeBreak)
    {
        if (sizeBreak <= 0)
            return value;

        std::string formatedText = removeAllKeywords(value);
        std::string originalText = value;

        char separator = ' ';
        int index = 0;
        int lineCount = 0;
        
        for (char &charIndex : formatedText)
        {
            index++;
            
            if (charIndex == separator && lineCount >= sizeBreak)
            {
                originalText.insert(index, "\n");

                lineCount = 1;
            }
            else if (charIndex == '\n')
                lineCount = 1;
            else
                lineCount++;
        }

        boost::replace_all(originalText, "\n ", "\n");

        return originalText;
    }

    std::string splitText (const std::string& description, int splitSize, int limit)
    {
        std::string text = removeAllKeywords(description);
        std::string originalText = description;

        bool useLimit = (limit > 0);

        for (int index = 0; index < text.length(); index++)
        {
            if (index % splitSize == 0)
            {
                if (useLimit && index > limit)
                {
                    bool splited = false;
                    for (int subIndex = 0; subIndex < limit; subIndex++)
                        if (text[index-subIndex-1] == ' ' && !splited)
                        {
                            splited = true;
                            text.insert(index-subIndex, "\n");
                            originalText.insert(index-subIndex, "\n");
                        }
                }
                else
                {
                    text.insert(index, "\n");
                    originalText.insert(index, "\n");
                }
            }
        }

        return originalText;
    }

    std::string removeAllKeywords(const std::string text)
    {
        std::string fullText = text;
        std::string finalText = "";
        char keywordPrefix = '[';
        char keywordSuffix = ']';
        char keywordPrefixAbility = '<';
        char keywordSuffixAbility = '>';
        char colorPrefix = '{';
        char colorSuffix = '}';
        char colorEndingSuffix = '@';
        bool keywordFound = false;

        for (char& charIndex : fullText)
        {
            if (!keywordFound)
            {
                keywordFound = (charIndex == keywordPrefix ||
                                charIndex == keywordPrefixAbility ||
                                charIndex == colorPrefix);

                if (!keywordFound && charIndex != colorEndingSuffix)
                    finalText += charIndex;
            }
            else
                keywordFound = (charIndex != keywordSuffix &&
                                charIndex != keywordSuffixAbility &&
                                charIndex != colorSuffix);
        }

        return finalText;
    }

    std::string getDamageType (const int value, Language *language)
    {
        switch (value)
        {
            case 0:
                {
                    return "{damage-type}" + language->getField("HUD", "DAMAGE-TYPE-PHYSICAL") + "@";
                    break;
                }
            case 1:
                {
                    return "{damage-type}" + language->getField("HUD", "DAMAGE-TYPE-MAGICAL") + "@";
                    break;
                }
            case 2:
                {
                    return "{damage-type}" + language->getField("HUD", "DAMAGE-TYPE-PURE") + "@";
                    break;
                }
            default: return "{damage-type}" + language->getField("HUD", "DAMAGE-TYPE-UNKNOWN") + "@";
        }
    }

    std::string floatToString(float value, int decimal, bool truncate)
    {
        if (truncate && decimal == 0) value = std::trunc(value);
        std::stringstream streamText;
        streamText << std::fixed << std::setprecision(decimal) << value;
        return streamText.str();
    }

    std::string floatToStringDamage(float value, int decimal, bool truncate, Manager *manager)
    {
        value = (truncate && decimal == 0) ? std::trunc(value) : value;
        
        if (value > 5.f || !manager)
        {
            std::stringstream streamText;
            streamText << std::fixed << std::setprecision(decimal) << value;
            return streamText.str();
        }
        
        return constant::getField(manager->constantList, "YES", "HUD");
    }

    std::string getCurrentDateTime()
    {
        tm *localTimeData = getCurrentTimeData();

        std::string month = "";
        std::string day = "";
        std::string hour = "";
        std::string minute = "";
        std::string second = "";

        if (localTimeData->tm_mon + 1 < 10)
            month = "0";
        if (localTimeData->tm_mday < 10)
            day = "0";
        if (localTimeData->tm_hour < 10)
            hour = "0";
        if (localTimeData->tm_min < 10)
            minute = "0";
        if (localTimeData->tm_sec + 1 < 10)
            second = "0";

        std::stringstream dateStream;
        dateStream << 1900 + localTimeData->tm_year << "-" << month << localTimeData->tm_mon + 1 << "-"
                   << day << localTimeData->tm_mday << "-"
                   << hour << localTimeData->tm_hour << "-"
                   << minute << localTimeData->tm_min << "-"
                   << second << localTimeData->tm_sec + 1;

        return dateStream.str();
    }

    std::string getCurrentTime()
    {
        tm *localTimeData = getCurrentTimeData();

        std::string hour = "";
        std::string minute = "";
        std::string second = "";

        if (localTimeData->tm_hour < 10)
            hour = "0";
        if (localTimeData->tm_min < 10)
            minute = "0";
        if (localTimeData->tm_sec + 1 < 10)
            second = "0";

        std::stringstream dateStream;
        dateStream << hour << localTimeData->tm_hour << "-" <<
                      minute << localTimeData->tm_min << "-" <<
                      second << localTimeData->tm_sec + 1;

        return dateStream.str();
    }

    std::string getString(std::string value)
    {
        boost::erase_all(value, "\"");
        return value;
    }

    std::string splitDateTime(std::string value)
    {
        std::string result = "";

        int symbolCount = 0;

        for (char& charIndex : value)
        {
            if (charIndex == '-')
            {
                symbolCount++;
                if (symbolCount > 3)
                    result += ":";
                else if (symbolCount < 3)
                    result += "/";
                if (symbolCount == 3)
                    result += " ";
            }
            else if (charIndex != '-')
                result += charIndex;
        }

        return result;
    }

    std::string updateTextPrefix(std::string value, std::string group, Language* language)
    {
        std::string result = value;

        bool keywordFound = false;
        std::string keywordValue = "";
        char keywordPrefix = '[';
        char keywordSuffix = ']';

        for (char& charIndex : value)
        {
            if (!keywordFound)
                keywordFound = (charIndex == keywordPrefix);
            else
            {
                keywordFound = (charIndex != keywordSuffix);

                if (keywordFound)
                    keywordValue += charIndex;
                else
                {
                    result = boost::algorithm::replace_first_copy(result, keywordPrefix + keywordValue + keywordSuffix, language->getField(group, keywordValue));
                    keywordValue = "";
                }
            }
        }

        return result;
    }

    std::string getHeroName(std::string value, Language* language)
    {
        std::string result = boost::algorithm::to_upper_copy(getLastSlashItem(value));
        boost::algorithm::replace_all(result, "HERO-", "");
        return language->getField("MAIN-MENU", result);
    }

    std::string getStageName(std::string value, Language* language)
    {
        if (language)
            return language->getField("MAP", boost::algorithm::to_upper_copy(getLastSlashItem(value)));
        else
            return boost::algorithm::to_upper_copy(getLastSlashItem(value));
    }

    std::string fixedSize(std::string value, int size, std::string emptyValue)
    {
        if (size == 0)
            return value;

        std::string result = value;
        
        if (value.length() > size)
        {
            result = "";
            int index = 0;
            for (char& charIndex : value)
            {
                index++;
                if (index <= size)
                    result += charIndex;
                else
                    break;
            }
        } 
        else if (value.length() < size)
            for (int index = 0; index < size - value.length(); index++)
                result += emptyValue;
        else if (value.length() == size)
            result = value;            
            
        return result;
    }

    std::wstring fixedSizeW(std::string value, int size, std::string emptyValue)
    {
        if (size == 0)
            return stringToWideString(value);

        std::wstring valueOriginal = stringToWideString(value);
        std::wstring result = stringToWideString(value);

        if (valueOriginal.length() > size)
        {
            result = L"";
            int index = 0;
            for (char& charIndex : value)
            {
                index++;
                if (index <= size)
                    result += charIndex;
                else
                    break;
            }
        }
        else if (valueOriginal.length() < size)
            for (int index = 0; index < size - valueOriginal.length(); index++)
                result += stringToWideString(emptyValue);
        else if (valueOriginal.length() == size)
            result = valueOriginal;

        return result;
    }

    std::wstring fixedSizeW(std::wstring value, int size, std::wstring emptyValue)
    {
        return fixedSizeW(wideStringToString(value), size, wideStringToString(emptyValue));
    }

    std::string getLastSlashItem(std::string value)
    {
        std::string result = "";
        int lastSlashPosition = -1;
        int index = 0;

        for (char& charIndex : value)
        {
            if (charIndex == '/')
                lastSlashPosition = index;
            index++;
        }

        if (lastSlashPosition < 0)
            return value;

        index = 0;
        for (char& charIndex : value)
        {
            if (index > lastSlashPosition)
                result += charIndex;
            index++;
        }  

        return result;
    }



    sf::Color stringToColor(std::string value, Manager* manager)
    {
        return stringToColor(stringToWideString(value), manager);
    };

    sf::Color stringToColor(std::wstring value, Manager* manager)
    {
        if (value == L"red")
            return sf::Color::Red;
        if (value == L"green")
            return sf::Color::Green;
        if (value == L"blue")
            return sf::Color(100, 100, 255, 255);
        if (value == L"yellow")
            return sf::Color::Yellow;
        if (value == L"magenta")
            return sf::Color::Magenta;
        if (value == L"cyan")
            return sf::Color::Cyan;
        if (value == L"light-blue" || value == stringToWideString(manager->language->getField("HUD", "DAMAGE-TYPE-MAGICAL")))
            return sf::Color(100, 100, 255, 255);
        if (value == L"dark-red" || value == stringToWideString(manager->language->getField("HUD", "DAMAGE-TYPE-PHYSICAL")))
            return sf::Color(180, 0, 0, 255);
        if (value == L"orange")
            return sf::Color(255, 150, 0, 255);
        if (value == L"purple" || value == stringToWideString(manager->language->getField("HUD", "DAMAGE-TYPE-UNKNOWN")))
            return sf::Color(200, 100, 255, 255);
        if (value == L"gold" || value == stringToWideString(manager->language->getField("HUD", "DAMAGE-TYPE-PURE")))
            return sf::Color(150, 150, 0, 255);
        if (value == L"gray")
            return sf::Color(100, 100, 100, 255);
        if (value == L"info")
            return sf::Color(150, 150, 150, 255);

        return sf::Color::White;
    }

    int updateLabelColor(sfe::RichText* label, std::string description, Manager* manager, sf::Color defaultColor, int textSize, bool sequencial)
    {
        return updateLabelColor(label, stringToWideString(description), manager, defaultColor, textSize, sequencial);
    }

    int updateLabelColor(sfe::RichText* label, std::wstring description, Manager* manager, sf::Color defaultColor, int textSize, bool sequencial)
    {
        if (label == nullptr || description == L"")
            return 0;

        std::wstring currentText = L"";
        std::wstring currentColor = L"";
        wchar_t colorPrefix = '{';
        wchar_t colorSuffix = '}';
        wchar_t endingSuffix = '@';
        bool colorFound = false;
        bool damageType = false;

        int breakLineSize = textSize;
        int charactersSize = 1;
        int charactersCount = 0;
        char breakLineSeparator = ' ';

        *label << defaultColor;

        for (wchar_t& charIndex : description)
        {
            charactersCount++;
            if (!colorFound)
            {
                colorFound = (charIndex == colorPrefix);
                if (colorFound)
                {
                    *label << currentText << defaultColor;
                    currentText = L"";
                }
            }
            else if (colorFound)
            {
                colorFound = (charIndex != colorSuffix);
                if (!colorFound)
                {
                    damageType = (currentColor == L"damage-type");
                    if (!damageType)
                        *label << stringToColor(currentColor, manager);
   
                    currentColor = L"";
                }
                else
                    currentColor += charIndex;
            }

            if (!colorFound && charIndex != colorSuffix && charIndex != endingSuffix)
            {
                currentText += charIndex;
                charactersSize++;
            }

            else if (charIndex == endingSuffix)
            {
                if (damageType)
                    *label << stringToColor(currentText, manager);
                *label << currentText << defaultColor;
                currentText = L"";
            }

            if (charIndex == breakLineSeparator && charactersSize >= breakLineSize)
            {
                currentText += L"\n";
                charactersSize = 1;
            }
            if (charIndex == '\n')
                charactersSize = 1;

            if (sequencial && currentText != L"")
            {
                *label << currentText << defaultColor;
                return charactersCount;
            }
        }

        *label << currentText << defaultColor;

        return charactersCount;
    }

    std::vector<std::string> getSplit(std::string value, std::string key)
    {
        std::vector<std::string> segmentList = {};
        boost::split(segmentList, value, boost::is_any_of(key));

        return segmentList;     
    }

    int onlyNumbers(std::string value)
    {
        std::string valueTemp = "";
        std::string charset = "1234567890";
       
        for (auto& charIndex : value)
        {
            std::size_t found = charset.find(charIndex);
            if (found != std::string::npos)
                valueTemp += charIndex;
            else
                break;
        }

        if (valueTemp != "")
            return boost::lexical_cast<int>(valueTemp);

        return 0.f;
    }

    std::string checkCharStandard(std::string value)
    {
        std::string valueTemp = boost::to_upper_copy<std::string>(value);

        std::string charset = "ABCDEFGHIJKLMNOPQRSTUVWXYZ1234567890-_ ";
        std::size_t found = charset.find(valueTemp);

        if (found != std::string::npos)
            return value;

        return "";
    }

    std::wstring stringToWideString(std::string value)
    {
        return std::wstring_convert<std::codecvt_utf8<wchar_t>>().from_bytes(value);
    }

    std::string wideStringToString(std::wstring value)
    {
        return std::string(value.begin(), value.end());
    }

    std::string removeFileExtension(std::string value)
    {
        size_t lastindex = value.find_last_of(".");
        return value.substr(0, lastindex);
    }

    bool numbersOnly(std::string value)
    {
        return std::all_of(value.begin(), value.end(), ::isdigit);
    }

    bool openUrl(std::string url)
    {
        std::system(std::string("start " + url).c_str());
        return true;
    }

    std::string uppercase(std::string value)
    {
        return boost::algorithm::to_upper_copy(value);
    }

}
