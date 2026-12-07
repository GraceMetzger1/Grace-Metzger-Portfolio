//
// Created by grace on 12/5/2026.
// Task A: The DoublyLinkedList Base Class

#ifndef LINKED_LISTS_LAB2_DOUBLYLINKEDLIST_H
#define LINKED_LISTS_LAB2_DOUBLYLINKEDLIST_H

#include <string>
#include <stdexcept>
class DoublyLinkedList {
protected:
protected:

    struct Node {
        int element;
        Node* prev;
        Node* next;

        Node(int e, Node* p, Node* n)
                : element(e), prev(p), next(n) {}
    };

    Node* header_;
    Node* trailer_;
    int size_;

    Node* insertBetween(int e, Node* predecessor, Node* successor) {

        Node* newest = new Node(e, predecessor, successor);

        predecessor->next = newest;
        successor->prev = newest;

        size_++;

        return newest;
    }

    int deleteNode(Node* node) {

        if (node == header_ || node == trailer_) {
            throw std::runtime_error("Cannot delete sentinel");
        }

        Node* before = node->prev;
        Node* after = node->next;

        before->next = after;
        after->prev = before;

        int value = node->element;

        delete node;

        size_--;

        return value;
    }

public:
    //Constructor
    //Creates the header and trailer sentinels and links them together
    DoublyLinkedList() {
        header_=new Node(0,nullptr,nullptr);
        trailer_=new Node(0,nullptr,nullptr);

        header_->next=trailer_;
        trailer_->prev=header_;

        size_=0;
    }
    //Destructor (Deletes every node including the sentinels)
    ~DoublyLinkedList() {
        Node* current = header_;

        while (current != nullptr) {
            Node* nextNode = current->next;
            delete current;
            current = nextNode;
        }
    }
    //Copy constructor disabled
    DoublyLinkedList(const DoublyLinkedList& list)=delete;
    //Assignment operator disabled
    DoublyLinkedList& operator=(const DoublyLinkedList& list)=delete;
    //returns the number of real nodes
    int size() const {
        return size_;
    }
    //Returns true if list contains no real nodes
    bool isEmpty() const {
        return size_==0;
    }
    //Returns List as text
    std::string toString() const {

        if (isEmpty()) {
            return "(empty)";
        }

        std::string result;
        Node* current = header_->next;

        while (current != trailer_) {

            result += std::to_string(current->element);

            if (current->next != trailer_) {
                result += " <-> ";
            }

            current = current->next;
        }

        return result;
    }
};
#endif //LINKED_LISTS_LAB2_DOUBLYLINKEDLIST_H
