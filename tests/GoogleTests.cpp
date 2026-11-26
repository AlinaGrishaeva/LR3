#include <gtest/gtest.h>
#include <sstream>
#include <cstdio>
#include <fstream>
#include <iostream>
#include "Buffer.h"
#include "Array.h"
#include "ForwardList.h"
#include "DoublyList.h"
#include "Queue.h"
#include "Stack.h"
#include "HashTable.h"
#include "AVLTree.h"
#include "StringSet.h"
#include "Serialization.h"
 
int demo_main();
 
TEST(ArrayTest, BasicOperations) {
    Array a; 
    EXPECT_EQ(a.length(), 0); 
    a.push("A"); 
    a.push("B");
    EXPECT_EQ(a.length(), 2); 
    std::string s; 
    EXPECT_TRUE(a.get(0,s)); 
    EXPECT_EQ(s,"A");
    EXPECT_TRUE(a.set(1,"C")); 
    EXPECT_TRUE(a.get(1,s)); 
    EXPECT_EQ(s,"C");
    EXPECT_TRUE(a.insert(1,"B")); 
    EXPECT_EQ(a.length(),3); 
    EXPECT_TRUE(a.remove(1));
    EXPECT_FALSE(a.get(-1,s)); 
    EXPECT_FALSE(a.get(8,s)); 
    EXPECT_FALSE(a.set(9,"X"));
    EXPECT_FALSE(a.insert(-1,"X")); 
    EXPECT_FALSE(a.insert(99,"X")); 
    EXPECT_FALSE(a.remove(99));
}
 
TEST(ForwardListTest, Operations) {
    ForwardList l; 
    std::string s; 
    EXPECT_FALSE(l.delHead()); 
    EXPECT_FALSE(l.delTail());
    EXPECT_FALSE(l.getHead(s)); 
    EXPECT_FALSE(l.getTail(s));
    l.pushHead("B"); 
    l.pushHead("A"); 
    l.pushTail("D");
    EXPECT_TRUE(l.find("B")); 
    EXPECT_FALSE(l.find("X")); 
    EXPECT_TRUE(l.insertBefore("D","C"));
    EXPECT_TRUE(l.insertAfter("A","AA")); 
    EXPECT_FALSE(l.insertBefore("X","Q"));
    EXPECT_TRUE(l.getHead(s)); 
    EXPECT_EQ(s,"A"); 
    EXPECT_TRUE(l.getTail(s)); 
    EXPECT_EQ(s,"D");
    EXPECT_TRUE(l.delAfter("A")); 
    EXPECT_TRUE(l.delBefore("D")); 
    EXPECT_TRUE(l.remove("B"));
    EXPECT_FALSE(l.remove("X")); 
    EXPECT_TRUE(l.delTail()); 
    EXPECT_TRUE(l.delHead()); 
    EXPECT_FALSE(l.delHead());
}
 
TEST(DoublyListTest, Operations) {
    DoublyList l; 
    std::string s; 
    EXPECT_FALSE(l.delHead()); 
    EXPECT_FALSE(l.delTail());
    EXPECT_FALSE(l.getHead(s)); 
    EXPECT_FALSE(l.getTail(s));
    l.pushHead("B"); 
    l.pushHead("A"); 
    l.pushTail("D");
    EXPECT_TRUE(l.insertBefore("D","C")); 
    EXPECT_TRUE(l.insertAfter("A","AA"));
    EXPECT_FALSE(l.insertAfter("X","Z")); 
    EXPECT_TRUE(l.find("C")); 
    EXPECT_FALSE(l.find("X"));
    EXPECT_TRUE(l.getHead(s)); 
    EXPECT_EQ(s,"A"); 
    EXPECT_TRUE(l.getTail(s)); 
    EXPECT_EQ(s,"D");
    EXPECT_TRUE(l.delAfter("A")); 
    EXPECT_TRUE(l.delBefore("D")); 
    EXPECT_TRUE(l.remove("B"));
    EXPECT_FALSE(l.remove("X")); 
    EXPECT_TRUE(l.delTail()); 
    EXPECT_TRUE(l.delHead()); 
    EXPECT_FALSE(l.delHead());
}
 
