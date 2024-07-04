#include <iostream>
#include <fstream>
#include <string>
#include <boost/algorithm/string.hpp>
#include "../external/nlohmann/json.hpp"

#pragma once

#ifndef JSON_HPP
#define JSON_HPP

using json = nlohmann::json;

namespace Json
{
    json loadFromFile(std::string filename);
    std::string getString(std::string value);
    std::string getValueFromList(json file, std::string field, int index = -1);
    bool crashReport(int type, std::string value);
    json merge(const json& a, const json& b);
}

#endif

