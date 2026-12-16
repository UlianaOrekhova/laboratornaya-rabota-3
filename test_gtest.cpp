#include <gtest/gtest.h>

#include <fstream>

#include "DoublyList.h"
#include "SinglyList.h"

using Strings = std::vector<std::string>;

TEST(SinglyListTest, InsertAndErase)
{
    SSpisok list;
    list.pushBack("b");
    list.pushFront("a");
    EXPECT_TRUE(list.insertAfter("b", "d"));
    EXPECT_TRUE(list.insertAfter("b", "c"));
    EXPECT_FALSE(list.insertAfter("zz", "x"));
    EXPECT_EQ(list.getItems(), (Strings{"a", "b", "c", "d"}));

    EXPECT_TRUE(list.eraseValue("a"));
    EXPECT_TRUE(list.eraseValue("c"));
    EXPECT_TRUE(list.eraseValue("d"));
    EXPECT_FALSE(list.eraseValue("zz"));
    list.pushBack("e");
    EXPECT_EQ(list.getItems(), (Strings{"b", "e"}));
    EXPECT_TRUE(list.contains("e"));
    EXPECT_FALSE(list.contains("a"));
    EXPECT_EQ(list.length(), 2);
}

TEST(SinglyListTest, FrontIntoEmpty)
{
    SSpisok list;
    list.pushFront("a");
    list.pushBack("b");
    EXPECT_EQ(list.getItems(), (Strings{"a", "b"}));
}

TEST(DoublyListTest, InsertAndErase)
{
    DSpisok list;
    list.pushFront("b");
    list.pushBack("d");
    EXPECT_TRUE(list.insertBefore("b", "a"));
    EXPECT_TRUE(list.insertBefore("d", "c"));
    EXPECT_FALSE(list.insertBefore("zz", "x"));
    EXPECT_EQ(list.getItems(), (Strings{"a", "b", "c", "d"}));
    EXPECT_EQ(list.getReversed(), (Strings{"d", "c", "b", "a"}));

    EXPECT_TRUE(list.eraseValue("a"));
    EXPECT_TRUE(list.eraseValue("d"));
    EXPECT_FALSE(list.eraseValue("zz"));
    EXPECT_TRUE(list.contains("b"));
    EXPECT_EQ(list.length(), 2);
}

TEST(DoublyListTest, SaveAndLoad)
{
    DSpisok list;
    list.pushBack("one");
    list.pushBack("");
    ASSERT_TRUE(list.saveText("list.txt"));
    ASSERT_TRUE(list.saveBinary("list.bin"));

    DSpisok fromText;
    SSpisok fromBinary;
    ASSERT_TRUE(fromText.loadText("list.txt"));
    ASSERT_TRUE(fromBinary.loadBinary("list.bin"));
    EXPECT_EQ(fromText.getItems(), list.getItems());
    EXPECT_EQ(fromBinary.getItems(), list.getItems());
}

TEST(SerializationTest, BadFiles)
{
    SSpisok list;
    list.pushBack("keep");

    EXPECT_FALSE(list.loadText("no_such_file"));
    EXPECT_FALSE(list.loadBinary("no_such_file"));
    EXPECT_FALSE(list.saveText("no_dir/file"));
    EXPECT_FALSE(list.saveBinary("no_dir/file"));

    std::ofstream("bad.txt") << "5\nonly one\n";
    EXPECT_FALSE(list.loadText("bad.txt"));

    std::ofstream bad("bad.bin", std::ios::binary);
    int count = 1;
    int length = -5;
    bad.write(reinterpret_cast<char *>(&count), sizeof(count));
    bad.write(reinterpret_cast<char *>(&length), sizeof(length));
    bad.close();
    EXPECT_FALSE(list.loadBinary("bad.bin"));

    std::ofstream cut("cut.bin", std::ios::binary);
    length = 10;
    cut.write(reinterpret_cast<char *>(&count), sizeof(count));
    cut.write(reinterpret_cast<char *>(&length), sizeof(length));
    cut << "abc";
    cut.close();
    EXPECT_FALSE(list.loadBinary("cut.bin"));

    EXPECT_EQ(list.getItems(), (Strings{"keep"}));
}
