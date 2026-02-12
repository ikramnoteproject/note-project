#include "NoteManager.h"

NoteManager::NoteManager()
    : collections_(),
      important_(std::make_unique<Collection>("Important")),
      counter_() {
    important_->addObserver(&counter_);
}

Collection& NoteManager::getOrCreateCollection(const std::string& name) {
    auto it = collections_.find(name);
    if (it != collections_.end()) return *it->second;

    auto c = std::make_unique<Collection>(name);
    c->addObserver(&counter_);
    Collection* ptr = c.get();
    collections_[name] = std::move(c);
    return *ptr;
}

Collection& NoteManager::importantCollection() {
    return *important_;
}

CollectionCounter& NoteManager::counter() {
    return counter_;
}

std::shared_ptr<Note> NoteManager::createNote(const std::string& title, const std::string& text, const std::string& collectionName) {
    auto n = std::make_shared<Note>(title, text, collectionName);
    getOrCreateCollection(collectionName).add(n);
    return n;
}

std::shared_ptr<Note> NoteManager::find(const std::string& collectionName, const std::string& title) const {
    auto it = collections_.find(collectionName);
    if (it == collections_.end()) return nullptr;
    return it->second->findByTitle(title);
}

bool NoteManager::deleteNote(const std::string& collectionName, const std::string& title) {
    auto it = collections_.find(collectionName);
    if (it == collections_.end()) return false;

    auto note = it->second->findByTitle(title);
    if (!note) return false;
    if (note->locked()) return false;

    if (note->important()) {
        important_->removeByTitle(title);
        note->unmarkImportant();
    }

    return it->second->removeByTitle(title);
}

bool NoteManager::setImportant(const std::string& collectionName, const std::string& title, bool value) {
    auto note = find(collectionName, title);
    if (!note) return false;
    if (note->locked()) return false;

    if (value) {
        if (!note->important()) {
            note->markImportant();
            important_->add(note);
        }
        return true;
    }

    if (note->important()) {
        if (!important_->removeByTitle(title)) return false;
        note->unmarkImportant();
    }
    return true;
}
