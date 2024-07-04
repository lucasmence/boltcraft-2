#include <iostream>
#include <string>
#include <vector>
#include "json.hpp"

#pragma once

#ifndef CONSTANT_HPP
#define CONSTANT_HPP

namespace constant
{
    struct ConstantData
    {
        std::string group;
        std::string key;
        std::string value;
    };

    std::vector<ConstantData> loadList();
    std::string getField(std::vector<ConstantData> constantList, std::string key, std::string group = "CONSTANT");
    std::wstring getFieldW(std::vector<ConstantData> constantList, std::string key, std::string group = "CONSTANT");

    bool addNewList(std::vector<ConstantData>& constantList, json file, std::string group);
    bool clearList(std::vector<ConstantData>& constantList);
}

#endif

