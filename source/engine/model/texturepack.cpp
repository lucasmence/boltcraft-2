#include "texturepack.hpp"
#include "../manager.hpp"
#include <boost/lexical_cast.hpp>
#include <string>

namespace TexturePack
{
    Animation::Animation()
    {
        this->direction = "";
        this->spriteLimit = 128;
        this->spriteRange = 64;
        this->spriteCount = 0;
        this->spriteOrder = 1;
        this->centerPoint = sf::Vector2f(-1.f, -1.f);
        this->scalePoint = sf::Vector2f(1.f, 1.f);
        this->speed = 0.50f;
        this->scale = 1.f;
        this->angleRotate = 0.f;
        this->animated = true;
        this->sideFlip = false;
        this->reverseMode = false;
        this->flipped = false;
        this->multiSpeed = false;
        this->loop = true;
        this->finished = false;
        this->spriteDirection = nullptr;
        this->spriteCreated = false;
        this->flip = false;
        this->speedOrder.clear();
    }

    Animation::~Animation()
    {
        if (this->spriteDirection != nullptr)
            delete this->spriteDirection;

        this->speedOrder.clear();
    }

    void loadBody(json jsonFile,
                  std::list <Animation*>* animations,
                  std::vector <Body> &body,
                  sf::Vector2f &dimensions,
                  ModelData& data)
    {
        animations->clear();

        dimensions = sf::Vector2f(-1.f, -1.f);
        data.motionTrailFrequency = jsonFile.value("motion-trail-frequency", 0.f);
        data.motionTrail = false;
        data.autoScale = jsonFile.value("auto-scale", true);
        data.sfxSpawn = Json::getString(jsonFile.value("sfx-spawn", ""));
        data.textureOriginalChance = jsonFile.value("texture-original-chance", 50);
        data.lightDistance = jsonFile.value("light-distance", 0);
        data.randomTick = jsonFile.value("random-tick", 0.f);
        data.propGeneration = jsonFile.value("prop-generation", "");
        data.textureRepeat = jsonFile.value("texture-repeat", false);
        data.camouflage = jsonFile.value("camouflage", false);
        data.textureBlood = Json::getString(jsonFile.value("texture-blood", ""));
        data.shadow = jsonFile.value("shadow", false);
        data.itemDrop = jsonFile.value("item-drop", false);
        data.shadowPosition = jsonFile["shadow-position"].size() == 2 ? sf::Vector2f(jsonFile["shadow-position"].value("x", 0.f), jsonFile["shadow-position"].value("y", 0.f)) : sf::Vector2f(0.f, 0.f);
        data.shadowScale = jsonFile.value("shadow-scale", 0.5f);
        data.sign = jsonFile.value("sign", "");
        data.hitVariantsException.clear();

        data.hitCooldown = jsonFile.value("hit-cooldown", 0.f);
        if (data.hitCooldown > 0.f)
        {
            data.hitParticleTexture = Json::getString(jsonFile.value("hit-particle-texture", ""));
            data.hitParticleCount = jsonFile.value("hit-particle-count", 0);
            data.hitParticleRadius = jsonFile.value("hit-particle-radius", 0.f);
            data.hitParticleSound = Json::getString(jsonFile.value("hit-particle-sound", ""));
            data.hitTextureOrigin = jsonFile["hit-texture-origin"].size() == 2 ? sf::Vector2i(jsonFile["hit-texture-origin"].value("x", 0), jsonFile["hit-texture-origin"].value("y", 0)) : sf::Vector2i(0, 0);
            data.hitTexturePosition = jsonFile["hit-texture-position"].size() == 2 ? sf::Vector2f(jsonFile["hit-texture-position"].value("x", 0.f), jsonFile["hit-texture-position"].value("y", 0.f)) : sf::Vector2f(0.f, 0.f);
            data.hitVibrationDuration = jsonFile.value("hit-vibration-duration", 0.f);
            data.hitVibrationSpeed = jsonFile.value("hit-vibration-speed", 0.f);
            data.hitVibrationDistance = jsonFile.value("hit-vibration-distance", 0.f);
            data.hitVibrationMovementSpeed = jsonFile.value("hit-vibration-movement-speed", 0.f);
            data.hitDrop = jsonFile.value("hit-drop", false);

            for (int fieldIndex = 0; fieldIndex < jsonFile["hit-variants-exception"].size(); fieldIndex++)
                data.hitVariantsException.push_back(jsonFile["hit-variants-exception"][fieldIndex].value("value", 0));
        } 
        
        if (jsonFile["edges"].size() == 4)
            data.edges = sf::FloatRect(jsonFile["edges"].value("x", 0.f), jsonFile["edges"].value("y", 0.f), jsonFile["edges"].value("width", 0.f), jsonFile["edges"].value("height", 0.f));

        std::string bodyGroup = "body";

        for (int index = 0; index < jsonFile["body"].size(); index++)
        {
            Body bodyPart;
            bodyPart.name = jsonFile["body"][index].value("name", "");
            bodyPart.position = sf::Vector2f(jsonFile["body"][index].value("value-x", 0.f),
                                                jsonFile["body"][index].value("value-y", 0.f));
            if (bodyPart.name != "")
                body.push_back(bodyPart);
        }  

        std::string animationGroup = "animation";
        for (int index = 0; index < jsonFile[animationGroup].size(); index++)
        {
            std::string indexString = boost::lexical_cast<std::string>(index);
            if (jsonFile[animationGroup][index].value("divided", false))
                for (int subIndex = 0; subIndex < jsonFile[animationGroup][index].value("divided-count",0); subIndex++)
                    loadAnimation(jsonFile, animations, dimensions, index, subIndex);
            else
                loadAnimation(jsonFile, animations, dimensions, index);
        }

        jsonFile.clear();
    }

