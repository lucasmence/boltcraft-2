#include "../object/object.hpp"
#include "texturepack.hpp"
#include <memory>
#include <../external/Candle/include/Candle/RadialLight.hpp>

#pragma once

#ifndef MODEL_HPP
#define MODEL_HPP

enum class PositionRegion {prCenter, prTop, prBottom, prDefault, prCenterLeft, prCenterRight, prBehind, prSight, prMiddle};
enum class DirectionType {dtDual, dtQuad, dtOcto};
enum class ModelDivision {mdDefault, mdHud};
enum class ModelColorChange {mccNone, mccChanging, mccReseting};

struct Particle
{
    float time;
    float angle;
    float particleScaleReduction;
    float rotation;
    float speed;
    int particleAlphaReduction;
    sf::Sprite* sprite;
    sf::RectangleShape* shape;
};

struct AnimationName
{
    std::string name;
    int times;
};

class Manager;

class Model
{
public:
    Manager *manager;
    sf::Sprite *sprite;
    sf::Texture *texture;
    TexturePack::ModelData data;
    TexturePack::Animation *currentAnimation;
    std::list <TexturePack::Animation*> animations;
    sf::Vector2f safePosition;
    sf::FloatRect dimensions;
    sf::IntRect textureRectOriginal;
    std::vector <TexturePack::Body> body;
    std::string filename;
    std::string animationName;
    std::string name;
    sf::Color colorCurrent;
    sf::Color colorOriginal;
    sf::Color colorDamage;
    int colorChangeSpeed;
    ModelColorChange colorChange;
    bool originalColorChange;
    bool silent;
    bool sightVisible;
    candle::RadialLight light;
    std::list<Particle*> particles;

    int priority;
    int variationValue;

    float timerValue;
    float scaleValue;
    float motionTrailTimer;
    float motionTrailInitialTimer;
    float animationSpeed;
    float lastAngle;
    float speedValue;
    float deathShatteringExpiration;
    float fadeInActive;

    bool knockbacked;
    bool enabled;
    bool motionTrailCinematic;
    bool spawned;
    DirectionType directions;

    Model(Manager *manager);
    ~Model();
    bool load(std::string filename, sf::Vector2f position, ModelDivision division = ModelDivision::mdDefault, int variationValue = -1);
    bool loadLight(json& file);
    bool playAnimation(std::string animationName, float angle, float timer, bool forced = false);
    bool moveCenter();
    bool loadBodyDefault();

    bool colorDamageTrigger();
    bool colorDamageUpdate(float timer);
    bool colorUpdate(float timer);
    bool colorChangeTrigger(sf::Color color);
    bool colorChangeReset();

    sf::Vector2f getPosition(PositionRegion region = PositionRegion::prCenter);
    sf::Vector2f getPositionBody(std::string name, PositionRegion regionDefault);
    sf::Vector2f getPositionWeapon(float angle, float distance = 0.5f);
    void resetOrigin();
    void scale(float value);
    void chooseAnimation(TexturePack::Animation *animation);
    float getAnimationTime(std::string name = "");
    sf::FloatRect getDimensions();
    bool motionTrailUpdate(float timer);
    json loadData(std::string filename, ModelDivision division);
    bool unloadAsset();
    bool checkAnimationName(std::string name);
    bool fixOrigin();
    bool updateParticles(float timer);
    bool generateParticles(PositionRegion positionInitial = PositionRegion::prCenter, \
                           bool useTexture = true, 
                           sf::Color color = sf::Color(255,255,255,255), 
                           int particlesCount = 0, 
                           float expiration = 1.5f, 
                           float particlesSize = 5.f,
                           int particleAlphaReduction = 2,
                           float particleScaleReduction = 0.02f,
                           float rotation = 18.f,
                           float speed = 3.f);
    bool clearParticles();
    bool drawParticles(float timer);
    bool fadeIn();
    bool fadeOut();

};

#endif