TEST(QueueTest, FIFO) {
    Queue q; 
    std::string s; 
    EXPECT_FALSE(q.get(s)); 
    EXPECT_FALSE(q.pop(s));
    q.push("A"); 
    q.push("B"); 
    EXPECT_TRUE(q.get(s)); 
    EXPECT_EQ(s,"A");
    EXPECT_TRUE(q.pop(s)); 
    EXPECT_EQ(s,"A"); 
    EXPECT_TRUE(q.pop(s)); 
    EXPECT_EQ(s,"B"); 
    EXPECT_FALSE(q.pop(s));
}
 
TEST(StackTest, LIFO) {
    Stack st; 
    std::string s; 
    EXPECT_FALSE(st.get(s)); 
    EXPECT_FALSE(st.pop(s));
    st.push("A"); 
    st.push("B"); 
    EXPECT_TRUE(st.get(s)); 
    EXPECT_EQ(s,"B");
    EXPECT_TRUE(st.pop(s)); 
    EXPECT_EQ(s,"B"); 
    EXPECT_TRUE(st.pop(s)); 
    EXPECT_EQ(s,"A"); 
    EXPECT_FALSE(st.pop(s));
}
 
TEST(HashTableTest, LinearAndDoubleHash) {
    HashTable h(11); 
    std::string value; 
    int probes=0;
    h.insertLinear("a","one",&probes); 
    EXPECT_GT(probes,0); 
    EXPECT_TRUE(h.findLinear("a",value)); 
    EXPECT_EQ(value,"one");
    EXPECT_FALSE(h.findLinear("missing",value)); 
    h.insertLinear("a","two"); 
    EXPECT_TRUE(h.findLinear("a",value)); 
    EXPECT_EQ(value,"two");
    h.insertDouble("b","three",&probes); 
    EXPECT_GT(probes,0); 
    EXPECT_TRUE(h.findDouble("b",value)); 
    EXPECT_EQ(value,"three");
    EXPECT_FALSE(h.findDouble("none",value));
}
 
TEST(AVLTreeTest, InsertFindRemoveAndPrint) {
    AVLTree t; 
    EXPECT_FALSE(t.find("A")); 
    EXPECT_TRUE(t.insert("B")); 
    EXPECT_TRUE(t.insert("A")); 
    EXPECT_TRUE(t.insert("C"));
    EXPECT_FALSE(t.insert("B")); 
    EXPECT_TRUE(t.find("A")); 
    EXPECT_FALSE(t.find("Z"));
    std::ostringstream out; 
    t.print(out); 
    EXPECT_FALSE(out.str().empty());
    t.printPreorder(out); 
    t.printPostorder(out); 
    t.show(out);
    EXPECT_TRUE(t.remove("B")); 
    EXPECT_FALSE(t.remove("Z")); 
    EXPECT_TRUE(t.find("A"));
}
 
TEST(StringSetTest, AddRemoveContains) {
    StringSet s(7); 
    EXPECT_EQ(s.size(),0); 
    s.add("A"); 
    s.add("B"); 
    s.add("A");
    EXPECT_EQ(s.size(),2); 
    EXPECT_TRUE(s.contains("A")); 
    EXPECT_FALSE(s.contains("X"));
    s.remove("A"); 
    EXPECT_FALSE(s.contains("A")); 
    EXPECT_EQ(s.size(),1); 
    s.remove("missing");
    for (int i=0;i<20;++i) 
        s.add("word"+std::to_string(i));
    EXPECT_TRUE(s.contains("word10"));
}
 
TEST(SerializationTest, ArrayRoundTrip) {
    Array a; 
    a.push("hello world"); 
    a.push("second");
    ASSERT_TRUE(Serialization::save("test_array.bin",a)); 
    Array b;
    ASSERT_TRUE(Serialization::load("test_array.bin",b)); 
    EXPECT_EQ(a.toArray(),b.toArray());
    std::remove("test_array.bin");
}
 
