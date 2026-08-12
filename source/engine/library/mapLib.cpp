#include "mapLib.hpp"
#include "textLib.hpp"
#include "../manager.hpp"
#include <fstream>
#include <boost/filesystem.hpp>
#include <boost/algorithm/string.hpp>

namespace mapLib
{
    std::vector<MapData> getCustomMapList(Manager *manager)
    {
        std::vector<MapData> mapList;
        mapList.clear();

        boost::filesystem::path path = boost::filesystem::current_path() /= "data/maps/custom";
        boost::filesystem::directory_iterator iterator{path};

        std::list<std::string> listFiles;
        listFiles.clear();

        while (iterator != boost::filesystem::directory_iterator{})
        {
            std::ostringstream stringStreamFile;
            stringStreamFile << *iterator++;
            std::string filename = TextLib::getString(stringStreamFile.str());
            if (boost::filesystem::path(filename).extension().string() == ".json")
                listFiles.emplace_back(boost::filesystem::path(filename).stem().string() + boost::filesystem::path(filename).extension().string());
        }

        int index = 0;
        for (auto &filename : listFiles)
        {
            json file = Json::loadFromFile("data/maps/custom/" + filename);

            MapData mapData;
            mapData.id = boost::lexical_cast<std::string>(index);
            mapData.filename = boost::filesystem::path(filename).stem().string();
            mapData.version = Json::getString(file["map"].value("version", ""));
            mapData.caption = Json::getString(file["map"].value("name", ""));
            
            if (mapData.caption != "")
            {
                std::string mapCaption = manager->language->getField("MAP", boost::algorithm::to_upper_copy(TextLib::getLastSlashItem(mapData.caption)));
                if (boost::algorithm::to_upper_copy(mapData.caption) != mapCaption)
                    mapData.caption = mapCaption;
            }     

            if (validateCustomMap(mapData))
            {
                mapList.emplace_back(mapData);
                index++;
            }
        }

        listFiles.clear();
           
        return mapList;
    }

    bool validateCustomMap(MapData map)
    {
        if (map.filename == "" || map.version == "")
            return false;
            
        return true;
    }
}
