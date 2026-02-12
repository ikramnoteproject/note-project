#ifndef NOTEMANAGER_H
#define NOTEMANAGER_H

#include <string>
#include <memory>
#include <unordered_map>
#include "Collection.h"

class NoteManager {
private:
    std::unordered_map<std::string, std::unique_ptr<Collection>> collections_;
    std::unique_ptr<Collection> important_;
    CollectionCounter counter_;

public:
    NoteManager();

    Collection& getOrCreateCollection(const std::string& name);
    Collection& importantCollection();
    CollectionCounter& counter();

    std::shared_ptr<Note> createNote(const std::string& title, const std::string& text, const std::string& collectionName);

    bool deleteNote(const std::string& collectionName, const std::string& title);
    bool setImportant(const std::string& collectionName, const std::string& title, bool value);

    std::shared_ptr<Note> find(const std::string& collectionName, const std::string& title) const;
};

#endif
