#include <iostream>
#include <vector>
using namespace std;

class ChainingTable {
private:
    vector<vector<int> > table;
    int size, count;

    // Hash function determines the index for a key
    int hashFunction(int key) const {
        return ((key % size) + size) % size;
    }

public:
    // Initialize the hash table with n empty buckets
    explicit ChainingTable(int n) : table(n), size(n), count(0) {}

    // Insert a key into the appropriate chain
    void insert(int key) {
        int index = hashFunction(key);

        // Prevent duplicate keys
        for (int value : table[index]) {
            if (value == key) {
                cout << "Key already exists\n";
                return;
            }
        }

        table[index].push_back(key);
        ++count;

        cout << "Inserted " << key << " at index " << index << '\n';
    }

    // Search for a key in its corresponding chain
    bool search(int key) const {
        int index = hashFunction(key);

        for (int value : table[index]) {
            if (value == key) {
                cout << key << " found at index " << index << '\n';
                return true;
            }
        }

        cout << key << " not found\n";
        return false;
    }

    // Remove a key from its chain
    void remove(int key) {
        int index = hashFunction(key);

        for (vector<int>::iterator it = table[index].begin();
             it != table[index].end(); ++it) {

            if (*it == key) {
                table[index].erase(it);
                --count;

                cout << key << " deleted\n";
                return;
            }
        }

        cout << key << " not found\n";
    }

    // Display all buckets and calculate the load factor
    void display() const {
        cout << "\n--- Separate Chaining ---\n";

        for (int i = 0; i < size; ++i) {
            cout << i << " : ";

            for (int x : table[i]) {
                cout << x << " -> ";
            }

            cout << "NULL\n";
        }

        cout << "Elements: " << count << '\n';
        cout << "Load factor: "
             << static_cast<double>(count) / size << '\n';
    }
};

int main() {
    // Create a hash table with 10 buckets
    ChainingTable ht(10);

    // Insert keys into the hash table
    ht.insert(15);
    ht.insert(25);
    ht.insert(35);
    ht.insert(12);
    ht.insert(22);

    // Display the hash table
    ht.display();

    // Search for existing and missing keys
    ht.search(25);
    ht.search(100);

    // Delete a key and display the updated table
    ht.remove(25);
    ht.display();

    return 0;
}