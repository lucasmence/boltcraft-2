#include "object.hpp"
#include <iostream>

Object::Object()
{
    this->id = 0;
    this->name = "";
    this->type = 0;
    this->useListener = false;
    this->variable = "";
};

Object::~Object()
{

}

void Object::setId(int id) 
{ 
    this->id = id; 
}

void Object::setName(std::string name) 
{ 
    this->name = name; 
}

void Object::setType(int type) 
{ 
    this->type = type; 
}

int Object::getId(void) 
{ 
    return this->id; 
}

std::string Object::getName(void) 
{ 
    return this->name; 
}

int Object::getType(void) 
{ 
    return this->type; 
}

bool Object::triggerListener(Object* target)
{
    return true;
}
