#include <catch2/catch_test_macros.hpp>

#include <sstream>

#include "FullTree.h"
#include "HashTable.h"

TEST_CASE("Hash table operations")
{
    HashTable table;
    std::string value;

    table.put("a", "1");
    table.put("a", "2");
    REQUIRE(table.length() == 1);
    REQUIRE(table.get("a", value));
    REQUIRE(value == "2");
    REQUIRE_FALSE(table.get("b", value));
    REQUIRE(table.remove("a"));
    REQUIRE_FALSE(table.remove("a"));
}

TEST_CASE("Hash table collisions and serialization")
{
    HashTable table;
    for (int i = 0; i < 500; i++)
        table.put("key" + std::to_string(i), std::to_string(i));

    REQUIRE(table.saveBinary("table.bin"));
    HashTable loaded;
    REQUIRE(loaded.loadBinary("table.bin"));
    REQUIRE(loaded.length() == 500);

    std::string value;
    for (int i = 0; i < 500; i++)
    {
        REQUIRE(loaded.get("key" + std::to_string(i), value));
        REQUIRE(value == std::to_string(i));
        REQUIRE(loaded.remove("key" + std::to_string(i)));
    }
    REQUIRE(loaded.length() == 0);
}

TEST_CASE("Full binary tree")
{
    FullTree tree;
    REQUIRE(tree.isFull());
    REQUIRE_FALSE(tree.contains("1"));

    tree.insert("1");
    tree.insert("2");
    REQUIRE_FALSE(tree.isFull());
    tree.insert("3");
    REQUIRE(tree.isFull());
    tree.insert("4");
    tree.insert("5");
    REQUIRE(tree.isFull());
    REQUIRE(tree.contains("5"));

    REQUIRE(tree.remove("2"));
    REQUIRE_FALSE(tree.remove("100"));
    REQUIRE_FALSE(tree.contains("2"));

    std::ostringstream out;
    tree.print(out);
    REQUIRE(out.str() == "1 3 4 5 \n");

    REQUIRE(tree.saveText("tree.txt"));
    FullTree loaded;
    REQUIRE(loaded.loadText("tree.txt"));
    REQUIRE(loaded.getItems() == tree.getItems());
}
