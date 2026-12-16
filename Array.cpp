#include "Array.h"

ArrayData::ArrayData() : items(new std::string[10]), count(0), capacity(10) {}

ArrayData::~ArrayData()
{
    delete[] items;
}

void ArrayData::grow()
{
    capacity *= 2;
    std::string *newItems = new std::string[capacity];
    for (int i = 0; i < count; i++)
        newItems[i] = items[i];

    delete[] items;
    items = newItems;
}

void ArrayData::pushBack(const std::string &value)
{
    insertAt(count, value);
}

bool ArrayData::insertAt(int index, const std::string &value)
{
    if (index < 0 || index > count)
        return false;

    if (count == capacity)
        grow();

    for (int i = count; i > index; i--)
        items[i] = items[i - 1];

    items[index] = value;
    count++;
    return true;
}

bool ArrayData::getAt(int index, std::string &value) const
{
    if (index < 0 || index >= count)
        return false;

    value = items[index];
    return true;
}

bool ArrayData::setAt(int index, const std::string &value)
{
    if (index < 0 || index >= count)
        return false;

    items[index] = value;
    return true;
}

bool ArrayData::eraseAt(int index)
{
    if (index < 0 || index >= count)
        return false;

    for (int i = index; i < count - 1; i++)
        items[i] = items[i + 1];

    count--;
    return true;
}

int ArrayData::length() const
{
    return count;
}

void ArrayData::clear()
{
    count = 0;
}

std::vector<std::string> ArrayData::getItems() const
{
    return std::vector<std::string>(items, items + count);
}

void ArrayData::setItems(const std::vector<std::string> &values)
{
    clear();
    for (const std::string &value : values)
        pushBack(value);
}
