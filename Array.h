#pragma once

#include "Container.h"

class ArrayData : public Container
{
private:
    std::string *items;
    int count;
    int capacity;

    void grow();

public:
    ArrayData();
    ~ArrayData() override;

    void pushBack(const std::string &value);
    bool insertAt(int index, const std::string &value);
    bool getAt(int index, std::string &value) const;
    bool setAt(int index, const std::string &value);
    bool eraseAt(int index);
    int length() const;
    void clear();

    std::vector<std::string> getItems() const override;
    void setItems(const std::vector<std::string> &values) override;
};
