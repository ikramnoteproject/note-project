//
// Created by ikram on 29/01/2026.

#ifndef COLLECTION_H
#define COLLECTION_H

#include <string>
#include <vector>
#include <memory>
#include <unordered_map>
#include "Note.h"
#include "CollectionObserver.h"

class Collection {
private:
    std::string name_;
    std::vector<std::shared_ptr<Note>> notes_;
    std::vector<CollectionObserver*> observers_;

    void notify();

public:
    explicit Collection(std::string name);

    const std::string& name() const;

    bool add(const std::shared_ptr<Note>& note);
    bool removeByTitle(const std::string& title);
    std::shared_ptr<Note> findByTitle(const std::string& title) const;

    int count() const;
    const std::vector<std::shared_ptr<Note>>& notes() const;

    void addObserver(CollectionObserver* obs);
    void removeObserver(CollectionObserver* obs);
};

class CollectionCounter : public CollectionObserver {
private:
    std::unordered_map<std::string, int> counts_;

public:
    void onCountChanged(const std::string& collectionName, int newCount) override;
    int getCount(const std::string& collectionName) const;
};

#endif
