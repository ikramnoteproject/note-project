//
// Created by ikram on 29/01/2026.
//

#ifndef COLLECTIONOBSERVER_H
#define COLLECTIONOBSERVER_H

#include <string>

class CollectionObserver {
public:
    virtual ~CollectionObserver() = default;
    virtual void onCountChanged(const std::string& collectionName, int newCount) = 0;
};

#endif

