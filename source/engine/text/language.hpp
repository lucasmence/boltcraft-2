#include "../library/json.hpp"
#include <vector>

#pragma once 

#ifndef LANGUAGE_HPP
#define LANGUAGE_HPP

class Language
{
    public:
        json file;
        std::string name;

        Language(std::string filename);
        ~Language();
        bool reload(std::string filename);
        std::string getField(std::string category, std::string fieldname);
        std::wstring getFieldW(std::string category, std::string fieldname);
        std::string getDialog(std::string category, std::string fieldname);
        std::wstring getDialogW(std::string category, std::string fieldname);
        std::string getDialogBoxText(std::string unit, std::string name);
        std::wstring getDialogBoxTextW(std::string unit, std::string name);
        std::vector<std::string> getDialogBoxOptions(std::string unit, std::string name);
};

#endif


