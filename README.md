# BibTeX Publication Parser (OOPD Assignment 2)

## Overview

This project is a C++ implementation of a BibTeX file parser and publication manager, designed for the Object-Oriented Programming and Design (OOPD) course assignment.  
It demonstrates key OOP concepts such as data abstraction, encapsulation, operator overloading, and dynamic memory management—**without using any standard C++ libraries**.

**Features:**
- Parses BibTeX `.bib` files using only system calls and custom string utilities.
- Stores publication details including title, author, year, PDF URL, code URL, and presentation URL.
- Sorts publications by descending year and then lexicographically by title.
- Supports combining publication lists from multiple BibTeX files using the `+` operator.
- Prints formatted publication lists to the terminal.

## File Structure

```
.
├── main.cpp             # Main program: parses .bib file and manages publications
├── BibFile.cpp/.h       # BibFile class: manages a dynamic list of Publication objects
├── Publication.cpp/.h   # Publication class: represents a single publication entry
├── mystring_utils.h     # Custom string functions (no std::string)
├── parsing_io.h         # Custom I/O functions (no iostream)
├── ref.bib_doi.bib      # Example BibTeX file
├── Makefile             # Build instructions
└── README.md            # This file
```

## How to Build

### Using `g++` (manual compilation)

Open your terminal in the project directory and run:

```sh
g++ -o bibparse main.cpp BibFile.cpp Publication.cpp
```

### Using `make`

If you have `make` installed, simply run:

```sh
make
```

This will build the executable `bibparse`.

### Cleaning up

To remove object files and the executable:

```sh
make clean
```

## How to Run

After building, run the parser with:

```sh
./bibparse
```

On Windows, use:

```sh
bibparse.exe
```

The program will read `ref.bib_doi.bib` and print the sorted publication list.

## Notes & Constraints

- **No standard C++ libraries** (e.g., `<string>`, `<vector>`, `<iostream>`) are used.
- All string and I/O operations are handled via custom functions.
- Operator overloading is used for sorting and combining publication lists.
- Input validation and error checking are implemented.
- The code is modular, with each class in its own file.
- Only source code and headers are committed—no binaries or libraries.

## Assignment Details

- **Instructor:** Arani Bhattacharya
- **Course:** Concepts of Object-Oriented Programming
- **Marks:** 100
- **Requirements:**  
  - Convert C BibTeX parser to C++ using OOP principles  
  - Add extra fields (PDF, code, presentation URLs)  
  - Remove fixed string lengths and C-style strings  
  - Implement sorting and combining of publication lists  
  - Use operator overloading and proper encapsulation  
  - No use of standard C++ libraries or templates  
  - Submit via private GitHub repository and Google Classroom

---

**For any issues, contact your TA or refer to the assignment instructions.**

Happy Coding! 🚀
