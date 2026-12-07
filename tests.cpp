// tests.cpp -- PROVIDED FOR YOU. Do not edit.
// Each section runs only if you have created the matching header file.
// Task A: DoublyLinkedList.h   Task B: LinkedDeque.h   Task C: ArrayDeque.h   Task D: DequeTools.h
//
// How the tests catch memory mistakes: this file replaces the program's global
// operator new and operator delete with versions that keep a list of every block
// that is currently on the heap. After each scenario the tests can tell if
//   * a node was never given back (a leak),
//   * a node was given back twice, or a pointer that new never made was deleted,
//   * a new[] block was freed with delete, or a new block with delete[].
// A bad delete is recorded and NOT passed on to free(), so a double delete in your
// code fails a check instead of crashing the program.

#include <cstdlib>
#include <iostream>
#include <new>
#include <stdexcept>
#include <string>
#include <vector>

// ---- the allocation tracker ------------------------------------------------
namespace tracker {
    struct Entry { void *p; bool array; };
    static const int CAPACITY = 20000;
    static Entry table[CAPACITY];
    static int live = 0;                 // blocks currently on the heap
    static long badFrees = 0;            // freed twice, or never made by new
    static long mismatches = 0;          // delete vs delete[] mixed up

    static void *take(std::size_t n, bool array) {
        void *p = std::malloc(n == 0 ? 1 : n);
        if (p == nullptr) throw std::bad_alloc();
        if (live < CAPACITY) { table[live].p = p; table[live].array = array; live++; }
        return p;
    }
    static void give(void *p, bool array) {
        if (p == nullptr) return;                      // deleting nullptr is allowed
        for (int i = live - 1; i >= 0; i--) {
            if (table[i].p == p) {
                if (table[i].array != array) mismatches++;
                table[i] = table[live - 1];
                live--;
                std::free(p);
                return;
            }
        }
        badFrees++;                                    // not on the list: do not free it again
    }
}
void *operator new(std::size_t n) { return tracker::take(n, false); }
void *operator new[](std::size_t n) { return tracker::take(n, true); }
void operator delete(void *p) noexcept { tracker::give(p, false); }
void operator delete[](void *p) noexcept { tracker::give(p, true); }
void operator delete(void *p, std::size_t) noexcept { tracker::give(p, false); }
void operator delete[](void *p, std::size_t) noexcept { tracker::give(p, true); }

// ---- test helpers ----------------------------------------------------------
static int secPassed = 0, secFailed = 0, totalPassed = 0, totalFailed = 0;

#define CHECK(cond) do { if (cond) { secPassed++; } else { secFailed++; \
    std::cout << "    FAILED (line " << __LINE__ << "): " #cond << std::endl; } } while (0)

