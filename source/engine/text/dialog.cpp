#include "dialog.hpp"
#include "floatingText.hpp"
#include "../unit/unit.hpp"
#include "../manager.hpp"
#include "../library/searchLib.hpp"
#include <boost/algorithm/string.hpp>

DialogText::DialogText()
{
    this->text = "";
    this->key = "";
    this->value = -1;
}

DialogText::~DialogText()
{

}

Dialog::Dialog(Unit *unit, std::string name)
{
    this->unit = unit;
    this->name = name;
    this->active = false;
    this->dialogs.clear();
    this->encounter = true;
    this->dialogIndex = 0;
    this->value = -1;
}

Dialog::~Dialog()
{
    this->unit->manager->log->append("Destroying dialog...");

    for (auto &dialogIndex : this->dialogs)
        delete dialogIndex;

    this->dialogs.clear();
}

bool Dialog::load()
{
    this->active = false;

    json jsonFile = unit->manager->language->file;

    this->encounter = jsonFile.value("ENCOUNTER", false);

    std::string keywords[] = {"INTERACT", "ATTACK"};
    std::string unitName = boost::to_upper_copy(name);
    for (auto key : keywords)
    {
        for (int index = 0; index < jsonFile["DIALOGUES"][unitName][key].size(); index++)
        {
            DialogText *dialogText = new DialogText();
            dialogText->text = jsonFile["DIALOGUES"][unitName][key][index].value("TEXT", "");
            dialogText->key = key;
            dialogText->value = jsonFile["DIALOGUES"][unitName][key][index].value("VALUE", -1);
            this->dialogs.emplace_back(dialogText);
            this->active = true;
        }
    }

    jsonFile.clear();

    return this->active;
}

bool Dialog::showMessage(std::string key, int index, bool dialogBox)
{
    std::string text = "";

    if (!this->active)
        this->load();

    if (this->active)
    {
        int currentIndex = index;
        if (index == -1)
        {
            currentIndex = this->dialogIndex;
            this->dialogIndex++;

            if (this->dialogIndex >= this->dialogs.size())
                this->dialogIndex = 0;
        }
            
        text = this->getDialog(key, currentIndex);

        if (text != "")
        {
            this->encounter = false;

            if (dialogBox)
                this->unit->manager->addDialogBox(this->unit->title, text, this->unit->portrait);
            else
            {
                FloatingText *floatingText = new FloatingText(text,
                                                              this->unit->model->getPosition(PositionRegion::prCenterLeft),
                                                              FloatingTextType::fttDialog,
                                                              this->unit->owner,
                                                              0.f,
                                                              this->unit->manager, false, false, true);

                this->unit->manager->addFloatingText(*floatingText);
            }    
        }
    }

    return (text != "");
}

std::string Dialog::getDialog(std::string key, int index)
{
    std::string text = "";

    if (!this->active)
        this->load();

    if (this->active)
    {
        int definitiveIndex = index;
        if (index < 0)
        {
            int indexKeyCount = 0;
            for (auto &dialogText : this->dialogs)
                if (dialogText->key == key)
                    indexKeyCount++;

            if (indexKeyCount > 0)
                definitiveIndex = rand() % indexKeyCount;
        }

        int indexCount = 0;
        bool dialogFound = false;
        for (auto &dialogText : this->dialogs)
        {
            if (dialogText->key == key && this->value == dialogText->value && !dialogFound)
                if (indexCount >= definitiveIndex)
                {
                    dialogFound = true;
                    text = dialogText->text;
                }
                else
                    indexCount++;
        }
    }

    return text;
}
