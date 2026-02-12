//
// Created by ikram on 07/02/2026.
//
#include <gtest/gtest.h>
#include "NoteManager.h"

TEST(NoteManagerTest, CreateAndFind) {
    NoteManager m;
    m.createNote("Titolo", "Testo", "Scuola");

    auto n = m.find("Scuola", "Titolo");
    ASSERT_TRUE(n != nullptr);
    EXPECT_EQ(n->text(), "Testo");

    EXPECT_EQ(m.counter().getCount("Scuola"), 1);
}

TEST(NoteManagerTest, ImportantCollection) {
    NoteManager m;
    m.createNote("N1", "X", "Work");

    EXPECT_EQ(m.counter().getCount("Important"), 0);

    EXPECT_TRUE(m.setImportant("Work", "N1", true));
    EXPECT_EQ(m.counter().getCount("Important"), 1);

    EXPECT_TRUE(m.setImportant("Work", "N1", false));
    EXPECT_EQ(m.counter().getCount("Important"), 0);
}

TEST(NoteManagerTest, DeleteLocked) {
    NoteManager m;
    auto n = m.createNote("A", "B", "C");

    n->lock();
    EXPECT_FALSE(m.deleteNote("C", "A"));
    EXPECT_EQ(m.counter().getCount("C"), 1);

    n->unlock();
    EXPECT_TRUE(m.deleteNote("C", "A"));
    EXPECT_EQ(m.counter().getCount("C"), 0);
}
