#include <string>
#include <list>
#include "../library/json.hpp"

#pragma once

#ifndef DATAFILELOADER_HPP
#define DATAFILELOADER_HPP

namespace datafileloader
{

	struct datafile
	{
		std::string filename;
		std::string subPath;
		json data;
	};

	datafile add(std::list<datafile>& list, std::string filename, std::string subPath);
	datafile find(std::list<datafile>& list, std::string filename, std::string subPath);
	json findOrAdd(std::list<datafile>& list, std::string filename, std::string subPath);
}

#endif
