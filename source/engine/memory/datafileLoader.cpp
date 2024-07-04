#include "datafileLoader.hpp"
#include <iostream>

namespace datafileloader
{
	datafile add(std::list<datafile>& list, std::string filename, std::string subPath)
	{
		datafile data;
		data.filename = filename;
		data.subPath = subPath;
		data.data = Json::loadFromFile("data/" + subPath + filename + ".json");
		list.emplace_back(data);
		return data;
	}

	datafile find(std::list<datafile>& list, std::string filename, std::string subPath)
	{
		datafile data;
		data.filename = "";
		data.subPath = "";

		for (auto& dataIndex : list)
			if (dataIndex.filename == filename && dataIndex.subPath == subPath)
				return dataIndex;				

		return data;
	}

	json findOrAdd(std::list<datafile>& list, std::string filename, std::string subPath)
	{
		datafile data = find(list, filename, subPath);
		if (data.filename == "")
			data = add(list, filename, subPath);
		return data.data;
	}
}