// Helper to match field name followed by optional spaces and '='
int match_field(const char* field, const char* name) {
    while (*name && *field == *name) { ++field; ++name; }
    if (*name) return 0; // name not fully matched
    while (*field == ' ' || *field == '\t') ++field;
    return (*field == '=');
}

#include "BibFile.h"
#include "parsing_io.h"
#include "mystring_utils.h"

// --- Macros and struct definitions ---
#define MAX_LINE_LENGTH 1024
#define MAX_AUTHORS 100
#define MAX_AUTHOR_LENGTH 256
#define MAX_INSTITUTE_LENGTH 128

typedef struct {
    char name[MAX_AUTHOR_LENGTH];
    char affiliation[MAX_AUTHOR_LENGTH];
} Author;

// system call declarations
extern "C" int open(const char *pathname, int flags);
extern "C" int read(int fd, void *buf, unsigned long count);
extern "C" int close(int fd);
#define O_RDONLY 0

// global buffers
char filebuf[65536];
char entrybuf[65536];

// simple strncmp
int mystr_ncompare(const char* a, const char* b, unsigned long n) {
    for (unsigned long i = 0; i < n; ++i) {
        if (a[i] != b[i] || !a[i] || !b[i]) return a[i] - b[i];
    }
    return 0;
}

// Extracts value between braces or quotes
void extract_value(const char* src, char* dest) {
    while (*src && *src != '{' && *src != '"') ++src;
    if (*src) ++src;
    unsigned long i = 0;
    while (src[i] && src[i] != '}' && src[i] != '"' && src[i] != ',' && i < 255) {
        dest[i] = src[i];
        ++i;
    }
    dest[i] = 0;
}

