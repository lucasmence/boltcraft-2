#include "json.hpp"
#include "textLib.hpp"

namespace Json
{
    json loadFromFile(std::string filename)
    {
        json jsonFile;
        try
        {
            std::ifstream fileStream(filename);
            fileStream >> jsonFile;
        }
        catch (...)
        {
            crashReport(10, filename);
            exit(0);
        }
        return jsonFile;
    }

    std::string getString(std::string value)
    {
        return TextLib::getString(value);
    }

    std::string getValueFromList(json file, std::string field, int index)
    {
        if (index >= 0 && file.size() > index)
            return file[index].value(field, "");

        index = rand() % file.size();
        return file[index].value(field, "");
    }

    bool crashReport(int type, std::string value)
    {
        json file;

        file["type"] = type;
        file["error"] = value;

        std::ofstream fileStream("crashlogs/" + TextLib::getCurrentDateTime() + ".json");
        fileStream << file;
        fileStream.close();

        std::ofstream fileStreamCurrent("crashlog.json");
        fileStreamCurrent << file;
        fileStreamCurrent.close();

        return true;
    }

    json merge(const json& a, const json& b)
    {
        json result = a;
        json tmp = b;
        for (json::iterator it = tmp.begin(); it != tmp.end(); ++it)
        {
            result[it.key()] = it.value();
        }
        return result;
    }
}