    sf::Texture *load(json file,
                      std::string texturename,
                      std::list <Animation*>* animations,
                      std::vector <Body> &body,
                      sf::Vector2f &dimensions,
                      ModelData& data,
                      Manager *manager)
    {
        json jsonFile = file;
        loadBody(jsonFile, animations, body, dimensions, data);

        std::string textureName = Json::getString(jsonFile.value("texturename", ""));
        jsonFile.clear();

        return manager->findTexture(texturename, textureName);
    }

    void loadAnimation(json jsonFile,
                       std::list <Animation*>* animations,
                       sf::Vector2f &dimensions,
                       int index,
                       int subIndex)
    {

        Animation *subAnimation = new Animation;

        sf::IntRect *spriteDirection = new sf::IntRect;
        subAnimation->spriteDirection = spriteDirection;
        subAnimation->spriteCreated = true;

        std::string indexString = boost::lexical_cast<std::string>(index);
        std::string subIndexString = boost::lexical_cast<std::string>(subIndex);
        std::string animationGroup = "animation";

        subAnimation->scale = jsonFile.value("scale", 0.f);

        subAnimation->sound = jsonFile[animationGroup][index].value("sound", "");
        subAnimation->direction = jsonFile[animationGroup][index].value("direction", "");
        subAnimation->sfx = jsonFile[animationGroup][index].value("sfx", "");

        if (dimensions.x < 0.f)
            dimensions.x = jsonFile[animationGroup][index].value("sprite-direction-width", -1.f);
        if (dimensions.y < 0.f)
            dimensions.y = jsonFile[animationGroup][index].value("sprite-direction-height", -1.f);

        int xIncrease = jsonFile[animationGroup][index].value("divided-x", 0);
        int yIncrease = jsonFile[animationGroup][index].value("divided-y", 0);

        subAnimation->frequency = jsonFile[animationGroup][index].value("frequency", 0.f);
        subAnimation->spriteDirection->left = jsonFile[animationGroup][index].value("sprite-direction-left", 0);
        subAnimation->spriteDirection->top = jsonFile[animationGroup][index].value("sprite-direction-top", 0);
        subAnimation->speed = jsonFile[animationGroup][index].value("speed", 0.f);
        subAnimation->spriteDirection->width = jsonFile[animationGroup][index].value("sprite-direction-width", 0);
        subAnimation->spriteDirection->height = jsonFile[animationGroup][index].value("sprite-direction-height", 0);
        subAnimation->spriteLimit = jsonFile[animationGroup][index].value("sprite-limit", 0);
        subAnimation->spriteRange = jsonFile[animationGroup][index].value("sprite-range", 0);
        subAnimation->centerPosition = sf::Vector2f(jsonFile[animationGroup][index].value("center-position-x", subAnimation->spriteDirection->width * 0.5f),
                                                    jsonFile[animationGroup][index].value("center-position-y", subAnimation->spriteDirection->height * 0.5f));
        subAnimation->animated = (jsonFile[animationGroup][index].value("animated", true));
        subAnimation->sideFlip = (jsonFile[animationGroup][index].value("side-flip", false));
        subAnimation->flip = (jsonFile[animationGroup][index].value("flip", false));

        subAnimation->loop = (jsonFile[animationGroup][index].value("loop", true));
        subAnimation->reverseMode = (jsonFile[animationGroup][index].value("reverse-mode", false));
        subAnimation->centerPoint = sf::Vector2f(jsonFile[animationGroup][index].value("center-x", 0.f),
                                                 jsonFile[animationGroup][index].value("center-y", 0.f));
        subAnimation->scalePoint = sf::Vector2f(jsonFile[animationGroup][index].value("scale-x", 1.f),
                                                jsonFile[animationGroup][index].value("scale-y", 1.f));
        subAnimation->angleRotate = jsonFile[animationGroup][index].value("angle-rotate", 0.f);

        if (subIndex >= 0)
        {
            subAnimation->spriteDirection->top += (subIndex * yIncrease);
            subAnimation->spriteDirection->left += (subIndex * xIncrease);
            subAnimation->animationName = Json::getString(jsonFile[animationGroup][index].value("name", "")) + subIndexString;
        }
        else
            subAnimation->animationName = Json::getString(jsonFile[animationGroup][index].value("name", ""));

        for (int subSecondIndex = 0; subSecondIndex < jsonFile[animationGroup][index]["speeds"].size(); subSecondIndex++)
        {
            subAnimation->multiSpeed = true;
            std::string subSecondIndexString = boost::lexical_cast<std::string>(subSecondIndex);
            float speedValue = jsonFile[animationGroup][index]["speeds"][subSecondIndex].value("value", 0.f);
            subAnimation->speedOrder.push_back(speedValue);
        }

        animations->push_back(subAnimation);
        jsonFile.clear();
    }
}