int main() {
    // --- BibTeX parser using only system calls and custom string functions ---
    char bib_file[256] = "ref.bib_doi.bib";
    char institute_name[MAX_INSTITUTE_LENGTH] = "MIT";

    int fd = open(bib_file, O_RDONLY);
    if (fd < 0) {
        parsing_print_str("Error: Cannot open file "); parsing_print_str(bib_file); parsing_print_newline();
        return 1;
    }
    int n = read(fd, filebuf, sizeof(filebuf)-1);
    if (n <= 0) {
        parsing_print_str("Error: Cannot read file\n");
        close(fd);
        return 1;
    }
    filebuf[n] = 0;
    close(fd);

    int total_institute_authors = 0;
    int total_entries = 0;
    int in_entry = 0;
    Author authors[MAX_AUTHORS];

    parsing_print_str("Parsing BibTeX file: "); parsing_print_str(bib_file); parsing_print_newline();
    parsing_print_str("Looking for authors from: "); parsing_print_str(institute_name); parsing_print_newline();
    parsing_print_newline();

    // --- PASS 1: check institute authors ---
    int pos = 0;
    char line[MAX_LINE_LENGTH];
    while (filebuf[pos]) {
        int l = 0;
        while (filebuf[pos] && filebuf[pos] != '\n' && l < MAX_LINE_LENGTH-1) line[l++] = filebuf[pos++];
        line[l] = '\0';
        if (filebuf[pos] == '\n') pos++;

        char* trimmed_line = line;
        int start = 0, end = l-1;
        while (trimmed_line[start] == ' ' || trimmed_line[start] == '\t' || trimmed_line[start] == '\n' || trimmed_line[start] == '\r') start++;
        while (end >= start && (trimmed_line[end] == ' ' || trimmed_line[end] == '\t' || trimmed_line[end] == '\n' || trimmed_line[end] == '\r')) end--;
        trimmed_line[end+1] = '\0';
        trimmed_line = &trimmed_line[start];

        if (trimmed_line[0] == '@') {
            in_entry = 1;
            total_entries++;
            continue;
        }
        if (!in_entry) continue;
        if (trimmed_line[0] == '}' && trimmed_line[1] == '\0') {
            in_entry = 0;
            continue;
        }

        if (mystr_ncompare(trimmed_line, "author", 6) == 0) {
            int eq = -1;
            for (int i = 0; trimmed_line[i]; ++i) {
                if (trimmed_line[i] == '=') { eq = i; break; }
            }
            if (eq >= 0) {
                char author_field[MAX_LINE_LENGTH];
                int j = 0;
                for (int i = eq+1; trimmed_line[i] && j < MAX_LINE_LENGTH-1; ++i) author_field[j++] = trimmed_line[i];
                author_field[j] = '\0';

                // trim braces
                int afstart = 0, afend = mystr_length(author_field)-1;
                while (author_field[afstart] == ' ' || author_field[afstart] == '\t') afstart++;
                while (afend >= afstart && (author_field[afend] == ' ' || author_field[afend] == '\t' || author_field[afend] == ',')) afend--;
                author_field[afend+1] = '\0';
                char* af = &author_field[afstart];

                char buf[MAX_AUTHOR_LENGTH * MAX_AUTHORS];
                mystr_copy(buf, af);
                int blen = mystr_length(buf);
                if (buf[0] == '{') {
                    for (int i = 0; i < blen - 2; ++i) buf[i] = buf[i+1];
                    buf[blen-2] = '\0';
                }

                int i = 0, astart = 0, author_count = 0;
                while (buf[i]) {
                    if (buf[i] == ' ' && buf[i+1]=='a' && buf[i+2]=='n' && buf[i+3]=='d' && buf[i+4]==' ') {
                        buf[i] = '\0';
                        mystr_copy(authors[author_count].name, &buf[astart]);
                        authors[author_count].affiliation[0] = '\0';
                        author_count++;
                        i += 5;
                        astart = i;
                    } else ++i;
                }
                if (astart < i) {
                    mystr_copy(authors[author_count].name, &buf[astart]);
                    authors[author_count].affiliation[0] = '\0';
                    author_count++;
                }

                for (int k = 0; k < author_count; ++k) {
                    char author_lower[MAX_AUTHOR_LENGTH];
                    char institute_lower[MAX_INSTITUTE_LENGTH];
                    mystr_copy(author_lower, authors[k].name);
                    mystr_copy(institute_lower, institute_name);
                    for (int x = 0; author_lower[x]; ++x) if (author_lower[x]>='A' && author_lower[x]<='Z') author_lower[x] += 'a'-'A';
                    for (int x = 0; institute_lower[x]; ++x) if (institute_lower[x]>='A' && institute_lower[x]<='Z') institute_lower[x] += 'a'-'A';

                    int found = 0;
                    for (int x = 0; author_lower[x]; ++x) {
                        int y = 0;
                        while (author_lower[x+y] && institute_lower[y] && author_lower[x+y]==institute_lower[y]) ++y;
                        if (!institute_lower[y]) { found = 1; break; }
                    }
                    if (found) {
                        total_institute_authors++;
                        parsing_print_str("Found institute author: "); parsing_print_str(authors[k].name); parsing_print_newline();
                        parsing_print_str("Entry "); parsing_print_int(total_entries); parsing_print_str(" has 1 author(s) from "); parsing_print_str(institute_name); parsing_print_newline();
                    }
                }
            }
        }
    }

    parsing_print_newline();
    parsing_print_str("=== Summary ===\n");
    parsing_print_str("Total BibTeX entries processed: "); parsing_print_int(total_entries); parsing_print_newline();
    parsing_print_str("Total authors from "); parsing_print_str(institute_name); parsing_print_str(": "); parsing_print_int(total_institute_authors); parsing_print_newline();

    // --- PASS 2: build BibFile entries ---
    BibFile bib;
    int pos2 = 0;
    while (filebuf[pos2]) {
        // Find start of entry
        while (filebuf[pos2] && filebuf[pos2] != '@') ++pos2;
        if (!filebuf[pos2]) break;
        int entry_start = pos2;
        // Find next '@' or end of file
        int entry_end = entry_start + 1;
        while (filebuf[entry_end] && filebuf[entry_end] != '@') ++entry_end;
        unsigned long elen = entry_end - entry_start;
        if (elen > sizeof(entrybuf) - 1) elen = sizeof(entrybuf) - 1;
        for (unsigned long i = 0; i < elen; ++i) entrybuf[i] = filebuf[entry_start + i];
        entrybuf[elen] = 0;
        pos2 = entry_end;

        char title[256] = "", author[256] = "", pdf[256] = "", code[256] = "", pres[256] = "", yearstr[16] = "";
        int year = 0;
        char* entry_ptr = entrybuf;
        while (*entry_ptr) {
            // Find key
            while (*entry_ptr && !((*entry_ptr>='a'&&*entry_ptr<='z')||(*entry_ptr>='A'&&*entry_ptr<='Z'))) ++entry_ptr;
            char* key_start = entry_ptr;
            while (*entry_ptr && ((*entry_ptr>='a'&&*entry_ptr<='z')||(*entry_ptr>='A'&&*entry_ptr<='Z'))) ++entry_ptr;
            int key_len = entry_ptr - key_start;
            if (key_len == 0) break;
            char key[32];
            if (key_len > 0 && key_len < 31) {
                for (int k=0;k<key_len;++k) key[k]=key_start[k];
                key[key_len]=0;
            } else { continue; }
            // Skip whitespace
            while (*entry_ptr == ' ' || *entry_ptr == '\t') ++entry_ptr;
            if (*entry_ptr != '=') continue;
            ++entry_ptr;
            while (*entry_ptr == ' ' || *entry_ptr == '\t') ++entry_ptr;
            // Extract value
            char value[2048] = "";
            int vi=0;
            if (*entry_ptr=='{' || *entry_ptr=='"') {
                char delim = *entry_ptr;
                ++entry_ptr;
                while (*entry_ptr && *entry_ptr != delim && *entry_ptr != ',' && vi < 2047) value[vi++]=*entry_ptr++;
                value[vi]=0;
                if (*entry_ptr==delim) ++entry_ptr;
            } else {
                while (*entry_ptr && *entry_ptr!=',' && *entry_ptr!='\n' && *entry_ptr!='\r' && vi<2047) value[vi++]=*entry_ptr++;
                value[vi]=0;
            }
            // Trim leading/trailing whitespace/braces/quotes/commas
            int vstart = 0, vend = mystr_length(value)-1;
            while (value[vstart] == ' ' || value[vstart] == '\t' || value[vstart] == '{' || value[vstart] == '"') vstart++;
            while (vend >= vstart && (value[vend] == ' ' || value[vend] == '\t' || value[vend] == '}' || value[vend] == '"' || value[vend] == ',')) vend--;
            value[vend+1] = 0;
            char* vfinal = &value[vstart];
            if (mystr_ncompare(key,"title",5)==0) mystr_copy(title,vfinal);
            else if (mystr_ncompare(key,"author",6)==0) mystr_copy(author,vfinal);
            else if (mystr_ncompare(key,"pdf",3)==0) mystr_copy(pdf,vfinal);
            else if (mystr_ncompare(key,"code",4)==0) mystr_copy(code,vfinal);
            else if (mystr_ncompare(key,"ppt",3)==0) mystr_copy(pres,vfinal);
            else if (mystr_ncompare(key,"year",4)==0) mystr_copy(yearstr,vfinal);
            // Move to next comma or end
            while (*entry_ptr && *entry_ptr != ',') ++entry_ptr;
            if (*entry_ptr == ',') ++entry_ptr;
        }
        for (unsigned long k=0; yearstr[k]; ++k) {
            if (yearstr[k]>='0'&&yearstr[k]<='9') year=year*10+(yearstr[k]-'0');
        }
        // allocate fresh copies (allow empty fields)
        char* tcopy = new char[mystr_length(title)+1];
        char* acopy = new char[mystr_length(author)+1];
        char* pdfcopy = new char[mystr_length(pdf)+1];
        char* codecopy = new char[mystr_length(code)+1];
        char* prescopy = new char[mystr_length(pres)+1];
        for (unsigned long k=0;k<=mystr_length(title);++k) tcopy[k]=title[k];
        for (unsigned long k=0;k<=mystr_length(author);++k) acopy[k]=author[k];
        for (unsigned long k=0;k<=mystr_length(pdf);++k) pdfcopy[k]=pdf[k];
        for (unsigned long k=0;k<=mystr_length(code);++k) codecopy[k]=code[k];
        for (unsigned long k=0;k<=mystr_length(pres);++k) prescopy[k]=pres[k];
        bib.insert(Publication(tcopy, acopy, year, pdfcopy, codecopy, prescopy));
        delete[] tcopy;
        delete[] acopy;
        delete[] pdfcopy;
        delete[] codecopy;
        delete[] prescopy;
    }

    bib.arrange();
    parsing_print_newline();
    parsing_print_str("--- Sorted Publications ---\n");
    if (bib.length()==0) {
        parsing_print_str("No valid publications found.\n");
    } else {
        bib.display();
    }
    return 0;
}
