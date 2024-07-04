#include <string>
#include <list>
#include "../object/object.hpp"

#pragma once

#ifndef LISTENER_HPP
#define LISTENER_HPP

class Manager;

namespace listener
{

	struct Listener
	{
		Object* target;
		Object* owner;
	};

	Listener add(std::list<Listener>& list, Listener listener);
	bool trigger(std::list<Listener>& list, Object* target, Manager* manager);

}

#endif
