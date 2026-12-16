#include "FullTree.h"

#include <algorithm>

FullTree::FullTree() : root(nullptr) {}

FullTree::~FullTree()
{
    clear();
}

void FullTree::insert(const std::string &value)
{
    Node *node = new Node{value, nullptr, nullptr};
    if (root == nullptr)
    {
        root = node;
        return;
    }

    std::vector<Node *> nodes = {root};
    for (std::size_t i = 0;; i++)
    {
        Node *current = nodes[i];
        if (current->left == nullptr)
        {
            current->left = node;
            return;
        }
        if (current->right == nullptr)
        {
            current->right = node;
            return;
        }
        nodes.push_back(current->left);
        nodes.push_back(current->right);
    }
}

bool FullTree::remove(const std::string &value)
{
    std::vector<std::string> values = getItems();
    auto found = std::find(values.begin(), values.end(), value);
    if (found == values.end())
        return false;

    values.erase(found);
    setItems(values);
    return true;
}

bool FullTree::containsNode(const Node *node, const std::string &value)
{
    if (node == nullptr)
        return false;
    return node->info == value || containsNode(node->left, value) ||
           containsNode(node->right, value);
}

bool FullTree::contains(const std::string &value) const
{
    return containsNode(root, value);
}

bool FullTree::isFullNode(const Node *node)
{
    if (node == nullptr)
        return true;
    if ((node->left == nullptr) != (node->right == nullptr))
        return false;
    return isFullNode(node->left) && isFullNode(node->right);
}

bool FullTree::isFull() const
{
    return isFullNode(root);
}

void FullTree::clearNode(Node *node)
{
    if (node == nullptr)
        return;
    clearNode(node->left);
    clearNode(node->right);
    delete node;
}

void FullTree::clear()
{
    clearNode(root);
    root = nullptr;
}

std::vector<std::string> FullTree::getItems() const
{
    std::vector<const Node *> nodes;
    if (root != nullptr)
        nodes.push_back(root);

    std::vector<std::string> result;
    for (std::size_t i = 0; i < nodes.size(); i++)
    {
        const Node *current = nodes[i];
        result.push_back(current->info);
        if (current->left != nullptr)
            nodes.push_back(current->left);
        if (current->right != nullptr)
            nodes.push_back(current->right);
    }
    return result;
}

void FullTree::setItems(const std::vector<std::string> &values)
{
    clear();
    for (const std::string &value : values)
        insert(value);
}
