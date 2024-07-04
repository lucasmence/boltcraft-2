#include "triggerLib.hpp"

namespace triggerlib
{
	int getInt(std::vector<int>& vector, int index, int defaultValue)
	{
		if (vector.size() > index)
			return vector.at(index);

		return defaultValue;
	}
	bool getBool(std::vector<bool>& vector, int index, bool defaultValue)
	{
		if (vector.size() > index)
			return vector.at(index);

		return defaultValue;
	}
	float getFloat(std::vector<float>& vector, int index, float defaultValue)
	{
		if (vector.size() > index)
			return vector.at(index);

		return defaultValue;
	}
	std::string getString(std::vector<std::string>& vector, int index, std::string defaultValue)
	{
		if (vector.size() > index)
			return vector.at(index);

		return defaultValue;
	}
}
