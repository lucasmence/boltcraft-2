#include "language.hpp"
#include "../library/textLib.hpp"

Language::Language(std::string filename)
{
    this->name = filename;
    this->file = Json::loadFromFile("data/text/" + filename + ".json");
}

Language::~Language()
{

}

bool Language::reload(std::string filename)
{
    this->name = filename;
    this->file = Json::loadFromFile("data/text/" + filename + ".json");
    return true;
}

std::string Language::getField(std::string category, std::string fieldname)
{
    std::string text = this->file[category].value(fieldname, fieldname);
    return text;
}

std::wstring Language::getFieldW(std::string category, std::string fieldname)
{
    return TextLib::stringToWideString(this->getField(category, fieldname));
}

std::string Language::getDialog(std::string category, std::string fieldname)
{
    std::string text = this->file["DIALOGUES"][category].value(fieldname, fieldname);
    return text;
}

std::wstring Language::getDialogW(std::string category, std::string fieldname)
{
    return TextLib::stringToWideString(this->getDialog(category, fieldname));
}

std::string Language::getDialogBoxText(std::string unit, std::string name)
{
    for (int index = 0; index < this->file["DIALOGUES"][unit]["QUESTS"].size(); index++)
        if (this->file["DIALOGUES"][unit]["QUESTS"][index].value("NAME", "") == name)
            return this->file["DIALOGUES"][unit]["QUESTS"][index].value("TEXT", "");
    return "";
}

std::wstring Language::getDialogBoxTextW(std::string unit, std::string name)
{
    return TextLib::stringToWideString(this->getDialogBoxText(unit, name));
}

std::vector<std::string> Language::getDialogBoxOptions(std::string unit, std::string name)
{
    std::vector<std::string> options;
    options.clear();
    for (int index = 0; index < this->file["DIALOGUES"][unit]["QUESTS"].size(); index++)
        if (this->file["DIALOGUES"][unit]["QUESTS"][index].value("NAME", "") == name)
        {
            for (int subIndex = 0; subIndex < this->file["DIALOGUES"][unit]["QUESTS"][index]["OPTIONS"].size(); subIndex++)
                options.emplace_back(this->file["DIALOGUES"][unit]["QUESTS"][index]["OPTIONS"][subIndex].value("TEXT", ""));

            return options;
        }
    return options;
}
