//
// Created by ikram on 29/01/2026.
#ifndef NOTE_H
#define NOTE_H

#include <string>

class Note {
private:
    std::string title_;
    std::string text_;
    std::string collectionName_;
    bool locked_;
    bool important_;

public:
    Note();
    Note(std::string title, std::string text, std::string collectionName);

    const std::string& title() const;
    const std::string& text() const;
    const std::string& collectionName() const;
    bool locked() const;
    bool important() const;

    bool setTitle(const std::string& t);
    bool setText(const std::string& t);
    bool setCollectionName(const std::string& name);

    void lock();
    void unlock();

    void markImportant();
    void unmarkImportant();
};

#endif
