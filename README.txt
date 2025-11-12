School Management System (C) - Console Mini Project

Structure:
- main.c         : main menu and program flow
- student.c/h    : student CRUD operations and file I/O
- teacher.c/h    : simple teacher records
- utils.c        : helper functions (input, password, validation)
- include/       : (optional) headers
- data/          : students.dat and teachers.dat (binary files)
- output/        : reports or exported text if needed

How to build:
- Requires GCC (MinGW on Windows or gcc on Linux)
- Run: make
- On Windows with MinGW: gcc -Wall main.c student.c teacher.c utils.c -o SchoolManagementSystem

How to use:
- Run the generated executable.
- Admin-protected menus require the password: admin123 (change in utils.c)
- Student features: add, display, search, modify, delete, sort, reports.
- Teacher features: basic add and display.

Notes:
- Data files are stored in data/ as binary files. Keep that folder present.
- This is a starting template. You can expand modules: attendance, fees module, CSV export, GUI, or database backend.
