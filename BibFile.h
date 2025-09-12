#ifndef BIBFILE_H
#define BIBFILE_H
#include "Publication.h"

class BibFile {
private:
    Publication* entries;
    int total;
    int maxSize;
    void expand();
public:
    BibFile();
    BibFile(const BibFile& other);
    BibFile& operator=(const BibFile& other);
    ~BibFile();
    void insert(const Publication& pub);
    BibFile operator+(const BibFile& other) const;
    void arrange();
    void display() const;
    int length() const;
};

#endif // BIBFILE_H
