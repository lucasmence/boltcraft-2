#include <string>
#include <SFML/Graphics.hpp>

#pragma once

#ifndef OBJECT_HPP
#define OBJECT_HPP

class Object
{
    private:
        long int id;
        std::string name;
        int type;

    public:
        bool useListener;
        std::string variable;

        Object();
        ~Object();

        void setId(int id);
        void setName(std::string name);
        void setType(int type);

        int getId(void);
        std::string getName(void);
        int getType(void);

        virtual bool triggerListener(Object *target);
};

#endif
