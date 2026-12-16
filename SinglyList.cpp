#include "SinglyList.h"

SSpisok::SSpisok() : head(nullptr), tail(nullptr), count(0) {}

SSpisok::~SSpisok()
{
    clear();
}

void SSpisok::pushFront(const std::string &value)
{
    head = new Node{value, head};
    if (tail == nullptr)
        tail = head;
    count++;
}

void SSpisok::pushBack(const std::string &value)
{
    Node *node = new Node{value, nullptr};
    if (tail == nullptr)
        head = node;
    else
        tail->next = node;
    tail = node;
    count++;
}

bool SSpisok::insertAfter(const std::string &target, const std::string &value)
{
    Node *current = head;
    while (current != nullptr && current->info != target)
        current = current->next;

    if (current == nullptr)
        return false;

    current->next = new Node{value, current->next};
    if (current == tail)
        tail = current->next;
    count++;
    return true;
}

bool SSpisok::eraseValue(const std::string &value)
{
    Node *current = head;
    Node *previous = nullptr;
    while (current != nullptr && current->info != value)
    {
        previous = current;
        current = current->next;
    }

    if (current == nullptr)
        return false;

    if (previous == nullptr)
        head = current->next;
    else
        previous->next = current->next;

    if (current == tail)
        tail = previous;

    delete current;
    count--;
    return true;
}

bool SSpisok::contains(const std::string &value) const
{
    for (Node *current = head; current != nullptr; current = current->next)
        if (current->info == value)
            return true;
    return false;
}

int SSpisok::length() const
{
    return count;
}

void SSpisok::clear()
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

std::vector<std::string> SSpisok::getItems() const
{
    std::vector<std::string> result;
    for (Node *current = head; current != nullptr; current = current->next)
        result.push_back(current->info);
    return result;
}

void SSpisok::setItems(const std::vector<std::string> &values)
{
    clear();
    for (const std::string &value : values)
        pushBack(value);
}
