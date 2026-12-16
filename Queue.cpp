#include "Queue.h"

QueueData::QueueData() : head(nullptr), tail(nullptr) {}

QueueData::~QueueData()
{
    clear();
}

void QueueData::push(const std::string &value)
{
    Node *node = new Node{value, nullptr};
    if (tail == nullptr)
        head = node;
    else
        tail->next = node;
    tail = node;
}

bool QueueData::pop(std::string &value)
{
    if (head == nullptr)
        return false;

    Node *current = head;
    value = current->info;
    head = head->next;
    if (head == nullptr)
        tail = nullptr;

    delete current;
    return true;
}

bool QueueData::peek(std::string &value) const
{
    if (head == nullptr)
        return false;

    value = head->info;
    return true;
}

bool QueueData::empty() const
{
    return head == nullptr;
}

void QueueData::clear()
{
    std::string value;
    while (pop(value))
    {
    }
}

std::vector<std::string> QueueData::getItems() const
{
    std::vector<std::string> result;
    for (Node *current = head; current != nullptr; current = current->next)
        result.push_back(current->info);
    return result;
}

void QueueData::setItems(const std::vector<std::string> &values)
{
    clear();
    for (const std::string &value : values)
        push(value);
}
