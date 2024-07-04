#include "skillLinear.hpp"

#pragma once 

#ifndef SKILLLINEARBOOMERANG_HPP
#define SKILLLINEARBOOMERANG_HPP

class SkillLinearBoomerang: public SkillLinear
{
    public:
        float damageSecond;
        std::vector<Buff*> buffsSecond;
        std::vector<std::string> buffsNameSecond;

        SkillLinearBoomerang();
        ~SkillLinearBoomerang();
        bool load(json& jsonFile);
        bool update(float timer);
        bool updateAttributes(int chargeValue = -1);
        bool setAttributeUpdateLock(bool value);
        std::string getField(std::string fieldName);
};

#endif

