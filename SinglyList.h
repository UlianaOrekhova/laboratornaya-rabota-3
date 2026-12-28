#pragma once

#include "Container.h"

class SSpisok : public Container
{
private:
    struct Node
    {
        std::string info;
        Node *next;
    };

    Node *head;
    Node *tail;
    int count;

public:
    SSpisok();
    ~SSpisok() override;

    void pushFront(const std::string &value);
    void pushBack(const std::string &value);
    bool insertAfter(const std::string &target, const std::string &value);
    bool eraseValue(const std::string &value);
    bool contains(const std::string &value) const;
    int length() const;
    void clear();

    std::vector<std::string> getItems() const override;
    void setItems(const std::vector<std::string> &values) override;
};
