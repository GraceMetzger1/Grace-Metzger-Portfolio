//
// Created by grace on 12/5/2026.
//Task C: The ArrayDeque Class

#ifndef LINKED_LISTS_LAB2_ARRAYDEQUE_H
#define LINKED_LISTS_LAB2_ARRAYDEQUE_H

#include<vector>
#include<string>
#include<stdexcept>

class ArrayDeque {
    public:
    //Constructor
    ArrayDeque(int capacity)
        :data_(capacity,0),size_(0),front_(0) {

    }
    //Number of elements
    int size() const {
        return size_;
    }
    //Is deque empty
    bool isEmpty() const {
        return size_ == 0;
    }
    //Current capacity
    int capacity() const {
        return static_cast<int>(data_.size());
    }
    //First element
    int first() const {
        if (isEmpty()) {
            throw std::runtime_error("Deque is empty");
        }
        return data_[front_];
    }
    //Last element
    int last() const {
        if (isEmpty()) {
            throw std::runtime_error("Deque is empty");
        }
        int lastIndex =
            (front_+size_-1)%capacity();
        return data_[lastIndex];
    }
    //Add to back
    void addLast(int e){
        if (size_==capacity()) {
            resize(2*capacity());
        }
        int avail=
            (front_+size_)%capacity();
        data_[avail]=e;
        size_++;
    }
    //Add to front
    void addFirst(int e) {
        if (size_==capacity()) {
            resize(2*capacity());
        }
        front_=
            (front_-1+capacity())%capacity();
        data_[front_]=e;
        size_++;
    }
    //remove first
    int deleteFirst() {
        if (isEmpty()) {
            throw std::runtime_error("Deque is empty");
        }
        int anwser=data_[front_];
        front_=
            (front_+1)%capacity();
        size_--;
        if (size_>0 && size_<capacity()/ 4) {
            resize(capacity()/2);
        }
        return anwser;
    }
    int deleteLast() {
        if (isEmpty()) {
            throw std::runtime_error("Deque is empty");
        }
        int lastIndex=
            (front_+size_-1)%capacity();
        int anwser=data_[lastIndex];
        size_--;
        if (size_>0 && size_<capacity()/4) {
            resize(capacity()/2);
        }
        return anwser;
    }
    //Shows internal vector layout
    std::string layout() const {

        std::string result = "[";

        for (int i = 0; i < capacity(); i++) {

            bool used =
                ((i - front_ + capacity()) % capacity()) < size_;

            if (used) {
                result += std::to_string(data_[i]);
            }
            else {
                result += "_";
            }

            if (i < capacity() - 1) {
                result += ", ";
            }
        }

        result += "]";

        return result;
    }
private:
        //Resize the circular array
    void resize(int newCapacity) {

        std::vector<int> oldData = data_;
        int oldCapacity = capacity();

        data_ = std::vector<int>(newCapacity, 0);

        for (int k = 0; k < size_; k++) {

            data_[k] =
                oldData[(front_ + k) % oldCapacity];
        }

        front_ = 0;
    }
        std::vector<int> data_;
        int size_;
        int front_;
    };
#endif //LINKED_LISTS_LAB2_ARRAYDEQUE_H
