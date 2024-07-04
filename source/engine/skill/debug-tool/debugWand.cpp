#include "debugWand.hpp"
#include "../../manager.hpp"

SkillDebugWand::SkillDebugWand()
{
    this->target = nullptr;
}
SkillDebugWand::~SkillDebugWand()
{
    this->manager->log->append("Destroying debugWand...");
}

bool SkillDebugWand::load(json& jsonFile)
{
    SkillSelectUnit::load(jsonFile);

    return true;
}

bool SkillDebugWand::update(float timer)
{
    SkillSelectUnit::update(timer);
     for (auto &session : this->sessions)
        if (session->active)
        {
            if (session->durationInterval == 0.f)
            {
                std::cout << "name: " << session->target->getName() << std::endl;
                std::cout << "sprite-range: " << session->target->model->currentAnimation->spriteRange << std::endl;
                std::cout << "animated(b): " << session->target->model->currentAnimation->animated << std::endl;
                std::cout << "speed: " << session->target->model->currentAnimation->speed << std::endl;
                std::cout << "multi-speed(b): " << session->target->model->currentAnimation->multiSpeed << std::endl;
                std::cout << "sprite-count: " << session->target->model->currentAnimation->spriteCount << std::endl;
                std::cout << "sprite-order: " << session->target->model->currentAnimation->spriteOrder << std::endl;
                std::cout << "sprite-limit: " << session->target->model->currentAnimation->spriteLimit << std::endl;
                std::cout << "sprite-direction-left: " << session->target->model->currentAnimation->spriteDirection->left << std::endl;
                std::cout << "loop(b): " << session->target->model->currentAnimation->loop << std::endl;
                std::cout << "timer-value: " << session->target->model->timerValue << std::endl;

                session->durationInterval += timer;
            }
        }
        else
        {
            if (!session->finished)
            {
                session->target = nullptr;
                session->finished = true;
            }
        }

    return true;
}
