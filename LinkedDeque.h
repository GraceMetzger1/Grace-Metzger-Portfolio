//
// Created by grace on 12/5/2026.
//Task B: The LinkedDeque Class

#ifndef LINKED_LISTS_LAB2_LINKEDDEQUE_H
#define LINKED_LISTS_LAB2_LINKEDDEQUE_H

#include "DoublyLinkedList.h"
#include <stdexcept>

class LinkedDeque : public DoublyLinkedList {
public:
    //Returns first element
    int first() const {
        if (isEmpty()) {
            throw std::runtime_error("Deque is empty");
        }
        return header_->next->element;
    }
    //Returns last element
    int last() const {
        if (isEmpty()) {
            throw std::runtime_error("Deque is empty");
        }
        return trailer_->prev->element;
    }
    //Inserts at front
    void insertFirst(int e) {
        insertBetween(e,header_,header_->next);
    }
    //Inserts at back
    void insertLast(int e) {
        insertBetween(e,trailer_->prev, trailer_);
    }
    //Removes first element
    int deleteFirst() {
        if (isEmpty()) {
            throw std::runtime_error("Deque is empty");
        }
        return deleteNode(header_->next);
    }
    //Removes last element
    int deleteLast() {
        if (isEmpty()) {
            throw std::runtime_error("Deque is empty");
        }
        return deleteNode(trailer_->prev);
    }
};
#endif //LINKED_LISTS_LAB2_LINKEDDEQUE_H
