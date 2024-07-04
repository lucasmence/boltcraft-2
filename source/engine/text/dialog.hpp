#include "../library/json.hpp"
#include <vector>

#pragma once 

#ifndef DIALOG_HPP
#define DIALOG_HPP

class Unit;

class DialogText
{
    public:
        std::string text;
        std::string key;
        int value;

        DialogText();
        ~DialogText();
};

class Dialog
{
    public:
        std::vector <DialogText*> dialogs;
        Unit *unit;
        bool active;
        bool encounter;
        std::string name;
        int dialogIndex;
        int value;

        Dialog(Unit *unit, std::string name);
        ~Dialog();
        bool showMessage(std::string key, int index = 0, bool dialogBox = false);
        std::string getDialog(std::string key, int index = 0);
        bool load();
};

#endif