TEST(SerializationTest, OtherStructuresRoundTrip) {
    ForwardList f; 
    f.pushTail("x"); 
    ASSERT_TRUE(Serialization::save("f.bin",f)); 
    ForwardList f2; 
    ASSERT_TRUE(Serialization::load("f.bin",f2)); 
    EXPECT_EQ(f.toArray(),f2.toArray()); 
    std::remove("f.bin");
    
    DoublyList d; 
    d.pushTail("y"); 
    ASSERT_TRUE(Serialization::save("d.bin",d)); 
    DoublyList d2; 
    ASSERT_TRUE(Serialization::load("d.bin",d2)); 
    EXPECT_EQ(d.toArray(),d2.toArray()); 
    std::remove("d.bin");
    
    Queue q; 
    q.push("q"); 
    ASSERT_TRUE(Serialization::save("q.bin",q)); 
    Queue q2; 
    ASSERT_TRUE(Serialization::load("q.bin",q2)); 
    EXPECT_EQ(q.toArray(),q2.toArray()); 
    std::remove("q.bin");
    
    Stack st; 
    st.push("s"); 
    ASSERT_TRUE(Serialization::save("s.bin",st)); 
    Stack st2; 
    ASSERT_TRUE(Serialization::load("s.bin",st2)); 
    EXPECT_EQ(st.toArray(),st2.toArray()); 
    std::remove("s.bin");
    
    AVLTree t; 
    t.insert("t"); 
    ASSERT_TRUE(Serialization::save("t.bin",t)); 
    AVLTree t2; 
    ASSERT_TRUE(Serialization::load("t.bin",t2)); 
    EXPECT_EQ(t.toArray(),t2.toArray()); 
    std::remove("t.bin");
    
    HashTable h; 
    h.insertLinear("key","value"); 
    ASSERT_TRUE(Serialization::save("h.bin",h)); 
    HashTable h2; 
    ASSERT_TRUE(Serialization::load("h.bin",h2)); 
    std::string v; 
    EXPECT_TRUE(h2.findLinear("key",v)); 
    EXPECT_EQ(v,"value"); 
    std::remove("h.bin");
    
    StringSet set; 
    set.add("set"); 
    ASSERT_TRUE(Serialization::save("set.bin",set)); 
    StringSet set2; 
    ASSERT_TRUE(Serialization::load("set.bin",set2)); 
    EXPECT_TRUE(set2.contains("set")); 
    std::remove("set.bin");
}
 
TEST(SerializationTest, LoadingReplacesExistingData) {
    Array source;
    source.push("new");
    ASSERT_TRUE(Serialization::save("replace.bin", source));
 
    Array destination;
    destination.push("old");
    ASSERT_TRUE(Serialization::load("replace.bin", destination));
    EXPECT_EQ(destination.toArray(), source.toArray());
 
    ASSERT_TRUE(Serialization::load("replace.bin", destination));
    EXPECT_EQ(destination.toArray(), source.toArray());
    std::remove("replace.bin");
}
 
TEST(SerializationTest, HashTableSavesBothCollisionStrategies) {
    HashTable source(11);
    source.insertLinear("linear-key", "linear-value");
    source.insertDouble("double-key", "double-value");
    ASSERT_TRUE(Serialization::save("hash_both.bin", source));
 
    HashTable destination(11);
    destination.insertLinear("old", "old-value");
    destination.insertDouble("old-double", "old-value");
    ASSERT_TRUE(Serialization::load("hash_both.bin", destination));
 
    std::string value;
    EXPECT_TRUE(destination.findLinear("linear-key", value));
    EXPECT_EQ(value, "linear-value");
    EXPECT_FALSE(destination.findLinear("old", value));
    EXPECT_TRUE(destination.findDouble("double-key", value));
    EXPECT_EQ(value, "double-value");
    EXPECT_FALSE(destination.findDouble("old-double", value));
    std::remove("hash_both.bin");
}
 
TEST(SerializationTest, SupportsEmptyAndLongerTextValues) {
    Array source;
    source.push("");
    source.push("text with spaces");
    source.push("line one\nline two");
    ASSERT_TRUE(Serialization::save("text_values.bin", source));
 
    Array destination;
    ASSERT_TRUE(Serialization::load("text_values.bin", destination));
    EXPECT_EQ(destination.toArray(), source.toArray());
    std::remove("text_values.bin");
}
 
