#include <string>
#include <list>

#pragma once

#ifndef MESSAGE_HPP
#define MESSAGE_HPP

class Manager;

class Message
{

public:
	int limitSentence;
	int limitList;
	int playerId;
	bool isTyping;
	std::list<std::string> list;
	std::string text;

	Message();
	~Message();
	bool textInput(char key);
	bool inputBegin();
	bool inputEnd(Manager* manager);
	bool toggleinput(Manager* manager);


};

#endif
