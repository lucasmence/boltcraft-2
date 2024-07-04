#include "sfxLib.hpp"
#include "../manager.hpp"
#include "../sfx/specialEffect.hpp"
#include "../unit/unit.hpp"

namespace sfxlib
{
    SpecialEffect* add(Manager* manager, 
                       std::string texture, 
                       std::string sound, 
                       sf::Vector2f position, 
                       std::string animation, 
                       float angle,
                       float scaleValue, 
                       float duration, 
                       bool behind,
                       bool fade,
                       Unit* target,
                       bool limitedTime,
                       bool useModel,
                       bool center,
                       std::string positionBody,
                       bool deathAllowed)
    {
        SpecialEffect* specialEffect = nullptr;
        
        if (texture == "" && useModel)
            return specialEffect;

        if (useModel)
        {
            specialEffect = new SpecialEffect(manager);
            specialEffect->load(texture, position);
            specialEffect->model->sprite->setScale(scaleValue, scaleValue);
        }
        else
            specialEffect = new SpecialEffect(manager, false, true, SpecialEffectType::setShape);

        specialEffect->behind = behind;
        specialEffect->angle = angle;
        specialEffect->limitedTime = limitedTime;
        specialEffect->fade = fade;
        specialEffect->timeLimitMax = duration;
        specialEffect->target = target;
        specialEffect->useTarget = (target != nullptr);
        specialEffect->positionBegin = position;
        specialEffect->position = positionBody;
        specialEffect->deathAllowed = deathAllowed;
        specialEffect->checkDeathAnimation();

        if (animation != "")
        {
            specialEffect->animation = animation;
            if (specialEffect->timeLimitMax <= 0.f)
                specialEffect->timeLimitMax = specialEffect->model->getAnimationTime(animation);

            if (animation == "death" && manager->globalSettings.deathParticle)
            {
                specialEffect->model->generateParticles(PositionRegion::prDefault);
                specialEffect->model->colorChangeTrigger(sf::Color(255,255,255,0));
            }
                         
        }

        if (center)
        {
            if (useModel)
                specialEffect->model->sprite->move(-specialEffect->model->sprite->getGlobalBounds().width / 2.f, -specialEffect->model->sprite->getGlobalBounds().height / 2.f);
            else
                specialEffect->shape->move(-specialEffect->shape->getGlobalBounds().width / 2.f, -specialEffect->shape->getGlobalBounds().height / 2.f);
        }    

        manager->addSpecialEffect(*specialEffect);   

        if (sound != "")
            manager->playSound(sound);

        return specialEffect;
    }

    bool addPowerUp(Manager* manager,
                    std::string texture,
                    std::string sound,
                    sf::Vector2f position,
                    std::string animation,
                    float angle,
                    float scaleValue,
                    float duration,
                    bool behind,
                    bool fade,
                    std::string text,
                    FloatingTextType floatingTextType,
                    int id,
                    float originalValue)
    {
        SpecialEffect* specialEffect = add(manager, texture, sound, position, animation, angle, scaleValue, duration, behind, fade);

        if (specialEffect == nullptr)
            return false;

        Damage::addFloatingText(manager, text, sf::Vector2f(position.x + specialEffect->model->sprite->getGlobalBounds().width, position.y - 5.f), floatingTextType, id, originalValue, false, true, false);

        return true;
    }
}
