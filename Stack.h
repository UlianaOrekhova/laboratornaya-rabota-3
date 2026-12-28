#pragma once

#include "Array.h"

class StackData : public Container
{
private:
    ArrayData data;

public:
    void push(const std::string &value);
    bool pop(std::string &value);
    bool peek(std::string &value) const;
    bool empty() const;

    std::vector<std::string> getItems() const override;
    void setItems(const std::vector<std::string> &values) override;
};
