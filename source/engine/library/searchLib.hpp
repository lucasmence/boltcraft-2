#include <string>
#include <vector>

#pragma once

namespace SearchLib
{
    bool fileExists (const std::string& name);
    std::vector<std::string> getFileList(std::string directory, std::string filter, bool allFolders = true, std::string base = "");
    std::string getFileLastWriteTime(std::string value);
    std::string getFilename(std::string value);
    bool deleteFile(std::string value);
}
