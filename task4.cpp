#include <iostream>
#include <vector>
using namespace std;

class DoubleHashingTable {
    enum { EMPTY = -1, DELETED = -2 };

    vector<int> table;
    int size, count;

    // First hash function calculates the initial index
    int hash1(int key) const {
        return ((key % size) + size) % size;
    }

    // Second hash function calculates the step size
    int hash2(int key) const {
        return 1 + (hash1(key) % (size - 1));
    }

    // Double hashing formula to calculate the next index
    int probe(int key, int i) const {
        return (hash1(key) + i * hash2(key)) % size;
    }

public:
    // Constructor initializes all positions as EMPTY
    explicit DoubleHashingTable(int n)
        : table(n, EMPTY), size(n), count(0) {}

    // Insert a key using double hashing
    void insert(int key) {
        if (key == EMPTY || key == DELETED) {
            cout << "Reserved key value\n";
            return;
        }

        int deletedIndex = -1;

        cout << "Probe sequence for " << key << ": ";

        for (int i = 0; i < size; ++i) {
            int index = probe(key, i);
            cout << index << ' ';

            if (table[index] == key) {
                cout << "\nKey already exists\n";
                return;
            }

            // Remember the first deleted position
            if (table[index] == DELETED && deletedIndex == -1) {
                deletedIndex = index;
            }

            if (table[index] == EMPTY) {
                if (deletedIndex != -1)
                    index = deletedIndex;

                table[index] = key;
                ++count;

                cout << "\nInserted at index " << index << '\n';
                return;
            }
        }

        // Reuse a deleted position if available
        if (deletedIndex != -1) {
            table[deletedIndex] = key;
            ++count;

            cout << "\nInserted at deleted index "
                 << deletedIndex << '\n';
        }
        else {
            cout << "\nNo available position in probe sequence\n";
        }
    }

    // Search for a key using double hashing
    bool search(int key) const {
        cout << "Search sequence for " << key << ": ";

        for (int i = 0; i < size; ++i) {
            int index = probe(key, i);
            cout << index << ' ';

            if (table[index] == EMPTY) {
                cout << "\nKey not found\n";
                return false;
            }

            if (table[index] == key) {
                cout << "\nFound at index " << index << '\n';
                return true;
            }
        }

        cout << "\nKey not found\n";
        return false;
    }

    // Delete a key by marking its position as DELETED
    void remove(int key) {
        cout << "Deletion sequence for " << key << ": ";

        for (int i = 0; i < size; ++i) {
            int index = probe(key, i);
            cout << index << ' ';

            if (table[index] == EMPTY) {
                cout << "\nKey not found\n";
                return;
            }

            if (table[index] == key) {
                table[index] = DELETED;
                --count;

                cout << "\nDeleted from index " << index << '\n';
                return;
            }
        }

        cout << "\nKey not found\n";
    }

    // Display the hash table and load factor
    void display() const {
        cout << "\n--- Double Hashing ---\n";

        for (int i = 0; i < size; ++i) {
            cout << '[' << i << "]: ";

            if (table[i] == EMPTY)
                cout << "EMPTY";
            else if (table[i] == DELETED)
                cout << "DELETED";
            else
                cout << table[i];

            cout << '\n';
        }

        cout << "Elements: " << count
             << "\nLoad factor: "
             << static_cast<double>(count) / size << '\n';
    }
};

int main() {
    DoubleHashingTable ht(11);

    ht.insert(22);
    ht.insert(33);
    ht.insert(44);
    ht.insert(55);
    ht.insert(66);

    ht.display();

    ht.search(44);
    ht.search(99);

    ht.remove(33);

    ht.display();

    ht.insert(77);

    ht.display();

    return 0;
}