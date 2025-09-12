#ifndef PARSING_IO_H
#define PARSING_IO_H

extern "C" int write(int fd, const void* buf, unsigned long count);

inline void parsing_print_str(const char* s) {
    unsigned long len = 0;
    while (s && s[len]) ++len;
    if (len > 0) write(1, s, len);
}

inline void parsing_print_newline() {
    write(1, "\n", 1);
}

inline void parsing_print_int(int n) {
    char buf[12]; // enough for 32-bit int
    int i = 0;
    bool neg = false;
    if (n == 0) {
        buf[i++] = '0';
    } else {
        if (n < 0) {
            neg = true;
            n = -n;
        }
        while (n > 0) {
            buf[i++] = '0' + (n % 10);
            n /= 10;
        }
        if (neg) buf[i++] = '-';
    }
    // reverse
    for (int j = 0; j < i / 2; ++j) {
        char t = buf[j];
        buf[j] = buf[i - 1 - j];
        buf[i - 1 - j] = t;
    }
    write(1, buf, i);
}

#endif // PARSING_IO_H
typedef char* parsing_va_list;
