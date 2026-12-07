//
// Created by grace on 12/5/2026.
//Task D: Problems for a Deque

#ifndef LINKED_LISTS_LAB2_DEQUETOOLS_H
#define LINKED_LISTS_LAB2_DEQUETOOLS_H

#include "LinkedDeque.h"
#include<string>
#include<cctype>

//Check whether text is a palidrome
//ignore spacing, punctuation, and capitalization
bool isPalindrome(const std::string& text) {
    LinkedDeque letters;

    //Put only lowercase letters into the deque
    for (char ch : text) {
        if (std::isalpha(static_cast<unsigned char>(ch))) {
           letters.insertLast(
               std::tolower(static_cast<unsigned char>(ch)));
        }
    }
    //Compare front and back until fewer than 2 remain
    while (letters.size()>1) {
        int frontLetter=letters.deleteFirst();
        int backLetter=letters.deleteLast();

        if (frontLetter!=backLetter) {
            return false;
        }
    }
    return true;
}
//Roatates deque by k positions
void rotateDeque(LinkedDeque& d, int k) {
    //Nothing there
    if (d.isEmpty()||k==0) {
        return;
    }
    //Positive rotation
    //Move front elements to back
    if (k>0) {
        for (int i=0; i<k; i++) {
            int value=d.deleteFirst();
            d.insertLast(value);
        }
    }
    //Negative rotation
    //Move back elements to front
    else {

        for (int i = 0; i < -k; i++) {

            int value = d.deleteLast();
            d.insertFirst(value);
        }
    }
}
#endif //LINKED_LISTS_LAB2_DEQUETOOLS_H
