#include <iostream>
#include <limits>
#include <memory>
#include "NoteManager.h"

static void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

static int readInt(const std::string& prompt, int minV, int maxV) {
    while (true) {
        std::cout << prompt;
        int v;
        if (std::cin >> v && v >= minV && v <= maxV) {
            clearInput();
            return v;
        }
        clearInput();
        std::cout << "Invalid input.\n";
    }
}

static std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string s;
    std::getline(std::cin, s);
    return s;
}

static void printNote(const std::shared_ptr<Note>& n) {
    if (!n) return;
    std::cout << "Title: " << n->title() << "\n";
    std::cout << "Text: " << n->text() << "\n";
    std::cout << "Collection: " << n->collectionName() << "\n";
    std::cout << "Locked: " << (n->locked() ? "yes" : "no") << "\n";
    std::cout << "Important: " << (n->important() ? "yes" : "no") << "\n";
}

static void menu() {
    std::cout << "\n--- NOTES ---\n";
    std::cout << "1) Create note\n";
    std::cout << "2) Edit note text\n";
    std::cout << "3) Lock/Unlock note\n";
    std::cout << "4) Delete note\n";
    std::cout << "5) Mark/Unmark important\n";
    std::cout << "6) Show collection count\n";
    std::cout << "7) Show a note\n";
    std::cout << "0) Exit\n";
}

int main() {
    NoteManager manager;

    while (true) {
        menu();
        int ch = readInt("Choice: ", 0, 7);

        if (ch == 0) break;

        if (ch == 1) {
            std::string col = readLine("Collection name: ");
            std::string title = readLine("Title: ");
            std::string text = readLine("Text: ");
            manager.createNote(title, text, col);
            std::cout << "Created.\n";
        }

        if (ch == 2) {
            std::string col = readLine("Collection name: ");
            std::string title = readLine("Title: ");
            auto n = manager.find(col, title);
            if (!n) std::cout << "Not found.\n";
            else {
                std::string text = readLine("New text: ");
                if (!n->setText(text)) std::cout << "Blocked (locked).\n";
                else std::cout << "Updated.\n";
            }
        }

        if (ch == 3) {
            std::string col = readLine("Collection name: ");
            std::string title = readLine("Title: ");
            auto n = manager.find(col, title);
            if (!n) std::cout << "Not found.\n";
            else {
                if (n->locked()) {
                    n->unlock();
                    std::cout << "Unlocked.\n";
                } else {
                    n->lock();
                    std::cout << "Locked.\n";
                }
            }
        }

        if (ch == 4) {
            std::string col = readLine("Collection name: ");
            std::string title = readLine("Title: ");
            if (!manager.deleteNote(col, title)) std::cout << "Cannot delete (not found or locked).\n";
            else std::cout << "Deleted.\n";
        }

        if (ch == 5) {
            std::string col = readLine("Collection name: ");
            std::string title = readLine("Title: ");
            auto n = manager.find(col, title);
            if (!n) std::cout << "Not found.\n";
            else {
                bool want = !n->important();
                if (!manager.setImportant(col, title, want)) std::cout << "Blocked (locked).\n";
                else std::cout << (want ? "Marked important.\n" : "Unmarked important.\n");
            }
        }

        if (ch == 6) {
            std::string col = readLine("Collection name (or Important): ");
            std::cout << "Count: " << manager.counter().getCount(col) << "\n";
        }

        if (ch == 7) {
            std::string col = readLine("Collection name: ");
            std::string title = readLine("Title: ");
            auto n = manager.find(col, title);
            if (!n) std::cout << "Not found.\n";
            else printNote(n);
        }
    }

    return 0;
}
