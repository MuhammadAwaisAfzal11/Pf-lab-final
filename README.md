# Campus Analytics Engine

A beginner-level C++ Programming Fundamentals project for a fictional university campus.

## Rules Followed

- C++ only
- No OOP classes
- Structs and functions only
- No STL algorithms such as `sort()` or `find()`
- No `map`, `unordered_map`, or `set`
- No `ctime`
- TXT file based data storage
- Multi-file module-based structure

## Features

- Student management
- Course enrollment and drop
- Attendance marking and shortage report
- Grades and GPA calculation
- Fee payment and defaulter reports
- Formatted reports
- Search-as-you-type demo

## File Structure

```txt
main.cpp
filehandler.h / filehandler.cpp
student_ops.h / student_ops.cpp
course_ops.h / course_ops.cpp
attendance.h / attendance.cpp
grades.h / grades.cpp
fee_tracker.h / fee_tracker.cpp
reports.h / reports.cpp

students.txt
courses.txt
enrollments.txt
attendance_log.txt
fees.txt
```

## Compile

```bash
g++ main.cpp filehandler.cpp student_ops.cpp course_ops.cpp attendance.cpp grades.cpp fee_tracker.cpp reports.cpp -o campus
```

## Run

```bash
./campus
```

For Windows:

```bash
campus.exe
```

## GitHub Commit Plan

Use these commits if you want proper GitHub history:

```bash
git init
git add filehandler.h filehandler.cpp
git commit -m "Add file handling module"

git add student_ops.h student_ops.cpp
git commit -m "Add student management module"

git add course_ops.h course_ops.cpp
git commit -m "Add course enrollment module"

git add attendance.h attendance.cpp
git commit -m "Add attendance module"

git add grades.h grades.cpp
git commit -m "Add grades module"

git add fee_tracker.h fee_tracker.cpp
git commit -m "Add fee tracker module"

git add reports.h reports.cpp
git commit -m "Add reports module"

git add main.cpp *.txt README.md
git commit -m "Integrate menu and data files"
```

## Sample Run

```txt
====== Campus Analytics Engine ======
1 Students
2 Courses
3 Attendance
4 Grades
5 Fees
6 Reports
0 Exit
Choice:
```

## Viva Note

This project is written in a simple PF style using loops, functions, vectors, structs, file handling, and manual sorting logic so it can be explained easily in viva.
