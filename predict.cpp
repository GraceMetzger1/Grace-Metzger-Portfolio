//
// Created by grace on 12/5/2026.
///Task F: Predict, Then Check
#include <iostream>
#include "LinkedDeque.h"
#include "ArrayDeque.h"

/*
Snippet 1 Prediction

Deque after inserts:
4 <-> 2 <-> 1 <-> 3

Printed:
4 <-> 2 <-> 1 <-> 3

deleteLast() returns 3
deleteFirst() returns 4
first() returns 2
last() returns 1

Printed:
3 4 2 1

Reason:
insertFirst adds to the front, while insertLast adds
to the back.
*/

/*
Snippet 2 Prediction

Before resize:
[6, 2, 3, 5, 4] 5

After addLast(7), the deque is full and doubles capacity and the
elements are copied in order to the front of the new array.

After resize:
[5, 4, 2, 3, 6, 7, _, _, _, _] 10

Reason:
The circular array wraps around. When it becomes full resize copies the elements in order into a larger vector.
*/

/*
Snippet 3 Prediction

LinkedDeque with 5 elements:
5 real nodes + 2 sentinels = 7 heap blocks

Empty LinkedDeque:
2 heap blocks

ArrayDeque:
0 node blocks

Reason:
ArrayDeque uses a vector instead of linked nodes.
*/

/*
Snippet 4 Prediction

Leaked blocks:
Header sentinel
Trailer sentinel

Total leaks for a list with 5 elements:
2 blocks

Reason:
The destructor deletes only the real nodes and doesnt
deletes the two sentinel nodes. Then the memory check
reports a leak.
*/

