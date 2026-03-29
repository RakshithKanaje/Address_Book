# Address Book Project

## Overview
The Address Book Project is a command-line application developed in C for managing contact information. It demonstrates the use of core C programming concepts such as structures, pointers, and file handling. The application allows users to perform basic operations like adding, viewing, searching, editing, and deleting contacts.

## Objectives
- To understand and implement file handling in C
- To practice modular programming using multiple source files
- To use structures for organizing data
- To build a menu-driven console application

## Features
- Add new contact records
- Display all saved contacts
- Search for a contact using specific fields
- Edit existing contact details
- Delete contact records
- Persistent storage using a CSV file

## Technologies Used
- C Programming Language
- Standard I/O Library
- File Handling (fopen, fread, fwrite, fprintf, fscanf)
- Structures and Pointers


## File Description
- main.c: Entry point of the application, handles user interaction and menu
- addressbook.c: Contains the implementation of all address book operations
- addressbook.h: Header file with structure definitions and function declarations
- database.csv: Stores contact data in CSV format
- a.out: Compiled executable file

## How It Works
The program uses a menu-driven interface. Based on user input, it performs different operations. Contact details are stored in a CSV file to ensure data persistence even after the program terminates. File handling functions are used to read from and write to the file.

## Compilation and Execution

Step 1: Compile the program
gcc main.c addressbook.c

Step 2: Run the program
./a.out

## Sample Workflow
1. Run the executable
2. Select an option from the menu
3. Enter required details (for add/edit/search)
4. View updated results on the console

## Requirements
- GCC compiler
- Unix-based system or any environment supporting C compilation

## Limitations
- Command-line interface only
- No input validation for incorrect formats
- Limited scalability for very large datasets

## Future Enhancements
- Add input validation
- Implement sorting and filtering options
- Convert to GUI-based application
- Use dynamic memory for better scalability

## Author
Rakshith V