TEST(SerializationTest, RejectsWrongOrCorruptedFile) {
    Array data;
    data.push("keep");
    {
        std::ofstream file("bad_data.bin", std::ios::binary);
        file << "not a valid LR3 file";
    }
    EXPECT_FALSE(Serialization::load("bad_data.bin", data));
    EXPECT_EQ(data.toArray(), Buffer<std::string>{"keep"});
    std::remove("bad_data.bin");
}
 
TEST(ArrayTest, ClearAndBoundaryOperations) {
    Array data;
    EXPECT_FALSE(data.remove(0));
    EXPECT_FALSE(data.set(0, "x"));
    EXPECT_TRUE(data.insert(0, "first"));
    EXPECT_TRUE(data.insert(1, "last"));
    EXPECT_TRUE(data.remove(0));
    EXPECT_TRUE(data.remove(0));
    data.push("again");
    data.clear();
    EXPECT_EQ(data.length(), 0);
}
 
TEST(ForwardListTest, ClearAndBoundaryBranches) {
    ForwardList data;
    EXPECT_FALSE(data.insertBefore("missing", "x"));
    EXPECT_FALSE(data.insertAfter("missing", "x"));
    EXPECT_FALSE(data.delBefore("missing"));
    EXPECT_FALSE(data.delAfter("missing"));
    data.pushTail("one");
    EXPECT_FALSE(data.delBefore("one"));
    EXPECT_FALSE(data.delAfter("one"));
    EXPECT_TRUE(data.insertBefore("one", "zero"));
    EXPECT_TRUE(data.insertAfter("one", "two"));
    data.clear();
    std::string value;
    EXPECT_FALSE(data.getHead(value));
}
 
TEST(DoublyListTest, ClearAndBoundaryBranches) {
    DoublyList data;
    EXPECT_FALSE(data.insertBefore("missing", "x"));
    EXPECT_FALSE(data.insertAfter("missing", "x"));
    EXPECT_FALSE(data.delBefore("missing"));
    EXPECT_FALSE(data.delAfter("missing"));
    data.pushTail("middle");
    EXPECT_FALSE(data.delBefore("middle"));
    EXPECT_FALSE(data.delAfter("middle"));
    EXPECT_TRUE(data.insertBefore("middle", "head"));
    EXPECT_TRUE(data.insertAfter("middle", "tail"));
    EXPECT_TRUE(data.delHead());
    EXPECT_TRUE(data.delTail());
    data.clear();
    std::string value;
    EXPECT_FALSE(data.getHead(value));
}
 
TEST(QueueTest, ClearAndEmptyBranches) {
    Queue data;
    data.clear();
    data.push("one");
    data.push("two");
    data.clear();
    std::string value;
    EXPECT_FALSE(data.pop(value));
    EXPECT_FALSE(data.get(value));
}
 
TEST(StackTest, ClearAndEmptyBranches) {
    Stack data;
    data.clear();
    data.push("one");
    data.push("two");
    data.clear();
    std::string value;
    EXPECT_FALSE(data.pop(value));
    EXPECT_FALSE(data.get(value));
}
 
TEST(AVLTreeTest, AllRotationsAndClear) {
    const std::string orders[4][3] = {
        {"c", "b", "a"}, {"a", "b", "c"},
        {"c", "a", "b"}, {"a", "c", "b"}
    };
    for (int i = 0; i < 4; ++i) {
        AVLTree tree;
        for (int j = 0; j < 3; ++j) 
            EXPECT_TRUE(tree.insert(orders[i][j]));
        EXPECT_TRUE(tree.find("b"));
        EXPECT_TRUE(tree.remove("b"));
        EXPECT_FALSE(tree.find("b"));
        tree.clear();
        EXPECT_FALSE(tree.find("a"));
        EXPECT_FALSE(tree.remove("missing"));
    }
}
 
TEST(HashTableTest, CollisionAndClearBranches) {
    HashTable table(5);
    std::string value;
    int probes = 0;
    table.insertLinear("a", "1", &probes);
    table.insertLinear("f", "2", &probes);
    EXPECT_TRUE(table.findLinear("f", value, &probes));
    EXPECT_FALSE(table.findLinear("missing", value, &probes));
    table.insertDouble("a", "1", &probes);
    table.insertDouble("f", "2", &probes);
    EXPECT_TRUE(table.findDouble("f", value, &probes));
    EXPECT_FALSE(table.findDouble("missing", value, &probes));
    table.clear();
    EXPECT_FALSE(table.findLinear("a", value));
    EXPECT_FALSE(table.findDouble("a", value));
}
 
