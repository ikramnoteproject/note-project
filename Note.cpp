#include "Note.h"

Note::Note()
    : title_(), text_(), collectionName_(), locked_(false), important_(false) {}

Note::Note(std::string title, std::string text, std::string collectionName)
    : title_(std::move(title)),
      text_(std::move(text)),
      collectionName_(std::move(collectionName)),
      locked_(false),
      important_(false) {}

const std::string& Note::title() const { return title_; }
const std::string& Note::text() const { return text_; }
const std::string& Note::collectionName() const { return collectionName_; }
bool Note::locked() const { return locked_; }
bool Note::important() const { return important_; }

bool Note::setTitle(const std::string& t) {
    if (locked_) return false;
    title_ = t;
    return true;
}

bool Note::setText(const std::string& t) {
    if (locked_) return false;
    text_ = t;
    return true;
}

bool Note::setCollectionName(const std::string& name) {
    if (locked_) return false;
    collectionName_ = name;
    return true;
}

void Note::lock() {
    locked_ = true;
}

void Note::unlock() {
    locked_ = false;
}

void Note::markImportant() {
    important_ = true;
}

void Note::unmarkImportant() {
    important_ = false;
}
