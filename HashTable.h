#pragma once

#include "Container.h"

class HashTable : public Container
{
private:
    struct Node
    {
        std::string key;
        std::string value;
        Node *next;
    };

    static const int TABLE_SIZE = 101;
    Node *buckets[TABLE_SIZE];
    int count;

    static int getIndex(const std::string &key);
    Node *findNode(const std::string &key) const;

public:
    HashTable();
    ~HashTable() override;

    void put(const std::string &key, const std::string &value);
    bool get(const std::string &key, std::string &value) const;
    bool remove(const std::string &key);
    int length() const;
    void clear();

    std::vector<std::string> getItems() const override;
    void setItems(const std::vector<std::string> &values) override;
};
