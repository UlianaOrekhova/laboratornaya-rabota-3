#include "DoublyList.h"

DSpisok::DSpisok() : head(nullptr), tail(nullptr), count(0) {}

DSpisok::~DSpisok()
{
    clear();
}

DSpisok::Node *DSpisok::findNode(const std::string &value) const
{
    Node *current = head;
    while (current != nullptr && current->info != value)
        current = current->next;
    return current;
}

void DSpisok::pushFront(const std::string &value)
{
    Node *node = new Node{value, head, nullptr};
    if (head == nullptr)
        tail = node;
    else
        head->prev = node;
    head = node;
    count++;
}

void DSpisok::pushBack(const std::string &value)
{
    Node *node = new Node{value, nullptr, tail};
    if (tail == nullptr)
        head = node;
    else
        tail->next = node;
    tail = node;
    count++;
}

bool DSpisok::insertBefore(const std::string &target, const std::string &value)
{
    Node *current = findNode(target);
    if (current == nullptr)
        return false;

    if (current == head)
    {
        pushFront(value);
        return true;
    }

    Node *node = new Node{value, current, current->prev};
    current->prev->next = node;
    current->prev = node;
    count++;
    return true;
}

bool DSpisok::eraseValue(const std::string &value)
{
    Node *current = findNode(value);
    if (current == nullptr)
        return false;

    if (current->prev == nullptr)
        head = current->next;
    else
        current->prev->next = current->next;

    if (current->next == nullptr)
        tail = current->prev;
    else
        current->next->prev = current->prev;

    delete current;
    count--;
    return true;
}

bool DSpisok::contains(const std::string &value) const
{
    return findNode(value) != nullptr;
}

int DSpisok::length() const
{
    return count;
}

void DSpisok::clear()
{
    while (head != nullptr)
    {
        Node *next = head->next;
        delete head;
        head = next;
    }
    tail = nullptr;
    count = 0;
}

std::vector<std::string> DSpisok::getReversed() const
{
    std::vector<std::string> result;
    for (Node *current = tail; current != nullptr; current = current->prev)
        result.push_back(current->info);
    return result;
}

std::vector<std::string> DSpisok::getItems() const
{
    std::vector<std::string> result;
    for (Node *current = head; current != nullptr; current = current->next)
        result.push_back(current->info);
    return result;
}

void DSpisok::setItems(const std::vector<std::string> &values)
{
    clear();
    for (const std::string &value : values)
        pushBack(value);
}
