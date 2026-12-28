#pragma once

#include "Container.h"

class DSpisok : public Container
{
private:
    struct Node
    {
        std::string info;
        Node *next;
        Node *prev;
    };

    Node *head;
    Node *tail;
    int count;

    Node *findNode(const std::string &value) const;

public:
    DSpisok();
    ~DSpisok() override;

    void pushFront(const std::string &value);
    void pushBack(const std::string &value);
    bool insertBefore(const std::string &target, const std::string &value);
    bool eraseValue(const std::string &value);
    bool contains(const std::string &value) const;
    int length() const;
    void clear();
    std::vector<std::string> getReversed() const;

    std::vector<std::string> getItems() const override;
    void setItems(const std::vector<std::string> &values) override;
};
