#include <iostream>

#include "Array.h"
#include "DoublyList.h"
#include "FullTree.h"
#include "HashTable.h"
#include "Queue.h"
#include "SinglyList.h"
#include "Stack.h"

static void show(const std::string &name, const Container &container)
{
    std::cout << name << ": ";
    container.print(std::cout);
}

int main()
{
    ArrayData array;
    array.pushBack("10");
    array.pushBack("30");
    array.insertAt(1, "20");

    SSpisok singly;
    singly.pushBack("b");
    singly.pushFront("a");
    singly.insertAfter("b", "c");

    DSpisok doubly;
    doubly.pushBack("3");
    doubly.pushBack("7");
    doubly.insertBefore("7", "5");

    QueueData queue;
    queue.push("first");
    queue.push("second");

    StackData stack;
    stack.push("1");
    stack.push("2");

    HashTable table;
    table.put("name", "Ivan");
    table.put("group", "SIB");

    FullTree tree;
    tree.insert("8");
    tree.insert("4");
    tree.insert("12");

    show("Array", array);
    show("Singly list", singly);
    show("Doubly list", doubly);
    show("Queue", queue);
    show("Stack", stack);
    show("Hash table", table);
    show("Tree", tree);
    std::cout << "Tree is full: " << (tree.isFull() ? "TRUE" : "FALSE") << "\n";

    array.saveText("array.txt");
    tree.saveBinary("tree.bin");

    ArrayData loadedArray;
    FullTree loadedTree;
    if (loadedArray.loadText("array.txt"))
        show("Loaded array", loadedArray);
    if (loadedTree.loadBinary("tree.bin"))
        show("Loaded tree", loadedTree);

    return 0;
}
