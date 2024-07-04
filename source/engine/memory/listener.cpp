#include <iostream>
#include "listener.hpp"
#include "../manager.hpp"


namespace listener
{
	Listener add(std::list<Listener>& list, Listener listener)
	{
		if (listener.owner == nullptr || listener.target == nullptr)
			return listener;

		listener.target->useListener = true;
		list.push_back(listener);
		return listener;
	}

	bool trigger(std::list<Listener>& list, Object* target, Manager *manager)
	{
		if (target == nullptr)
			return false;

		if (!target->useListener || manager->currentGameEvent != CurrentGameEvent::cgeStage)
			return false;

		for (auto& listener : list)
		{
			if (listener.target == target && listener.target != nullptr && target)
			{
				listener.owner->triggerListener(target);
				listener.target->useListener = false;
				listener.target = nullptr;
			}
				
			if (listener.owner == target)
				listener.owner = nullptr;
			if (listener.target == nullptr || listener.owner == nullptr)
			{
				listener.target = nullptr;
				listener.owner = nullptr;
			}
		}

		list.erase(std::remove_if(list.begin(),
								  list.end(),
								  [](Listener& listener) {return (listener.owner == nullptr || listener.target == nullptr); }),
								  list.end());
			
		return false;
	}
}