#include <sys/stat.h>
#include <string>
#include <fstream>
#include <sstream>
#include <boost/filesystem.hpp>
#include <boost/algorithm/string.hpp>
#include <boost/filesystem/operations.hpp>
#include <ctime>

#include "searchLib.hpp"
#include "json.hpp"

namespace SearchLib
{
    bool fileExists (const std::string& name)
    {
      struct stat buffer;
      return (stat (name.c_str(), &buffer) == 0);
    }

    std::vector<std::string> getFileList(std::string directory, std::string filter, bool allFolders, std::string base)
    {
        if (directory == "" || filter == "")
            return {};

        std::vector<std::string> list = {};

        boost::filesystem::path path = directory;
        if (base == "")
            path = boost::filesystem::current_path() /= "data/" + directory;
        else
            base += "\\";

        for (auto& entry : boost::make_iterator_range(boost::filesystem::directory_iterator(path), {}))
            if (boost::filesystem::is_directory(entry) && allFolders)
            {
                std::ostringstream stringStreamDirectory, stringStreamName;
                stringStreamDirectory << entry;
                stringStreamName << entry.path().filename();
                std::string directory = Json::getString(stringStreamDirectory.str()), baseName = Json::getString(stringStreamName.str());
                boost::algorithm::replace_all(directory, "\\", "/");
                std::vector<std::string> subListFiles = getFileList(directory, filter, allFolders, baseName);
                if (subListFiles.size() > 0)
                    list.insert(list.end(), subListFiles.begin(), subListFiles.end());
            }
            else if (boost::filesystem::extension(entry) == filter)
                list.emplace_back(base + boost::filesystem::basename(entry));

        return list;
    }

    std::string getFileLastWriteTime(std::string value)
    {
        if (!fileExists(value))
            return "";

        boost::filesystem::path path{ value };

        std::time_t time = boost::filesystem::last_write_time(path);
        return std::ctime(&time);
    }

    std::string getFilename(std::string value)
    {
        boost::filesystem::path path{ value };

        return path.filename().string();

    }

    bool deleteFile(std::string value)
    {
        std::string prePath = value;
        boost::filesystem::path path = boost::filesystem::current_path() /= prePath;
        boost::filesystem::remove(path);

        return true;
    }
}
