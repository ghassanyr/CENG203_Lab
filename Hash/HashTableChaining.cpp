#include "HashTableChaining.h"
#include "HashFunctions.h"

#include <iostream>
#include <iomanip>
using namespace std;

HashTableChaining::HashTableChaining(int tableSize)
{
    table.resize(tableSize); // tableSize empty chains
    count = 0;
}

// ============================ Q2 ============================

bool HashTableChaining::insert(int key)
{
    if (key < 0)
        return false;

    if (search(key))
        return false;

    int index = hashFunction(key, size());
    table[index].push_back(key);
    count++;
    return true;
}

bool HashTableChaining::search(int key) const
{
    if (key < 0)
        return false;

    int index = hashFunction(key, size());
    for (int value : table[index])
        if (value == key)
            return true;

    return false;
}

int HashTableChaining::longestChain() const
{
    int most = 0;
    for (const list<int>& chain : table)
        if ((int)chain.size() > most)
            most = (int)chain.size();

    return most;
}

// ============================ Q7 ============================

bool HashTableChaining::remove(int key)
{
    if (key < 0)
        return false;

    int index = hashFunction(key, size());
    int before = (int)table[index].size();
    table[index].remove(key);
    if ((int)table[index].size() == before)
        return false;

    count--;
    return true;
}

// ============================ given ============================

int HashTableChaining::size() const
{
    return (int)table.size();
}

int HashTableChaining::keyCount() const
{
    return count;
}

double HashTableChaining::loadFactor() const
{
    return (double)count / size(); // (double): no integer division
}

void HashTableChaining::printTable() const
{
    for (int i = 0; i < size(); i++) {
        cout << setw(4) << i << ":";
        bool first = true;
        for (int k : table[i]) {
            cout << (first ? " " : " -> ") << k;
            first = false;
        }
        cout << endl;
    }
}
