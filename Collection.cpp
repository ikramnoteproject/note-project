//
// Created by ikram on 02/02/2026.
//
#include "Collection.h"
#include <algorithm>

Collection::Collection(std::string name) : name_(std::move(name)), notes_(), observers_() {}

const std::string& Collection::name() const { return name_; }

void Collection::notify() {
    int c = count();
    for (auto* o : observers_) {
        if (o) o->onCountChanged(name_, c);
    }
}

bool Collection::add(const std::shared_ptr<Note>& note) {
    if (!note) return false;
    notes_.push_back(note);
    notify();
    return true;
}

bool Collection::removeByTitle(const std::string& title) {
    for (auto it = notes_.begin(); it != notes_.end(); ++it) {
        if ((*it) && (*it)->title() == title) {
            if ((*it)->locked()) return false;
            notes_.erase(it);
            notify();
            return true;
        }
    }
    return false;
}

std::shared_ptr<Note> Collection::findByTitle(const std::string& title) const {
    for (const auto& n : notes_) {
        if (n && n->title() == title) return n;
    }
    return nullptr;
}

int Collection::count() const { return static_cast<int>(notes_.size()); }

const std::vector<std::shared_ptr<Note>>& Collection::notes() const { return notes_; }

void Collection::addObserver(CollectionObserver* obs) {
    if (!obs) return;
    observers_.push_back(obs);
    notify();
}

void Collection::removeObserver(CollectionObserver* obs) {
    observers_.erase(std::remove(observers_.begin(), observers_.end(), obs), observers_.end());
}

void CollectionCounter::onCountChanged(const std::string& collectionName, int newCount) {
    counts_[collectionName] = newCount;
}

int CollectionCounter::getCount(const std::string& collectionName) const {
    auto it = counts_.find(collectionName);
    if (it == counts_.end()) return 0;
    return it->second;
}
