# Student Course Management System

A C++ console application to manage students, their GPA, and course enrollments using object-oriented programming principles.

## About The Project

This project is a command-line Student Course Management System developed in C++. It allows users to add, remove, search, and display students, enroll them in courses, sort by GPA, and persist data to files — all through an interactive menu interface. The system demonstrates core OOP concepts including **inheritance**, **polymorphism**, **encapsulation**, and use of the C++ STL.

---

## Built With

- **C++17**
- Standard Template Library (STL): `<vector>`, `<set>`, `<map>`, `<algorithm>`, `<fstream>`, `<sstream>`, `<iomanip>`

---

## Usage

### Compilation

```bash
g++ -std=c++17 -o StudentCourseManagement StudentCourseManagement.cpp Person.cpp Student.cpp StudentManager.cpp Menu.cpp
```

### Running the Program

```bash
./StudentCourseManagement
```

### Example Session

```
  +======================================+
  |  Student Course Management System   |
  +======================================+

  +--------------------------------------+
  |  1. Add Student                      |
  |  2. Remove Student                   |
  |  3. Search Student                   |
  |  4. Display All Students             |
  |  5. Enroll Student in Course         |
  |  6. Show Student Courses             |
  |  7. Sort Students by GPA             |
  |  8. Save / Load Data (File)          |
  |  9. Exit                             |
  +--------------------------------------+
  Enter choice: 1

  -- Add Student --
  Enter Student ID: 12345
  Enter Name: John Smith
  Enter GPA (0.0 - 4.0): 3.75
  [OK] Student added successfully.
```

### Menu Options

| Option | Description |
|---|---|
| `1. Add Student` | Add a new student with ID, name, and GPA |
| `2. Remove Student` | Remove a student by ID |
| `3. Search Student` | Find and display a student's info by ID |
| `4. Display All Students` | List all students with total count and GPA ≥ 3.0 count |
| `5. Enroll Student in Course` | Add a course to a student's enrollment |
| `6. Show Student Courses` | Display all courses for a specific student |
| `7. Sort Students by GPA` | Sort ascending (lowest first) or descending (highest first) |
| `8. Save / Load Data` | Persist data to or restore from a `.txt` file |
| `9. Exit` | Quit the program |

### File Format

Student data is saved in a pipe-delimited format:

```
12345|John Smith|3.75|MATH101,PHYS201,CS301
67890|Jane Doe|3.90|CS101,CS202
```

---

## Features

- **OOP Design** – Clean class hierarchy: `Person` → `Student`, managed by `StudentManager`, driven by `Menu`
- **Input Validation** – All inputs are validated; invalid integers, GPA out of range, and duplicate IDs are rejected
- **Course Enrollment** – Uses `std::set` for automatic alphabetical sorting and duplicate prevention
- **Dual Sorting** – Sort students by GPA in ascending or descending order using `std::sort` with lambdas
- **File Persistence** – Save and load student records (including courses) to/from plain text files
- **STL Algorithms** – `find_if`, `sort`, `count_if` with lambda expressions throughout

---

## Project Structure

```
StudentCourseManagement/
├── StudentCourseManagement.cpp   # Entry point — creates manager and menu, calls run()
├── Person.h / Person.cpp         # Base class with name field and virtual display()
├── Student.h / Student.cpp       # Derived class: id, gpa, courses (set), enroll/drop
├── StudentManager.h / StudentManager.cpp  # CRUD, sort, save/load operations
└── Menu.h / Menu.cpp             # Interactive console menu and input handlers
```

---

## Course Information

| Field | Details |
|---|---|
| Course | Foundations of Software Development 2025–2026 |
| Group | Intelligent Dose |
| Supervisor | Eng. Mostafa Ashraf |

---

## Author

**Abdelrahman Tarek**  
Full project — OOP Design & Architecture, Student & Person Classes, Manager Logic, Menu & Input Handling, File I/O, Testing, and Documentation.

---

## License

This project was developed for academic purposes as part of the Foundations of Software Development course.
#   S t u d e n t - C o u r s e - M a n a g e m e n t - C - 
 
 
