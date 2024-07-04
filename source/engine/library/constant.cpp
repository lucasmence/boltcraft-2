#include "constant.hpp"
#include "../library/textLib.hpp"
#include <fstream>
#include <boost/algorithm/string.hpp>

namespace constant
{
    std::vector<ConstantData> loadList()
    {
        std::vector<ConstantData> constantList;
        constantList.clear();

        json jsonFile = Json::loadFromFile("data/options/constants.json");

        std::string dataGroup = "DATA";

        for (int fieldIndex = 0; fieldIndex < jsonFile[dataGroup].size(); fieldIndex++)
        {
            ConstantData constantData;
            constantData.group = "CONSTANT";
            constantData.key = Json::getString(jsonFile[dataGroup][fieldIndex].value("key", ""));
            constantData.value = Json::getString(jsonFile[dataGroup][fieldIndex].value("value", ""));

            constantList.push_back(constantData);
        }
        
        jsonFile.clear();
        return constantList;
    }

    std::string getField(std::vector<ConstantData> constantList, std::string key, std::string group)
    {
        for (auto constantData : constantList)
            if (key == constantData.key)
                return constantData.value;

        return "";
    }

    std::wstring getFieldW(std::vector<ConstantData> constantList, std::string key, std::string group)
    {
        return TextLib::stringToWideString(getField(constantList, key, group));
    }

    bool addNewList(std::vector<ConstantData>& constantList, json file, std::string group)
    {
        for (auto &element : file[group].items())
        {
            ConstantData constantData;
            constantData.group = group;
            constantData.key = Json::getString(element.key());
            constantData.value = Json::getString(element.value());

            constantList.push_back(constantData);
        }
        return true;
    }

    bool clearList(std::vector<ConstantData>& constantList)
    {
        constantList.clear();
        constantList = loadList();
        return true;
    }
}