TEST(StringSetTest, TombstonesClearAndRehash) {
    StringSet data(5);
    data.add("a");
    data.add("f");
    data.remove("a");
    data.add("k");
    EXPECT_TRUE(data.contains("k"));
    for (int i = 0; i < 40; ++i) 
        data.add("item" + std::to_string(i));
    EXPECT_TRUE(data.contains("item39"));
    data.clear();
    EXPECT_EQ(data.size(), 0);
    EXPECT_FALSE(data.contains("f"));
}
 
TEST(SerializationTest, EmptyDataAndInvalidPath) {
    Array empty;
    ASSERT_TRUE(Serialization::save("empty.bin", empty));
    Array restored;
    restored.push("old");
    ASSERT_TRUE(Serialization::load("empty.bin", restored));
    EXPECT_EQ(restored.length(), 0);
    EXPECT_FALSE(Serialization::save("missing_directory/file.bin", empty));
    std::remove("empty.bin");
}
 
TEST(BufferTest, CopyMoveAndCapacity) {
    Buffer<std::string> first;
    EXPECT_TRUE(first.empty());
    first.reserve(3);
    first.push_back("one");
    first.push_back("two");
    Buffer<std::string> copied(first);
    EXPECT_EQ(copied, first);
    Buffer<std::string> assigned;
    assigned = copied;
    EXPECT_EQ(assigned, copied);
    Buffer<std::string> moved(std::move(assigned));
    EXPECT_EQ(moved.size(), 2u);
    EXPECT_TRUE(assigned.empty());
    Buffer<std::string> movedAgain;
    movedAgain = std::move(moved);
    EXPECT_EQ(movedAgain[0], "one");
    EXPECT_EQ(movedAgain[1], "two");
    EXPECT_TRUE(moved.empty());
    movedAgain.clear();
    EXPECT_TRUE(movedAgain.empty());
}
 
TEST(IntegrationTest, DemoProgramRunsAndCreatesBinaryFiles) {
    std::ostringstream output;
    std::streambuf* oldOutput = std::cout.rdbuf(output.rdbuf());
    const int result = demo_main();
    std::cout.rdbuf(oldOutput);
    EXPECT_EQ(result, 0);
    std::remove("array.bin");
    std::remove("forward_list.bin");
    std::remove("doubly_list.bin");
    std::remove("queue.bin");
    std::remove("stack.bin");
    std::remove("hash_table.bin");
    std::remove("avl_tree.bin");
    std::remove("string_set.bin");
}
 
TEST(ForwardListTest, AdditionalBranchCoverage) {
    ForwardList list;
    std::string value;
 
    EXPECT_FALSE(list.find("A"));
    EXPECT_FALSE(list.getHead(value));
    EXPECT_FALSE(list.getTail(value));
    EXPECT_FALSE(list.delHead());
    EXPECT_FALSE(list.delTail());
    EXPECT_FALSE(list.remove("A"));
    EXPECT_FALSE(list.insertBefore("A", "B"));
    EXPECT_FALSE(list.insertAfter("A", "B"));
    EXPECT_FALSE(list.delAfter("A"));
    EXPECT_FALSE(list.delBefore("A"));
 
    list.pushTail("A");
    list.pushTail("B");
    list.pushTail("C");
 
    EXPECT_TRUE(list.find("B"));
    EXPECT_FALSE(list.find("X"));
 
    EXPECT_TRUE(list.getHead(value));
    EXPECT_EQ(value, "A");
 
    EXPECT_TRUE(list.getTail(value));
    EXPECT_EQ(value, "C");
 
    EXPECT_TRUE(list.insertBefore("A", "Start"));
 
    EXPECT_TRUE(list.insertBefore("C", "Middle"));
 
    EXPECT_TRUE(list.insertAfter("C", "End"));
 
    EXPECT_FALSE(list.insertBefore("X", "Y"));
    EXPECT_FALSE(list.insertAfter("X", "Y"));
 
    EXPECT_TRUE(list.delAfter("C"));
    EXPECT_FALSE(list.delAfter("End"));
 
    EXPECT_TRUE(list.delBefore("C"));
    EXPECT_FALSE(list.delBefore("X"));
 
    EXPECT_TRUE(list.remove("Start"));
    EXPECT_TRUE(list.remove("B"));
    EXPECT_FALSE(list.remove("X"));
 
    EXPECT_TRUE(list.delTail());
    EXPECT_TRUE(list.delHead());
 
    ForwardList single;
    single.pushHead("Only");
    EXPECT_TRUE(single.delTail());
    EXPECT_FALSE(single.delTail());
 
    ForwardList multiple;
    multiple.pushHead("One");
    multiple.pushHead("Two");
    EXPECT_TRUE(multiple.delTail());
}
 
