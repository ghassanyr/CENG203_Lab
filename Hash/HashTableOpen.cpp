#include "HashTableOpen.h"
#include "HashFunctions.h"

#include <iostream>
#include <iomanip>
using namespace std;

HashTableOpen::HashTableOpen(int tableSize, Mode probeMode, int r)
{
    table.assign(tableSize, EMPTY_SLOT); // every slot starts empty
    mode = probeMode;
    R = r;
    count = 0;
}

int HashTableOpen::hash1(int key) const
{
    return hashFunction(key, size()); // Q1's function
}

// ============================ Q3 ============================

int HashTableOpen::probeIndex(int key, int i) const
{
    int h = hash1(key);
    switch (mode) {
    case LINEAR: // Q3
        return (h + i) % size();
    case QUADRATIC: // Q4
        return (h + i * i) % size();
    case DOUBLE_HASH: // Q5
        return (h + i * hash2(key)) % size();
    }

    return h; // never reached
}

bool HashTableOpen::insert(int key, int& probes)
{
    probes = 0;
    if (key < 0)
        return false;

    int firstDeleted = -1;

    for (int i = 0; i < size(); i++) {
        int index = probeIndex(key, i);
        probes++;

        if (table[index] == key)
            return false;

        if (table[index] == DELETED_SLOT) {
            if (firstDeleted == -1)
                firstDeleted = index;
            continue;
        }

        if (table[index] == EMPTY_SLOT) {
            if (firstDeleted != -1)
                index = firstDeleted;
            table[index] = key;
            count++;
            return true;
        }
    }

    if (firstDeleted != -1) {
        table[firstDeleted] = key;
        count++;
        return true;
    }

    return false;
}

bool HashTableOpen::search(int key, int& probes) const
{
    probes = 0;
    if (key < 0)
        return false;

    for (int i = 0; i < size(); i++) {
        int index = probeIndex(key, i);
        probes++;

        if (table[index] == EMPTY_SLOT)
            return false;

        if (table[index] == key)
            return true;
    }

    return false;
}

// ============================ Q5 ============================

int HashTableOpen::hash2(int key) const
{
    return R - key % R;
}

// ============================ Q7 ============================

bool HashTableOpen::remove(int key)
{
    if (key < 0)
        return false;

    for (int i = 0; i < size(); i++) {
        int index = probeIndex(key, i);

        if (table[index] == EMPTY_SLOT)
            return false;

        if (table[index] == key) {
            table[index] = DELETED_SLOT;
            count--;
            return true;
        }
    }

    return false;
}

// ============================ given ============================

int HashTableOpen::size() const
{
    return (int)table.size();
}

int HashTableOpen::keyCount() const
{
    return count;
}

double HashTableOpen::loadFactor() const
{
    return (double)count / size();
}

void HashTableOpen::printTable() const
{
    cout << " slot:";
    for (int i = 0; i < size(); i++)
        cout << setw(4) << i;

    cout << endl << " key :";
    for (int value : table) {
        if (value == EMPTY_SLOT)
            cout << " .";
        else if (value == DELETED_SLOT)
            cout << " X";
        else
            cout << setw(4) << value;
    }
    cout << endl;
}

void HashTableOpen::printProbeSequence(int key) const
{
    vector<bool> seen(size(), false);
    int distinct = 0;
    for (int i = 0; i < size(); i++) {
        int index = probeIndex(key, i);
        cout << index << " ";
        if (!seen[index]) {
            seen[index] = true;
            distinct++;
        }
    }
    cout << " distinct slots = " << distinct;
}
