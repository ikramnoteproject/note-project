//
// Created by ikram on 07/02/2026.
//
#include <gtest/gtest.h>
#include "Collection.h"

TEST(CollectionTest, CreationAndAdd) {
    Collection c("Perso");
    EXPECT_EQ(c.name(), "Perso");
    EXPECT_EQ(c.count(), 0);

    auto n1 = std::make_shared<Note>("T1", "X1", "Perso");
    auto n2 = std::make_shared<Note>("T2", "X2", "Perso");

    EXPECT_TRUE(c.add(n1));
    EXPECT_TRUE(c.add(n2));
    EXPECT_EQ(c.count(), 2);

    auto f = c.findByTitle("T1");
    ASSERT_TRUE(f != nullptr);
    EXPECT_EQ(f->title(), "T1");
}

TEST(CollectionTest, RemoveRespectsLock) {
    Collection c("Test");
    auto n = std::make_shared<Note>("A", "B", "Test");
    c.add(n);

    n->lock();
    EXPECT_FALSE(c.removeByTitle("A"));
    EXPECT_EQ(c.count(), 1);

    n->unlock();
    EXPECT_TRUE(c.removeByTitle("A"));
    EXPECT_EQ(c.count(), 0);
}

TEST(CollectionTest, ObserverCount) {
    Collection c("C1");
    CollectionCounter counter;
    c.addObserver(&counter);

    EXPECT_EQ(counter.getCount("C1"), 0);

    auto n = std::make_shared<Note>("T", "X", "C1");
    c.add(n);
    EXPECT_EQ(counter.getCount("C1"), 1);

    c.removeByTitle("T");
    EXPECT_EQ(counter.getCount("C1"), 0);
}
