//
// Created by ikram on 07/02/2026.
//
#include <gtest/gtest.h>
#include "Note.h"

TEST(NoteTest, Creation) {
    Note n("Titolo", "Testo", "Scuola");
    EXPECT_EQ(n.title(), "Titolo");
    EXPECT_EQ(n.text(), "Testo");
    EXPECT_EQ(n.collectionName(), "Scuola");
    EXPECT_FALSE(n.locked());
    EXPECT_FALSE(n.important());
}

TEST(NoteTest, LockBlocksEdit) {
    Note n("Titolo", "Testo", "Scuola");

    n.lock();
    EXPECT_FALSE(n.setText("Nuovo"));
    EXPECT_FALSE(n.setTitle("NuovoTitolo"));
    EXPECT_EQ(n.text(), "Testo");
    EXPECT_EQ(n.title(), "Titolo");

    n.unlock();
    EXPECT_TRUE(n.setText("Aggiornato"));
    EXPECT_EQ(n.text(), "Aggiornato");
}
