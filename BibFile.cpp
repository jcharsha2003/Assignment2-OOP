#include "BibFile.h"
#include "mystring_utils.h"
#include "parsing_io.h"

BibFile::BibFile() : entries(nullptr), total(0), maxSize(0) {}

BibFile::BibFile(const BibFile& other) : total(other.total), maxSize(other.maxSize) {
    entries = new Publication[maxSize];
    for (int i = 0; i < total; ++i)
        entries[i] = other.entries[i];
}

BibFile& BibFile::operator=(const BibFile& other) {
    if (this == &other) return *this;
    delete[] entries;
    total = other.total;
    maxSize = other.maxSize;
    entries = new Publication[maxSize];
    for (int i = 0; i < total; ++i)
        entries[i] = other.entries[i];
    return *this;
}

BibFile::~BibFile() {
    delete[] entries;
}

void BibFile::expand() {
    int newMax = maxSize == 0 ? 4 : maxSize * 2;
    Publication* newArr = new Publication[newMax];
    for (int i = 0; i < total; ++i)
        newArr[i] = entries[i];
    delete[] entries;
    entries = newArr;
    maxSize = newMax;
}

void BibFile::insert(const Publication& pub) {
    if (total == maxSize)
        expand();
    entries[total++] = pub;
}

BibFile BibFile::operator+(const BibFile& other) const {
    BibFile result(*this);
    for (int i = 0; i < other.total; ++i)
        result.insert(other.entries[i]);
    return result;
}

void BibFile::arrange() {
    for (int i = 0; i < total - 1; ++i) {
        for (int j = i + 1; j < total; ++j) {
            if (entries[j] < entries[i]) {
                Publication temp = entries[i];
                entries[i] = entries[j];
                entries[j] = temp;
            }
        }
    }
}

void BibFile::display() const {
    for (int i = 0; i < total; ++i) {
        entries[i].print();
        parsing_print_newline();
    }
}

int BibFile::length() const {
    return total;
}
