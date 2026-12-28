#pragma once

#include <ostream>
#include <string>
#include <vector>

class Container
{
public:
    Container() = default;
    virtual ~Container() = default;
    Container(const Container &) = delete;
    Container &operator=(const Container &) = delete;

    virtual std::vector<std::string> getItems() const = 0;
    virtual void setItems(const std::vector<std::string> &items) = 0;

    void print(std::ostream &out) const;

    bool saveText(const std::string &fileName) const;
    bool loadText(const std::string &fileName);

    bool saveBinary(const std::string &fileName) const;
    bool loadBinary(const std::string &fileName);
};
