#pragma once

#include "Container.h"

class FullTree : public Container
{
private:
    struct Node
    {
        std::string info;
        Node *left;
        Node *right;
    };

    Node *root;

    static bool containsNode(const Node *node, const std::string &value);
    static bool isFullNode(const Node *node);
    static void clearNode(Node *node);

public:
    FullTree();
    ~FullTree() override;

    void insert(const std::string &value);
    bool remove(const std::string &value);
    bool contains(const std::string &value) const;
    bool isFull() const;
    void clear();

    std::vector<std::string> getItems() const override;
    void setItems(const std::vector<std::string> &values) override;
};
