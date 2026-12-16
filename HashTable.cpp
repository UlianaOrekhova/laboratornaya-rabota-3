#include "HashTable.h"

HashTable::HashTable() : buckets{}, count(0) {}

HashTable::~HashTable()
{
    clear();
}

int HashTable::getIndex(const std::string &key)
{
    unsigned int hash = 0;
    for (char symbol : key)
        hash = hash * 31 + static_cast<unsigned char>(symbol);
    return static_cast<int>(hash % TABLE_SIZE);
}

HashTable::Node *HashTable::findNode(const std::string &key) const
{
    Node *current = buckets[getIndex(key)];
    while (current != nullptr && current->key != key)
        current = current->next;
    return current;
}

void HashTable::put(const std::string &key, const std::string &value)
{
    Node *node = findNode(key);
    if (node != nullptr)
    {
        node->value = value;
        return;
    }

    int index = getIndex(key);
    buckets[index] = new Node{key, value, buckets[index]};
    count++;
}

bool HashTable::get(const std::string &key, std::string &value) const
{
    Node *node = findNode(key);
    if (node == nullptr)
        return false;

    value = node->value;
    return true;
}

bool HashTable::remove(const std::string &key)
{
    int index = getIndex(key);
    Node *current = buckets[index];
    Node *previous = nullptr;

    while (current != nullptr && current->key != key)
    {
        previous = current;
        current = current->next;
    }

    if (current == nullptr)
        return false;

    if (previous == nullptr)
        buckets[index] = current->next;
    else
        previous->next = current->next;

    delete current;
    count--;
    return true;
}

int HashTable::length() const
{
    return count;
}

void HashTable::clear()
{
    for (Node *&bucket : buckets)
    {
        while (bucket != nullptr)
        {
            Node *next = bucket->next;
            delete bucket;
            bucket = next;
        }
    }
    count = 0;
}

std::vector<std::string> HashTable::getItems() const
{
    std::vector<std::string> result;
    for (Node *bucket : buckets)
    {
        for (Node *current = bucket; current != nullptr; current = current->next)
        {
            result.push_back(current->key);
            result.push_back(current->value);
        }
    }
    return result;
}

void HashTable::setItems(const std::vector<std::string> &values)
{
    clear();
    for (std::size_t i = 0; i + 1 < values.size(); i += 2)
        put(values[i], values[i + 1]);
}
