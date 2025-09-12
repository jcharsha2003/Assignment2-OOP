#include "Publication.h"
#include "mystring_utils.h"
#include "parsing_io.h"

Publication::Publication() : title(nullptr), author(nullptr), year(0), pdfUrl(nullptr), codeUrl(nullptr), presentationUrl(nullptr) {}

Publication::Publication(const char* t, const char* a, int y, const char* pdf, const char* code, const char* pres)
    : year(y) {
    copyString(title, t);
    copyString(author, a);
    copyString(pdfUrl, pdf);
    copyString(codeUrl, code);
    copyString(presentationUrl, pres);
}

Publication::Publication(const Publication& other) : year(other.year) {
    copyString(title, other.title);
    copyString(author, other.author);
    copyString(pdfUrl, other.pdfUrl);
    copyString(codeUrl, other.codeUrl);
    copyString(presentationUrl, other.presentationUrl);
}

Publication& Publication::operator=(const Publication& other) {
    if (this == &other) return *this;
    delete[] title;
    delete[] author;
    delete[] pdfUrl;
    delete[] codeUrl;
    delete[] presentationUrl;
    year = other.year;
    copyString(title, other.title);
    copyString(author, other.author);
    copyString(pdfUrl, other.pdfUrl);
    copyString(codeUrl, other.codeUrl);
    copyString(presentationUrl, other.presentationUrl);
    return *this;
}
Publication::~Publication() {
    delete[] title;
    delete[] author;
    delete[] pdfUrl;
    delete[] codeUrl;
    delete[] presentationUrl;
}

void Publication::copyString(char*& dest, const char* src) {
    if (src) {
        dest = new char[mystr_length(src) + 1];
        mystr_copy(dest, src);
    } else {
        dest = nullptr;
    }
}

bool Publication::isValid() const {
    return title && author && year > 0;
}

bool Publication::operator<(const Publication& other) const {
    if (year != other.year)
        return year > other.year; // Descending year
    if (title && other.title)
        return mystr_compare(title, other.title) < 0;
    return false;
}

void Publication::print() const {
    parsing_print_str("Title: ");
    if (title) parsing_print_str(title);
    parsing_print_newline();
    parsing_print_str("Author: ");
    if (author) parsing_print_str(author);
    parsing_print_newline();
    parsing_print_str("Year: ");
    parsing_print_int(year);
    parsing_print_newline();
    parsing_print_str("PDF: ");
    if (pdfUrl) parsing_print_str(pdfUrl);
    parsing_print_newline();
    parsing_print_str("Code: ");
    if (codeUrl) parsing_print_str(codeUrl);
    parsing_print_newline();
    parsing_print_str("Presentation: ");
    if (presentationUrl) parsing_print_str(presentationUrl);
    parsing_print_newline();
}
