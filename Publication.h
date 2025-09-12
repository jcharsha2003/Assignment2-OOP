#ifndef PUBLICATION_H
#define PUBLICATION_H

struct BibField {
    char* label;
    char* content;
};

class Publication {
private:
    char* title;
    char* author;
    int year;
    char* pdfUrl;
    char* codeUrl;
    char* presentationUrl;
    void copyString(char*& dest, const char* src);

public:
    Publication();
    Publication(const char* title, const char* author, int year,
                const char* pdfUrl, const char* codeUrl, const char* presentationUrl);  
    Publication(const Publication& other);
    Publication& operator=(const Publication& other);
    ~Publication();
    bool isValid() const;
    bool operator<(const Publication& other) const;
    void print() const;
};

#endif // PUBLICATION_H
