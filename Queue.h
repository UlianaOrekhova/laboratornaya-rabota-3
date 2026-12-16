#pragma once

#include "Container.h"

class QueueData : public Container
{
private:
    struct Node
    {
        std::string info;
        Node *next;
    };

    Node *head;
    Node *tail;

public:
    QueueData();
    ~QueueData() override;

    void push(const std::string &value);
    bool pop(std::string &value);
    bool peek(std::string &value) const;
    bool empty() const;
    void clear();

    std::vector<std::string> getItems() const override;
    void setItems(const std::vector<std::string> &values) override;
};