// CHECK_THROWS(expr): passes only if expr throws a std::runtime_error.
#define CHECK_THROWS(expr) do { bool threw_ = false; \
    try { expr; } catch (const std::runtime_error &) { threw_ = true; } catch (...) { } \
    if (threw_) { secPassed++; } else { secFailed++; \
    std::cout << "    FAILED (line " << __LINE__ << "): " #expr " should throw runtime_error" << std::endl; } } while (0)

static void startSection(const std::string &title) {
    secPassed = 0; secFailed = 0;
    tracker::badFrees = 0; tracker::mismatches = 0;
    std::cout << title << std::endl;
}
static void endSection() {
    std::cout << "  " << secPassed << " of " << (secPassed + secFailed) << " checks passed" << std::endl << std::endl;
    totalPassed += secPassed; totalFailed += secFailed;
}
static int heapBlocks() { return tracker::live; }
// True if nothing was freed twice, freed by the wrong kind of delete, or never made by new.
static bool freesWereClean() { return tracker::badFrees == 0 && tracker::mismatches == 0; }

// ---- Task A -----------------------------------------------------------------
#if __has_include("DoublyLinkedList.h")
#include "DoublyLinkedList.h"
// DoublyLinkedList keeps its tools protected, so the tests use a small subclass that
// makes them public. It relies on the names header_, trailer_, Node (with element,
// prev, next), insertBetween, and deleteNode from the handout.
class ExposedList : public DoublyLinkedList {
public:
    Node *headerNode() { return header_; }
    Node *trailerNode() { return trailer_; }
    Node *insert(int e, Node *predecessor, Node *successor) { return insertBetween(e, predecessor, successor); }
    int remove(Node *node) { return deleteNode(node); }
};
static void testDoublyLinkedList() {
    startSection("Task A: DoublyLinkedList");
    int before = heapBlocks();
    {
        ExposedList list;
        CHECK(heapBlocks() == before + 2);             // the two sentinels, nothing else
        CHECK(list.isEmpty());
        CHECK(list.size() == 0);
        CHECK(list.headerNode() != nullptr && list.trailerNode() != nullptr);
        CHECK(list.headerNode() != list.trailerNode());
        CHECK(list.headerNode()->next == list.trailerNode());
        CHECK(list.trailerNode()->prev == list.headerNode());
        CHECK(list.toString() == "(empty)");

        // build A <-> C <-> D, then put B between A and C
        auto a = list.insert(1, list.headerNode(), list.trailerNode());
        CHECK(list.size() == 1);
        CHECK(!list.isEmpty());
        CHECK(a != nullptr && a->element == 1);
        CHECK(a != nullptr && a->prev == list.headerNode() && a->next == list.trailerNode());
        CHECK(list.headerNode()->next == a);           // the sentinels point at the new node too
        CHECK(list.trailerNode()->prev == a);
        auto c = list.insert(3, a, list.trailerNode());
        auto d = list.insert(4, c, list.trailerNode());
        CHECK(list.size() == 3);
        CHECK(list.toString() == "1 <-> 3 <-> 4");
        auto b = list.insert(2, a, c);
        CHECK(list.size() == 4);
        CHECK(b != nullptr && b->element == 2);
        CHECK(a->next == b && b->next == c);           // forward links
        CHECK(c->prev == b && b->prev == a);           // backward links
        CHECK(list.toString() == "1 <-> 2 <-> 3 <-> 4");
        CHECK(heapBlocks() == before + 2 + 4);
        CHECK(d->next == list.trailerNode() && list.trailerNode()->prev == d);

        // delete from the middle
        CHECK(list.remove(b) == 2);
        CHECK(list.size() == 3);
        CHECK(a->next == c && c->prev == a);           // the neighbors point at each other
        CHECK(list.toString() == "1 <-> 3 <-> 4");
        CHECK(heapBlocks() == before + 2 + 3);         // the node itself was deleted

        // sentinels are never removed
        CHECK_THROWS(list.remove(list.headerNode()));
        CHECK_THROWS(list.remove(list.trailerNode()));
        CHECK(list.size() == 3);
        CHECK(heapBlocks() == before + 2 + 3);

        // delete the first and last real nodes
        CHECK(list.remove(a) == 1);
        CHECK(list.headerNode()->next == c && c->prev == list.headerNode());
        CHECK(list.remove(d) == 4);
        CHECK(list.trailerNode()->prev == c && c->next == list.trailerNode());
        CHECK(list.size() == 1);
        CHECK(list.toString() == "3");
        CHECK(list.remove(c) == 3);
        CHECK(list.isEmpty());
        CHECK(list.headerNode()->next == list.trailerNode());
        CHECK(list.trailerNode()->prev == list.headerNode());
        CHECK(heapBlocks() == before + 2);
        CHECK(list.toString() == "(empty)");

        auto x = list.insert(5, list.headerNode(), list.trailerNode());   // usable again
        list.insert(6, x, list.trailerNode());
        CHECK(list.toString() == "5 <-> 6");
    }
    CHECK(heapBlocks() == before);                     // the destructor gave back everything, sentinels too
    CHECK(freesWereClean());

    {
        ExposedList big;
        for (int i = 0; i < 600; i++) big.insert(i, big.trailerNode()->prev, big.trailerNode());
        CHECK(big.size() == 600);
        CHECK(heapBlocks() == before + 602);
    }
    CHECK(heapBlocks() == before);
    CHECK(freesWereClean());
    {
        ExposedList empty;
    }
    CHECK(heapBlocks() == before);
    CHECK(freesWereClean());
    endSection();
}
#endif

// ---- Task B -----------------------------------------------------------------
#if __has_include("LinkedDeque.h")
#include "LinkedDeque.h"
static void testLinkedDeque() {
    startSection("Task B: LinkedDeque");
    int before = heapBlocks();
    {
        LinkedDeque d;
        CHECK(heapBlocks() == before + 2);             // the sentinels
        CHECK(d.isEmpty());
        CHECK(d.size() == 0);
        CHECK_THROWS(d.first());
        CHECK_THROWS(d.last());
        CHECK_THROWS(d.deleteFirst());
        CHECK_THROWS(d.deleteLast());
        CHECK(d.size() == 0 && d.isEmpty());           // the throws changed nothing
        CHECK(heapBlocks() == before + 2);

        d.insertLast(2);
        CHECK(d.size() == 1);
        CHECK(d.first() == 2 && d.last() == 2);
        d.insertLast(3);
        d.insertFirst(1);
        d.insertLast(4);
        CHECK(d.size() == 4);
        CHECK(d.first() == 1);
        CHECK(d.last() == 4);
        CHECK(d.toString() == "1 <-> 2 <-> 3 <-> 4");
        CHECK(heapBlocks() == before + 2 + 4);

        CHECK(d.deleteFirst() == 1);
        CHECK(d.first() == 2);
        CHECK(d.size() == 3);
        CHECK(heapBlocks() == before + 2 + 3);
        CHECK(d.deleteLast() == 4);
        CHECK(d.last() == 3);
        CHECK(d.size() == 2);
        CHECK(d.toString() == "2 <-> 3");
        CHECK(heapBlocks() == before + 2 + 2);

        CHECK(d.deleteLast() == 3);
        CHECK(d.first() == 2 && d.last() == 2);        // one element: first and last agree
        CHECK(d.deleteFirst() == 2);
        CHECK(d.isEmpty());
        CHECK_THROWS(d.first());
        CHECK_THROWS(d.deleteLast());
        CHECK(heapBlocks() == before + 2);

        d.insertFirst(7);                              // usable again
        d.insertFirst(8);
        CHECK(d.toString() == "8 <-> 7");
        CHECK(d.first() == 8 && d.last() == 7);

        // negative values
        d.insertLast(-3);
        CHECK(d.last() == -3);
        CHECK(d.toString() == "8 <-> 7 <-> -3");
    }
    CHECK(heapBlocks() == before);
    CHECK(freesWereClean());

    {
        LinkedDeque stackLike;                          // insertFirst and deleteFirst: a stack
        for (int i = 0; i < 50; i++) stackLike.insertFirst(i);
        bool lifo = true;
        for (int i = 49; i >= 0; i--) if (stackLike.deleteFirst() != i) lifo = false;
        CHECK(lifo);
        LinkedDeque queueLike;                          // insertLast and deleteFirst: a queue
        for (int i = 0; i < 50; i++) queueLike.insertLast(i);
        bool fifo = true;
        for (int i = 0; i < 50; i++) if (queueLike.deleteFirst() != i) fifo = false;
        CHECK(fifo);
        LinkedDeque backwards;                          // insertLast and deleteLast: a stack at the back
        for (int i = 0; i < 50; i++) backwards.insertLast(i);
        bool rev = true;
        for (int i = 49; i >= 0; i--) if (backwards.deleteLast() != i) rev = false;
        CHECK(rev);
        CHECK(stackLike.isEmpty() && queueLike.isEmpty() && backwards.isEmpty());
    }
    CHECK(heapBlocks() == before);
    CHECK(freesWereClean());

    {
        LinkedDeque big;
        for (int i = 0; i < 700; i++) {
            big.insertLast(i);
            big.insertFirst(-i);
        }
        CHECK(big.size() == 1400);
        CHECK(big.first() == -699 && big.last() == 699);
        CHECK(heapBlocks() == before + 2 + 1400);
        for (int i = 0; i < 300; i++) { big.deleteFirst(); big.deleteLast(); }
        CHECK(big.size() == 800);
        CHECK(big.first() == -399 && big.last() == 399);
    }
    CHECK(heapBlocks() == before);
    CHECK(freesWereClean());
    endSection();
}
#endif

// ---- Task C -----------------------------------------------------------------
#if __has_include("ArrayDeque.h")
#include "ArrayDeque.h"
static void testArrayDeque() {
    startSection("Task C: ArrayDeque");
    // the empty deque
    {
        ArrayDeque q(5);
        CHECK(q.isEmpty());
        CHECK(q.size() == 0);
        CHECK(q.capacity() == 5);
        CHECK_THROWS(q.first());
        CHECK_THROWS(q.last());
        CHECK_THROWS(q.deleteFirst());
        CHECK_THROWS(q.deleteLast());
        CHECK(q.layout() == "[_, _, _, _, _]");
        CHECK(q.size() == 0 && q.capacity() == 5);
    }

    // the example from the handout: the front wraps around to the end of the vector
    {
        ArrayDeque q(7);
        q.addLast(8);
        CHECK(q.layout() == "[8, _, _, _, _, _, _]");
        q.addFirst(2);
        CHECK(q.layout() == "[8, _, _, _, _, _, 2]");
        q.addFirst(5);
        CHECK(q.size() == 3);
        CHECK(!q.isEmpty());
        CHECK(q.layout() == "[8, _, _, _, _, 5, 2]");
        CHECK(q.first() == 5);
        CHECK(q.last() == 8);
        CHECK(q.capacity() == 7);
        CHECK(q.deleteFirst() == 5);
        CHECK(q.layout() == "[8, _, _, _, _, _, 2]");
        CHECK(q.first() == 2 && q.last() == 8);
        CHECK(q.deleteLast() == 8);
        CHECK(q.layout() == "[_, _, _, _, _, _, 2]");
        CHECK(q.first() == 2 && q.last() == 2);
        CHECK(q.deleteLast() == 2);
        CHECK(q.isEmpty());
        CHECK(q.layout() == "[_, _, _, _, _, _, _]");
    }

    // the back wraps around to the start of the vector; then the vector doubles
    {
        ArrayDeque q(4);
        q.addLast(1); q.addLast(2); q.addLast(3);
        CHECK(q.deleteFirst() == 1);
        CHECK(q.deleteFirst() == 2);
        CHECK(q.capacity() == 4);                      // 1 element is not "less than a quarter" of 4
        q.addLast(4); q.addLast(5); q.addLast(6);
        CHECK(q.size() == 4);
        CHECK(q.capacity() == 4);
        CHECK(q.layout() == "[5, 6, 3, 4]");
        CHECK(q.first() == 3 && q.last() == 6);
        q.addLast(7);                                  // full: double, and straighten out
        CHECK(q.capacity() == 8);
        CHECK(q.layout() == "[3, 4, 5, 6, 7, _, _, _]");
        CHECK(q.first() == 3 && q.last() == 7);
        // halving once less than a quarter is used
        CHECK(q.deleteFirst() == 3);
        CHECK(q.deleteFirst() == 4);
        CHECK(q.deleteFirst() == 5);
        CHECK(q.capacity() == 8);                      // 2 elements left: 2 < 8/4 is false
        CHECK(q.deleteFirst() == 6);                   // 1 element left: 1 < 2
        CHECK(q.capacity() == 4);
        CHECK(q.layout() == "[7, _, _, _]");
        CHECK(q.first() == 7 && q.last() == 7);
    }

    // doubling when addFirst finds the vector full
    {
        ArrayDeque q(2);
        q.addFirst(1);
        CHECK(q.layout() == "[_, 1]");
        q.addFirst(2);
        CHECK(q.layout() == "[2, 1]");
        q.addFirst(3);                                 // full: double first, then add
        CHECK(q.capacity() == 4);
        CHECK(q.layout() == "[2, 1, _, 3]");
        CHECK(q.first() == 3 && q.last() == 1);
        CHECK(q.size() == 3);
    }

    // capacity 1 grows one doubling at a time
    {
        ArrayDeque q(1);
        q.addLast(1);
        CHECK(q.capacity() == 1);
        q.addLast(2);
        CHECK(q.capacity() == 2);
        q.addLast(3);
        CHECK(q.capacity() == 4);
        q.addLast(4);
        CHECK(q.capacity() == 4);
        q.addLast(5);
        CHECK(q.capacity() == 8);
        CHECK(q.layout() == "[1, 2, 3, 4, 5, _, _, _]");
    }

    // many elements: growing, then shrinking in steps
    {
        ArrayDeque q(4);
        for (int i = 1; i <= 64; i++) q.addLast(i);
        CHECK(q.size() == 64);
        CHECK(q.capacity() == 64);
        CHECK(q.first() == 1 && q.last() == 64);
        for (int i = 1; i <= 48; i++) q.deleteFirst();  // 16 left
        CHECK(q.size() == 16 && q.capacity() == 64);
        q.deleteFirst();                                // 15 < 64/4
        CHECK(q.capacity() == 32);
        for (int i = 0; i < 7; i++) q.deleteFirst();    // 8 left
        CHECK(q.size() == 8 && q.capacity() == 32);
        q.deleteLast();                                 // 7 < 32/4
        CHECK(q.capacity() == 16);
        CHECK(q.first() == 57 && q.last() == 63);       // the order survived the resizing
        for (int i = 0; i < 3; i++) q.deleteFirst();    // 4 left
        CHECK(q.size() == 4 && q.capacity() == 16);
        q.deleteFirst();                                // 3 < 16/4
        CHECK(q.capacity() == 8);
        q.deleteFirst();                                // 2 left: 2 < 2 is false
        CHECK(q.capacity() == 8);
        q.deleteFirst();                                // 1 left
        CHECK(q.capacity() == 4);
        CHECK(q.first() == 63 && q.last() == 63);
    }

    // a long mixed run against a plain vector that acts as the model
    {
        ArrayDeque q(3);
        std::vector<int> model;                          // front of the deque = front of the model
        unsigned seed = 12345;
        bool same = true, roomy = true;
        for (int step = 0; step < 3000; step++) {
            seed = seed * 1103515245u + 12345u;
            int op = (seed >> 16) % 6;
            if (op == 0 || op == 1) {
                q.addLast(step);
                model.push_back(step);
            } else if (op == 2 || op == 3) {
                q.addFirst(step);
                model.insert(model.begin(), step);
            } else if (op == 4 && !model.empty()) {
                if (q.deleteFirst() != model.front()) same = false;
                model.erase(model.begin());
            } else if (op == 5 && !model.empty()) {
                if (q.deleteLast() != model.back()) same = false;
                model.pop_back();
            }
            if (q.size() != static_cast<int>(model.size())) same = false;
            if (!model.empty() && (q.first() != model.front() || q.last() != model.back())) same = false;
            if (q.capacity() < q.size() || q.capacity() < 1) roomy = false;
        }
        CHECK(same);
        CHECK(roomy);
        // empty it completely
        while (!model.empty()) {
            if (q.deleteFirst() != model.front()) same = false;
            model.erase(model.begin());
        }
        CHECK(same);
        CHECK(q.isEmpty());
    }
    endSection();
}
#endif

// ---- Task D -----------------------------------------------------------------
#if __has_include("DequeTools.h")
#include "DequeTools.h"
static LinkedDeque *makeDeque(const std::vector<int> &v) {
    LinkedDeque *d = new LinkedDeque();
    for (int x : v) d->insertLast(x);
    return d;
}
static void testDequeTools() {
    startSection("Task D: isPalindrome and rotateDeque");
    int before = heapBlocks();
    CHECK(isPalindrome(""));
    CHECK(isPalindrome("a"));
    CHECK(isPalindrome("aa"));
    CHECK(isPalindrome("racecar"));
    CHECK(isPalindrome("abba"));
    CHECK(isPalindrome("Never odd or even"));
    CHECK(isPalindrome("A man, a plan, a canal: Panama!"));
    CHECK(isPalindrome("12 :: 21"));                   // no letters at all
    CHECK(!isPalindrome("ab"));
    CHECK(!isPalindrome("abc"));
    CHECK(!isPalindrome("racecars"));
    CHECK(!isPalindrome("Hello, World"));
    CHECK(!isPalindrome("abcdba"));
    CHECK(!isPalindrome("xabay"));
    CHECK(heapBlocks() == before);                     // the deque inside was given back
    CHECK(freesWereClean());

    {
        LinkedDeque *d = makeDeque({1, 2, 3, 4, 5});
        rotateDeque(*d, 2);
        CHECK(d->toString() == "3 <-> 4 <-> 5 <-> 1 <-> 2");
        rotateDeque(*d, -1);
        CHECK(d->toString() == "2 <-> 3 <-> 4 <-> 5 <-> 1");
        rotateDeque(*d, 0);
        CHECK(d->toString() == "2 <-> 3 <-> 4 <-> 5 <-> 1");
        rotateDeque(*d, 5);                            // a full turn
        CHECK(d->toString() == "2 <-> 3 <-> 4 <-> 5 <-> 1");
        rotateDeque(*d, -7);                           // 7 steps back = 2 steps back
        CHECK(d->toString() == "5 <-> 1 <-> 2 <-> 3 <-> 4");
        CHECK(d->size() == 5);
        delete d;
    }
    {
        LinkedDeque empty;
        rotateDeque(empty, 3);
        rotateDeque(empty, -3);
        CHECK(empty.isEmpty());
        LinkedDeque *one = makeDeque({9});
        rotateDeque(*one, 4);
        CHECK(one->toString() == "9");
        delete one;
        LinkedDeque *two = makeDeque({1, 2});
        rotateDeque(*two, 1);
        CHECK(two->toString() == "2 <-> 1");
        delete two;
    }
    CHECK(heapBlocks() == before);
    CHECK(freesWereClean());
    endSection();
}
#endif

int main() {
    bool any = false;
#if __has_include("DoublyLinkedList.h")
    testDoublyLinkedList(); any = true;
#else
    std::cout << "Task A: DoublyLinkedList.h not found yet (skipped)" << std::endl << std::endl;
#endif
#if __has_include("LinkedDeque.h")
    testLinkedDeque(); any = true;
#else
    std::cout << "Task B: LinkedDeque.h not found yet (skipped)" << std::endl << std::endl;
#endif
#if __has_include("ArrayDeque.h")
    testArrayDeque(); any = true;
#else
    std::cout << "Task C: ArrayDeque.h not found yet (skipped)" << std::endl << std::endl;
#endif
#if __has_include("DequeTools.h")
    testDequeTools(); any = true;
#else
    std::cout << "Task D: DequeTools.h not found yet (skipped)" << std::endl << std::endl;
#endif

    std::cout << "TOTAL: " << totalPassed << " of " << (totalPassed + totalFailed) << " checks passed" << std::endl;
    if (any && totalFailed == 0) std::cout << "ALL RUN SECTIONS PASSED" << std::endl;
    return totalFailed == 0 ? 0 : 1;
}
