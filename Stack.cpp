#include "Stack.h"

void StackData::push(const std::string &value)
{
    data.pushBack(value);
}

bool StackData::pop(std::string &value)
{
    if (!peek(value))
        return false;
    return data.eraseAt(data.length() - 1);
}

bool StackData::peek(std::string &value) const
{
    return data.getAt(data.length() - 1, value);
}

bool StackData::empty() const
{
    return data.length() == 0;
}

std::vector<std::string> StackData::getItems() const
{
    return data.getItems();
}

void StackData::setItems(const std::vector<std::string> &values)
{
    data.setItems(values);
}
