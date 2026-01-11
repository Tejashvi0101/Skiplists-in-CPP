#include <bits/stdc++.h>
using namespace std;

struct Node {
    int key;
    Node *above, *below, *next, *prev;

    Node(int k) {
        key = k;
        above = below = next = prev = nullptr;
    }
};

class SkipList {
private:
    Node *head, *tail;
    int heightOfSkipList = 0;

    const int NEG_INFINITY = INT_MIN;
    const int POS_INFINITY = INT_MAX;

    bool coinFlip() {
        return rand() & 1;
    }

public:
    SkipList() {
        srand(time(0));
        head = new Node(NEG_INFINITY);
        tail = new Node(POS_INFINITY);
        head->next = tail;
        tail->prev = head;
    }

    Node* skipSearch(int key) {
        Node* n = head;
        while (true) {
            while (n->next && n->next->key <= key)
                n = n->next;

            if (n->below)
                n = n->below;
            else
                break;
        }
        return n;
    }

    Node* skipInsert(int key) {
        Node* position = skipSearch(key);
        if (position->key == key) return position;

        Node* newNode = nullptr;
        int level = 0;

        do {
            if (level >= heightOfSkipList)
                addEmptyLevel();

            while (position->above == nullptr)
                position = position->prev;
            position = position->above;

            Node* temp = new Node(key);

            // horizontal
            temp->next = position->next;
            temp->prev = position;
            position->next->prev = temp;
            position->next = temp;

            // vertical
            if (newNode) {
                temp->below = newNode;
                newNode->above = temp;
            }

            newNode = temp;
            level++;

        } while (coinFlip());

        return newNode;
    }

    void remove(int key) {
        Node* n = skipSearch(key);
        if (n->key != key) return;

        while (n) {
            n->prev->next = n->next;
            n->next->prev = n->prev;
            Node* up = n->above;
            delete n;
            n = up;
        }
    }

    void printSkipList() {
        cout << "\nSkipList:\n";
        Node* level = head;
        int lvl = heightOfSkipList;

        while (level) {
            cout << "Level " << lvl-- << ": ";
            Node* curr = level;
            while (curr) {
                cout << curr->key << " ";
                curr = curr->next;
            }
            cout << "\n";
            level = level->below;   // ← THIS LINE WAS CUT
        }
    }

private:
    void addEmptyLevel() {
        Node* newHead = new Node(NEG_INFINITY);
        Node* newTail = new Node(POS_INFINITY);

        newHead->next = newTail;
        newTail->prev = newHead;

        newHead->below = head;
        newTail->below = tail;

        head->above = newHead;
        tail->above = newTail;

        head = newHead;
        tail = newTail;
        heightOfSkipList++;
    }
};

/* ===== main() ===== */

int main() {
    SkipList s;

    s.skipInsert(6);
    s.skipInsert(69);
    s.skipInsert(1003);
    s.skipInsert(45);
    s.skipInsert(12);

    s.printSkipList();

    cout << "\nAfter deleting 69:\n";
    s.remove(69);
    s.printSkipList();
}
