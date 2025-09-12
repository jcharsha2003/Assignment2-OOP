#ifndef MYSTRING_UTILS_H
#define MYSTRING_UTILS_H

typedef unsigned long mystr_size_t;

// Custom strlen
inline mystr_size_t mystr_length(const char* s) {
    mystr_size_t len = 0;
    while (s && s[len]) ++len;
    return len;
}

// Custom strcpy
inline char* mystr_copy(char* dest, const char* src) {
    char* d = dest;
    while ((*d++ = *src++));
    return dest;
}

// Custom strcmp
inline int mystr_compare(const char* s1, const char* s2) {
    while (*s1 && (*s1 == *s2)) { ++s1; ++s2; }
    return *(unsigned char*)s1 - *(unsigned char*)s2;
}

#endif // MYSTRING_UTILS_H
