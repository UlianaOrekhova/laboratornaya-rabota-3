#include "Container.h"

#include <fstream>

void Container::print(std::ostream &out) const
{
    for (const std::string &item : getItems())
        out << item << " ";
    out << "\n";
}

bool Container::saveText(const std::string &fileName) const
{
    std::ofstream file(fileName);
    if (!file.is_open())
        return false;

    std::vector<std::string> items = getItems();
    file << items.size() << "\n";
    for (const std::string &item : items)
        file << item << "\n";

    return file.good();
}

bool Container::loadText(const std::string &fileName)
{
    std::ifstream file(fileName);
    int count = 0;
    if (!(file >> count) || count < 0)
        return false;

    std::string line;
    std::getline(file, line);

    std::vector<std::string> items;
    for (int i = 0; i < count; i++)
    {
        if (!std::getline(file, line))
            return false;
        items.push_back(line);
    }

    setItems(items);
    return true;
}

static void writeInt(std::ofstream &file, int value)
{
    file.write(reinterpret_cast<const char *>(&value), sizeof(value));
}

static bool readInt(std::ifstream &file, int &value)
{
    file.read(reinterpret_cast<char *>(&value), sizeof(value));
    return file.good();
}

bool Container::saveBinary(const std::string &fileName) const
{
    std::ofstream file(fileName, std::ios::binary);
    if (!file.is_open())
        return false;

    std::vector<std::string> items = getItems();
    writeInt(file, static_cast<int>(items.size()));
    for (const std::string &item : items)
    {
        writeInt(file, static_cast<int>(item.size()));
        file.write(item.data(), static_cast<std::streamsize>(item.size()));
    }

    return file.good();
}

bool Container::loadBinary(const std::string &fileName)
{
    const int maxLength = 1000000;

    std::ifstream file(fileName, std::ios::binary);
    int count = 0;
    if (!readInt(file, count) || count < 0)
        return false;

    std::vector<std::string> items;
    for (int i = 0; i < count; i++)
    {
        int length = 0;
        if (!readInt(file, length) || length < 0 || length > maxLength)
            return false;

        std::string item(length, '\0');
        if (length > 0 && !file.read(&item[0], length))
            return false;
        items.push_back(item);
    }

    setItems(items);
    return true;
}
