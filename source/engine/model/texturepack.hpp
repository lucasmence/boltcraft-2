#include <SFML/Graphics.hpp>
#include <string.h>
#include <list>
#include "../library/json.hpp"

#pragma once

#ifndef TEXTUREPACK_HPP
#define TEXTUREPACK_HPP

class Manager;

namespace TexturePack
{
    struct Body
    { 
        std::string name;
        sf::Vector2f position;
    };

    struct ModelData
    {
        std::string sfxSpawn;
        std::string textureBlood;
        bool autoScale;
        bool motionTrail;
        bool textureRepeat;
        bool shadow;
        bool camouflage;
        bool itemDrop;
        sf::Vector2f shadowPosition;
        float shadowScale;
        float motionTrailFrequency;
        int textureOriginalChance;
        float lightDistance;
        float randomTick;
        std::string propGeneration;
        sf::FloatRect edges;
        std::string sign;

        std::string hitParticleTexture;
        int hitParticleCount;
        float hitParticleRadius;
        sf::Vector2i hitTextureOrigin;
        sf::Vector2f hitTexturePosition;
        std::string hitParticleSound;
        float hitVibrationDuration;
        float hitVibrationSpeed;
        float hitCooldown;
        float hitVibrationDistance;
        float hitVibrationMovementSpeed;
        bool hitDrop;
        std::vector<int> hitVariantsException;
    };

    class Animation
    {
        public:
            std::string direction;
            std::string animationName;
            std::string sfx;
            std::string sound;
            sf::IntRect *spriteDirection;
            std::vector<float> speedOrder;
            sf::Vector2f centerPosition;
            int spriteLimit;
            int spriteRange;
            int spriteCount;
            int spriteOrder;
            float speed;
            float scale;
            float frequency;
            sf::Vector2f centerPoint;
            sf::Vector2f scalePoint;
            bool animated;
            bool sideFlip;
            bool reverseMode;
            bool flipped;
            bool multiSpeed;
            bool loop;
            bool finished;
            bool spriteCreated;
            bool flip;
            float angleRotate;

            Animation();
            ~Animation();
    };

    sf::Texture *load(json file,
                      std::string texturename,
                      std::list <Animation*>* animations,
                      std::vector <Body> &body,
                      sf::Vector2f &dimensions,
                      ModelData &data,  
                      Manager *manager);

    void loadAnimation(json jsonFile,
                       std::list <Animation*>* animations,
                       sf::Vector2f &dimensions,
                       int index,
                       int subIndex = -1);

    void loadBody(json jsonFile,
                  std::list <Animation*>* animations,
                  std::vector <Body> &body,
                  sf::Vector2f &dimensions,
                  ModelData& data);
}

#endif

