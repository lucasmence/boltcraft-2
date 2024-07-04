#include "message.hpp"
#include "../trigger/script.hpp"
#include "../manager.hpp"

#include <iostream>

Message::Message()
{
	this->limitSentence = 255;
	this->limitList = 64;
	this->playerId = 0;
	this->isTyping = false;
	this->list.clear();
	this->text = "";
}

Message::~Message()
{
	this->isTyping = false;
	this->list.clear();
	this->text = "";
}

bool Message::inputBegin()
{
	this->text = "";
	this->isTyping = true;
	return true;
}

bool Message::inputEnd(Manager* manager)
{	
	this->isTyping = false;

	if (this->text == "")
		return false;

	if (this->list.size() >= this->limitList)
		this->list.pop_front();

	this->list.push_back(this->text);
	manager->playSound("hud/chat");

	script::execute(this->text, manager);

	this->text = "";
	return true;
}

bool Message::toggleinput(Manager* manager)
{
	if (this->isTyping)
		this->inputEnd(manager);
	else
		this->inputBegin();

	return true;
}

bool Message::textInput(char key)
{
    std::string keyValue = "";
    keyValue += key;

	if (key == '\n' || (int)key == 13)
		return false;

    if (keyValue == "\b" && this->text.length() > 0)
        this->text.pop_back();

    else if (this->text.length() < limitSentence && keyValue != "\b")
       this->text += keyValue;

	return true;
}
