#include "../abilityActive.hpp"
#include "../../library/json.hpp"
#include <iostream>

#pragma once 

#ifndef SKILLMERCHANTRAVEL_HPP
#define SKILLMERCHANTRAVEL_HPP

struct MapObject
{
    public:
        std::string name;
        std::string caption;
};

class SkillMerchantTravel: public AbilityActive
{
    public:

        std::vector<std::string> dialogText;
        std::vector<MapObject> mapList;
        bool dialogActive;

        SkillMerchantTravel();
        ~SkillMerchantTravel();
        bool load(json& jsonFile);
        bool update(float timer);
};

#endif