TEST(DoublyListTest, AdditionalBranchCoverage) {
    DoublyList list;
    std::string value;
 
    EXPECT_FALSE(list.find("A"));
    EXPECT_FALSE(list.getHead(value));
    EXPECT_FALSE(list.getTail(value));
    EXPECT_FALSE(list.delHead());
    EXPECT_FALSE(list.delTail());
    EXPECT_FALSE(list.remove("A"));
    EXPECT_FALSE(list.insertBefore("A", "B"));
    EXPECT_FALSE(list.insertAfter("A", "B"));
    EXPECT_FALSE(list.delBefore("A"));
    EXPECT_FALSE(list.delAfter("A"));
 
    list.pushHead("B");
    list.pushHead("A");
    list.pushTail("D");
    list.pushTail("E");
 
    EXPECT_TRUE(list.find("B"));
    EXPECT_FALSE(list.find("X"));
 
    EXPECT_TRUE(list.getHead(value));
    EXPECT_EQ(value, "A");
 
    EXPECT_TRUE(list.getTail(value));
    EXPECT_EQ(value, "E");
 
    EXPECT_TRUE(list.insertBefore("A", "Start"));
    EXPECT_TRUE(list.insertBefore("D", "C"));
    EXPECT_FALSE(list.insertBefore("X", "Y"));
 
    EXPECT_TRUE(list.insertAfter("E", "End"));
    EXPECT_TRUE(list.insertAfter("B", "Between"));
    EXPECT_FALSE(list.insertAfter("X", "Y"));
 
    EXPECT_TRUE(list.delBefore("D"));
    EXPECT_FALSE(list.delBefore("Start"));
    EXPECT_FALSE(list.delBefore("X"));
 
    EXPECT_TRUE(list.delAfter("B"));
    EXPECT_FALSE(list.delAfter("End"));
    EXPECT_FALSE(list.delAfter("X"));
 
    EXPECT_TRUE(list.remove("D"));
    EXPECT_TRUE(list.remove("Start"));
    EXPECT_TRUE(list.remove("End"));
    EXPECT_FALSE(list.remove("X"));
 
    std::ostringstream reverseOutput;
    list.printReverse(reverseOutput);
    EXPECT_FALSE(reverseOutput.str().empty());
 
    std::ostringstream output;
    list.print(output);
    EXPECT_FALSE(output.str().empty());
 
    EXPECT_TRUE(list.delHead());
    EXPECT_TRUE(list.delTail());
 
    list.clear();
 
    EXPECT_FALSE(list.getHead(value));
    EXPECT_FALSE(list.getTail(value));
 
    list.clear();
 
    DoublyList single;
    single.pushHead("Only");
 
    EXPECT_TRUE(single.delHead());
    EXPECT_FALSE(single.delHead());
 
    single.pushTail("Only");
    EXPECT_TRUE(single.delTail());
    EXPECT_FALSE(single.delTail());
 
    single.pushHead("One");
    EXPECT_TRUE(single.remove("One"));
    EXPECT_FALSE(single.remove("One"));
 
    DoublyList twoElements;
    twoElements.pushHead("A");
    twoElements.pushTail("B");
 
    EXPECT_TRUE(twoElements.delAfter("A"));
    EXPECT_FALSE(twoElements.delAfter("A"));
 
    twoElements.pushTail("B");
    EXPECT_TRUE(twoElements.delBefore("B"));
    EXPECT_FALSE(twoElements.delBefore("B"));
 
    twoElements.pushTail("D");
    twoElements.clear();
}
 
