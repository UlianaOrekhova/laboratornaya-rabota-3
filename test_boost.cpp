#define BOOST_TEST_MODULE LinearStructures
#include <boost/test/included/unit_test.hpp>

#include "Array.h"
#include "Queue.h"
#include "Stack.h"

BOOST_AUTO_TEST_CASE(ArrayOperations)
{
    ArrayData array;
    std::string value;

    BOOST_TEST(array.insertAt(0, "a"));
    array.pushBack("c");
    BOOST_TEST(array.insertAt(1, "b"));
    BOOST_TEST(!array.insertAt(-1, "x"));
    BOOST_TEST(!array.insertAt(10, "x"));

    BOOST_TEST(array.getAt(1, value));
    BOOST_TEST(value == "b");
    BOOST_TEST(!array.getAt(3, value));

    BOOST_TEST(array.setAt(0, "z"));
    BOOST_TEST(!array.setAt(3, "z"));
    BOOST_TEST(array.eraseAt(0));
    BOOST_TEST(!array.eraseAt(5));
    BOOST_TEST(array.length() == 2);
}

BOOST_AUTO_TEST_CASE(ArrayGrows)
{
    ArrayData array;
    for (int i = 0; i < 100; i++)
        array.pushBack(std::to_string(i));

    std::string value;
    BOOST_TEST(array.length() == 100);
    BOOST_TEST(array.getAt(99, value));
    BOOST_TEST(value == "99");
}

BOOST_AUTO_TEST_CASE(StackOrder)
{
    StackData stack;
    std::string value;
    BOOST_TEST(stack.empty());
    BOOST_TEST(!stack.pop(value));
    BOOST_TEST(!stack.peek(value));

    stack.push("1");
    stack.push("2");
    BOOST_TEST(stack.pop(value));
    BOOST_TEST(value == "2");
    BOOST_TEST(stack.peek(value));
    BOOST_TEST(value == "1");
}

BOOST_AUTO_TEST_CASE(QueueOrder)
{
    QueueData queue;
    std::string value;
    BOOST_TEST(queue.empty());
    BOOST_TEST(!queue.pop(value));
    BOOST_TEST(!queue.peek(value));

    queue.push("1");
    queue.push("2");
    BOOST_TEST(queue.peek(value));
    BOOST_TEST(value == "1");
    BOOST_TEST(queue.pop(value));
    BOOST_TEST(queue.pop(value));
    BOOST_TEST(value == "2");
    BOOST_TEST(queue.empty());
}

BOOST_AUTO_TEST_CASE(Serialization)
{
    StackData stack;
    stack.push("x");
    stack.push("hello world");
    BOOST_TEST(stack.saveText("stack.txt"));
    BOOST_TEST(stack.saveBinary("stack.bin"));

    StackData fromText;
    QueueData fromBinary;
    BOOST_TEST(fromText.loadText("stack.txt"));
    BOOST_TEST(fromBinary.loadBinary("stack.bin"));
    BOOST_TEST(fromText.getItems() == stack.getItems(), boost::test_tools::per_element());
    BOOST_TEST(fromBinary.getItems() == stack.getItems(), boost::test_tools::per_element());
}
