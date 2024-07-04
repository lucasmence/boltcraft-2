#include <iostream>
#include <string>
#include <vector>

#pragma once

#ifndef TRIGGERLIB_HPP
#define TRIGGERLIB_HPP

namespace triggerlib
{
	int getInt(std::vector<int> &vector, int index = 0, int defaultValue = 0);
	bool getBool(std::vector<bool>& vector, int index = 0, bool defaultValue = true);
	float getFloat(std::vector<float>& vector, int index = 0, float defaultValue = 0.f);
	std::string getString(std::vector<std::string>& vector, int index = 0, std::string defaultValue = "");
}

#endif

