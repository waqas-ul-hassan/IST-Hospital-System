# IST Hospital Final Semester Project (First Semester)

> **Institute of Space Technology (IST) — Programming Fundamentals (PF) Lab Semester Project**  
> **Created by Waqas** | **Name:** Waqas Ul Hassan (وقاص الحسن) | **Roll No:** `260201086` | **GitHub:** [@waqas-ul-hassan](https://github.com/waqas-ul-hassan)

[![Language](https://img.shields.io/badge/Language-C%2B%2B17-0F766E?style=flat-square&logo=cplusplus&logoColor=white)](main.cpp)
[![GUI Framework](https://img.shields.io/badge/GUI-Qt%206%20Widgets-115E59?style=flat-square&logo=qt&logoColor=white)](CMakeLists.txt)
[![Build System](https://img.shields.io/badge/Build-CMake%203.16%2B-0F172A?style=flat-square&logo=cmake&logoColor=white)](CMakeLists.txt)
[![Storage](https://img.shields.io/badge/Storage-Flat--File%20%28.txt%29-0D9488?style=flat-square)](#9-data-structures-used)
[![Live Showcase](https://img.shields.io/badge/Live%20Showcase-GitHub%20Pages-14B8A6?style=flat-square)](https://waqas-ul-hassan.github.io/IST-Hospital-System/)

| Student Detail | Information |
| :--- | :--- |
| **Student Name** | Waqas Ul Hassan (وقاص الحسن) |
| **Roll Number** | `260201086` |
| **GitHub ID** | [`waqas-ul-hassan`](https://github.com/waqas-ul-hassan) |
| **Project Credit** | Created by Waqas |
| **Course / Semester** | Programming Fundamentals Lab — First Semester Final Project |
| **Repository** | [github.com/waqas-ul-hassan/IST-Hospital-System](https://github.com/waqas-ul-hassan/IST-Hospital-System) |
| **Live Showcase Page** | [waqas-ul-hassan.github.io/IST-Hospital-System](https://waqas-ul-hassan.github.io/IST-Hospital-System/) |

---

## Table of Contents

1. [Title](#1-title)
2. [Objective](#2-objective)
3. [Problem Statement](#3-problem-statement)
4. [Scope of the Project](#4-scope-of-the-project)
5. [Programming Language(s) and Tools](#5-programming-languages-and-tools)
6. [Expected Outcome](#6-expected-outcome)
7. [Expected Challenges](#7-expected-challenges)
8. [System Design](#8-system-design)
9. [Data Structures Used](#9-data-structures-used)
10. [Implementation Details](#10-implementation-details)
11. [Sample Input and Output](#11-sample-input-and-output)
12. [Project Screenshots](#12-project-screenshots)
13. [Learning Outcomes](#13-learning-outcomes)
14. [Future Enhancements](#14-future-enhancements)
15. [Conclusion](#15-conclusion)
16. [References](#16-references)
- [Project Structure & How to Build/Run](#project-structure)

---

## 1. Title

**IST Hospital System — Desktop Patient, Doctor, and Appointment Management System (C++17 & Qt 6 Widgets)**

---

## 2. Objective

The objective of this project is to design and implement a clean, reliable, and user-friendly desktop application that manages **hospital patients**, **doctors**, and **appointment bookings** using core **Programming Fundamentals** concepts—structures, arrays, pointers, functions, loops, conditional validation, and persistent text-file handling—paired with a modern **Qt 6 Widgets** graphical user interface.

Specifically, the system aims to:
- Register, display, and delete patient records with validation (non-empty fields, age range `1–120`, and duplicate ID prevention).
- Register, display, and delete doctor records with unique ID validation.
- Enable **one-click quick appointment booking** directly from the Patient table using a live doctor dropdown and date/time fields.
- Allow staff to view either **all appointments** or a **doctor-specific filtered schedule** by clicking a doctor's row.
- Persist all data across sessions using structured newline-delimited `.txt` files (`patients.txt`, `doctors.txt`, and `appointments.txt`).

---

## 3. Problem Statement

Managing patient registrations, doctor directories, and appointment schedules manually on paper registers or scattered spreadsheets is slow, error-prone, and difficult to search. Common issues include duplicate IDs, invalid patient entries (such as unrealistic ages or missing contact numbers), misplaced appointment slips, and difficulty checking which patients are assigned to a specific doctor.

This project solves that problem by automating core reception workflows inside a lightweight, single-executable C++ desktop application. From a **Programming Fundamentals** perspective, it demonstrates how foundational concepts (structs, fixed arrays, pointer parameters, string processing, and `fstream` CRUD operations) can power a real, usable GUI system without requiring an external database server.

---

## 4. Scope of the Project

### Included Features
- **3-Page Stacked GUI Navigation** (`QStackedWidget`): Home Page, Patient & Appointment Page, and Doctor Page & Schedule.
- **Patient Management**: Add new patients, view all patients in a table, select a patient row for booking, and delete by ID or selected row.
- **Doctor Management**: Add new doctors with specialization, view all doctors, populate the appointment booking dropdown automatically, and delete by ID or selected row.
- **Quick Appointment Booking**: Click a patient row, pick a doctor from the editable dropdown (or enter a custom value), set date/time (defaults: `2026-12-30` and `10:30 AM`), auto-generate an appointment ID (`A101`, `A102`, ...), book, view, and delete appointments.
- **Doctor Schedule Filtering**: View all appointments initially, or click any doctor row to filter appointments matching that doctor's name.
- **Input Validation & Alerts**: Modal warning dialogs (`QMessageBox::warning`) for missing inputs, invalid age, duplicate Patient/Doctor IDs, or missing selections.
- **Persistent Flat-File Storage**: Auto-creates `.txt` files on launch and saves changes immediately to disk.

### Not Included (Out of Scope)
- Relational database server (SQLite, MySQL, PostgreSQL) or cloud synchronization.
- User authentication, login roles (admin/receptionist/doctor), or password encryption.
- Billing, invoicing, pharmacy inventory, or lab test report management.
- In-place record editing (records are currently added and deleted, not updated in place).
- Cascading deletion (deleting a patient or doctor does not automatically remove past appointments linked to them).
- Automated appointment conflict/double-booking detection or unique ID tracking after deletions.

---

## 5. Programming Language(s) and Tools

| Category | Technology / Tool | Purpose |
| :--- | :--- | :--- |
| **Programming Language** | C++17 (`g++`) | Core application logic, structs, arrays, pointers, and file I/O |
| **GUI Framework** | Qt 6 (`Qt6::Widgets`) | Cross-platform desktop UI, layouts, tables, dialogs, signals & slots |
| **Styling Engine** | Qt Fusion Style + QSS | Consistent, dark-mode-safe teal visual theme |
| **Build System** | CMake 3.16+ & Make/Ninja | Project configuration, Qt 6 discovery, and compilation |
| **Standard Libraries** | `<fstream>`, `<string>`, `<cstdio>` | Text-file persistence, string manipulation, and atomic file replacement (`remove`/`rename`) |
| **Version Control & Hosting** | Git, GitHub, GitHub Pages | Source control, documentation, and live static showcase hosting |

---

## 6. Expected Outcome

The final application runs as a standalone desktop window (`980 × 640`) featuring:
1. A clean **Home Page** providing direct navigation to the **Patient Page** and **Doctor Page**.
2. A **Patient & Appointment Page** where staff add/delete patients, click a patient row to select them, pick a doctor from a dynamically synced dropdown, and book/delete appointments with immediate table updates.
3. A **Doctor Page & Schedule** where staff add/delete doctors and click any doctor row to immediately filter that doctor's upcoming appointments.
4. Reliable **file persistence** where closing and reopening the program reloads every saved patient, doctor, and appointment from `patients.txt`, `doctors.txt`, and `appointments.txt`.

---

## 7. Expected Challenges

| Challenge Faced | How It Was Resolved |
| :--- | :--- |
| **Dark-mode text visibility on Linux/desktop themes** | Explicitly set `app.setStyle("Fusion")` and defined high-contrast QSS foreground/background colors (`#0F172A` text on `#FFFFFF` inputs and tables) so typed text is always readable. |
| **Preventing invalid or duplicate entries** | Added `.trimmed()` whitespace stripping, empty-field checks, integer age validation (`1–120` via `toInt(&ok)`), and duplicate-ID checks (`patientExists()` / `doctorExists()`) before saving. |
| **Deleting a specific record from sequential `.txt` files** | Used a temporary file rewrite strategy: load all records into memory, write all non-matching records to `temp.txt`, close the stream, then call `remove()` and `rename("temp.txt", originalFile)`. |
| **Keeping doctor dropdown synced with `doctors.txt`** | Cleared and repopulated the `QComboBox` inside `viewDoctors()` whenever navigating to a page or adding/deleting a doctor. |
| **Streamlining appointment booking UX** | Replaced manual Patient ID re-typing with row-click selection (`QTableWidget::cellClicked`) that automatically stores `pickedPatId` and `pickedPatName` and updates the live selection label. |
| **Handling missing data files on first launch** | Opened all three data files in append mode (`ios::app`) at startup in `main()` so empty files are created automatically without crashing. |
| **Known limitations to note** | Fixed array capacity `MAX = 100` caps loaded records per file; appointment ID generation uses `"A" + to_string(101 + count)`, so deleting an earlier appointment can cause a reused ID on a subsequent booking. |

---

## 8. System Design

### 8.1 Navigation & Architecture Flowchart

```mermaid
flowchart TD
    A(["Start Application"]) --> B["Initialize QApplication (Fusion Style)<br/>Create .txt files if missing"]
    B --> C["Load Initial Data<br/>patients.txt | doctors.txt | appointments.txt"]
    C --> D["Page 0: Home Page<br/>IST Hospital System"]
    D -->|Click 'Patient Page'| E["Page 1: Patient & Appointment Page"]
    D -->|Click 'Doctor Page'| F["Page 2: Doctor Page & Schedule"]
    E -->|Click 'Back to Home'| D
    F -->|Click 'Back to Home'| D

    E --> E1["Add / Delete Patient<br/>(Validate & Save to patients.txt)"]
    E --> E2["Click Patient Row<br/>Select Patient for Booking"]
    E2 --> E3["Pick Doctor, Date & Time<br/>Book / Delete Appointment<br/>(appointments.txt)"]

    F --> F1["Add / Delete Doctor<br/>(Validate & Save to doctors.txt)"]
    F --> F2["Click Doctor Row<br/>Filter Doctor's Appointments"]
```

### 8.2 Patient Registration & Quick Appointment Workflow

```mermaid
flowchart LR
    P1["Enter ID, Name, Age, Phone"] --> P2{"All fields filled?"}
    P2 -->|No| W1["QMessageBox Warning"]
    P2 -->|Yes| P3{"Age valid (1-120)?"}
    P3 -->|No| W2["QMessageBox Warning"]
    P3 -->|Yes| P4{"patientExists(id)?"}
    P4 -->|Yes| W3["Duplicate ID Warning"]
    P4 -->|No| P5["savePatient(&p)<br/>Append to patients.txt"]
    P5 --> P6["Auto-select new patient<br/>& refresh QTableWidget"]
    P6 --> P7["Choose Doctor, Date & Time<br/>Click Book Appointment"]
    P7 --> P8["saveAppointment(&a)<br/>Append to appointments.txt"]
```

### 8.3 Record Deletion Workflow (`temp.txt` Pattern)

```mermaid
flowchart LR
    D1["User selects row<br/>or enters Target ID"] --> D2["Load all records<br/>into struct array"]
    D2 --> D3["Open temp.txt for writing"]
    D3 --> D4["Loop 0..count-1:<br/>Skip matching ID,<br/>copy all others"]
    D4 --> D5["Close temp.txt<br/>remove(original)<br/>rename('temp.txt', original)"]
    D5 --> D6["Refresh table view"]
```

---

## 9. Data Structures Used

All records are stored in memory using **C++ `struct` definitions** and **fixed-size arrays** (`const int MAX = 100;`), with pointer parameters (`int *count`, `Patient *p`, `Doctor *d`, `Appointment *a`) used to pass and mutate data efficiently.

### 9.1 Struct Definitions (`main.cpp`)

```cpp
const int MAX = 100;

struct Patient     { string id, name, age, phone; };
struct Doctor      { string id, name, specialty; };
struct Appointment { string id, patientId, patientName, doctor, date, time; };
```

### 9.2 Persistent Flat-File Formats

| File Name | Struct Mapped | Lines / Record | Field Order (One Field per Line) |
| :--- | :--- | :---: | :--- |
| `patients.txt` | `Patient` | **4** | `id` → `name` → `age` → `phone` |
| `doctors.txt` | `Doctor` | **3** | `id` → `name` → `specialty` |
| `appointments.txt` | `Appointment` | **6** | `id` → `patientId` → `patientName` → `doctor` → `date` → `time` |

Using `getline()` for every field safely supports multi-word names, specialties, and formatted times containing spaces (e.g., `Dr. Sara Ahmed`, `Orthopedic Surgeon`, `10:30 AM`).

---

## 10. Implementation Details

The entire application is intentionally kept concise, readable, and beginner-friendly in a single source file ([`main.cpp`](main.cpp), 378 lines).

### 10.1 Core File-Handling Functions

| Function | Signature | Role |
| :--- | :--- | :--- |
| `loadPatients` | `void loadPatients(Patient list[], int *count)` | Reads up to `MAX` patient records from `patients.txt` using `getline()` |
| `savePatient` | `void savePatient(Patient *p)` | Appends one patient record (4 lines) to `patients.txt` |
| `patientExists` | `bool patientExists(string id)` | Linear search to detect duplicate Patient IDs |
| `deletePatient` | `bool deletePatient(string targetId)` | Rewrites `patients.txt` via `temp.txt`, omitting `targetId` |
| `loadDoctors` | `void loadDoctors(Doctor list[], int *count)` | Reads up to `MAX` doctor records from `doctors.txt` |
| `saveDoctor` | `void saveDoctor(Doctor *d)` | Appends one doctor record (3 lines) to `doctors.txt` |
| `doctorExists` | `bool doctorExists(string id)` | Linear search to detect duplicate Doctor IDs |
| `deleteDoctor` | `bool deleteDoctor(string targetId)` | Rewrites `doctors.txt` via `temp.txt`, omitting `targetId` |
| `loadAppointments` | `void loadAppointments(Appointment list[], int *count)` | Reads up to `MAX` appointment records from `appointments.txt` |
| `saveAppointment` | `void saveAppointment(Appointment *a)` | Appends one appointment record (6 lines) to `appointments.txt` |
| `deleteAppointment` | `bool deleteAppointment(string targetId)` | Rewrites `appointments.txt` via `temp.txt`, omitting `targetId` |

### 10.2 Programming Fundamentals Concepts Applied
- **Structures (`struct`)**: Group related attributes for `Patient`, `Doctor`, and `Appointment`.
- **Arrays (`list[MAX]`)**: Store loaded records in memory for searching, rendering, and filtering.
- **Pointers (`*count`, `*p`, `*d`, `*a`)**: Return loaded record counts by pointer and pass struct addresses (`&p`, `&d`, `&a`) to save functions using arrow notation (`p->id`).
- **Functions & Modularity**: Separate persistence helpers cleanly from Qt UI setup.
- **Loops (`while`, `for`)**: Read unknown numbers of records until EOF, search for duplicates, filter schedules, and populate table rows.
- **Conditionals (`if / else if / else`)**: Enforce non-empty input checks, numeric age bounds (`1–120`), duplicate prevention, and error feedback.
- **File Handling (`ifstream` / `ofstream`)**: Create, append, read, and safely rewrite newline-delimited `.txt` files.
- **Event-Driven Lambdas (Qt Signals & Slots)**: Connect button clicks and table row clicks (`QObject::connect`) to dynamic view refreshes (`viewPatients`, `viewDoctors`, `viewAppointments`, `viewDoctorAppointments`).

---

## 11. Sample Input and Output

### Sample Input — Patients (`patients.txt`)
| Patient ID | Patient Name | Age | Phone |
| :--- | :--- | :---: | :--- |
| `P101` | Ali Khan | `25` | `0300-1234567` |
| `P102` | Ayesha Noor | `29` | `0321-4567890` |
| `P103` | Hassan Raza | `42` | `0333-7891234` |
| `P104` | Zainab Malik | `19` | `0312-9876543` |

### Sample Input — Doctors (`doctors.txt`)
| Doctor ID | Doctor Name | Specialization |
| :--- | :--- | :--- |
| `D101` | Dr. Sara Ahmed | Cardiologist |
| `D102` | Dr. Bilal Khan | General Physician |
| `D103` | Dr. Hina Tariq | Pediatrician |
| `D104` | Dr. Usman Farooq | Orthopedic Surgeon |

### Sample Output — Booked Appointments (`appointments.txt`)
| Appt ID | Patient ID | Patient Name | Doctor | Date | Time |
| :--- | :--- | :--- | :--- | :--- | :--- |
| `A101` | `P101` | Ali Khan | Dr. Sara Ahmed (Cardiologist) | `2026-12-30` | `10:30 AM` |
| `A102` | `P102` | Ayesha Noor | Dr. Hina Tariq (Pediatrician) | `2026-12-30` | `11:15 AM` |
| `A103` | `P103` | Hassan Raza | Dr. Sara Ahmed (Cardiologist) | `2026-12-31` | `09:45 AM` |
| `A104` | `P104` | Zainab Malik | Dr. Bilal Khan (General Physician) | `2026-12-31` | `02:00 PM` |

### Sample Output — Filtered Doctor Schedule (Clicking `Dr. Sara Ahmed`)
| Appt ID | Patient ID | Patient Name | Date | Time |
| :--- | :--- | :--- | :--- | :--- |
| `A101` | `P101` | Ali Khan | `2026-12-30` | `10:30 AM` |
| `A103` | `P103` | Hassan Raza | `2026-12-31` | `09:45 AM` |

### Validation Examples
- Leaving any patient field empty → Warning dialog: `"Fill all patient fields!"`
- Entering age `0`, `150`, or `"abc"` → Warning dialog: `"Enter valid age (1-120)!"`
- Adding duplicate Patient ID `P101` → Warning dialog: `"Patient ID already exists!"`
- Clicking **Book Appointment** before selecting a patient row → Warning dialog: `"First click a patient in the table above!"`
- Adding duplicate Doctor ID `D101` → Warning dialog: `"Doctor ID already exists!"`

---

## 12. Project Screenshots

### 12.1 Home Page (Main Navigation Menu)
Clean entry screen with teal Qt Fusion styling providing quick navigation to the **Patient Page** and **Doctor Page**.

![IST Hospital System Home Page](screenshots/01_home_page.png)

### 12.2 Patient Management & Quick Appointment Booking
Displays registered patients (with `P101 - Ali Khan` selected), sample form input (`P105 - Umar Farooq`), the dynamically populated doctor dropdown, and all booked appointments.

![Patient and Appointment Page](screenshots/02_patient_appointments.png)

### 12.3 Doctor Page — Complete Appointment Schedule
Lists all registered doctors alongside the full unfiltered list of hospital appointments (`A101` through `A104`).

![Doctor Page All Appointments](screenshots/03_doctor_all_schedule.png)

### 12.4 Doctor Page — Filtered Schedule by Selected Doctor
Clicking `D101 — Dr. Sara Ahmed` immediately filters the lower table to show only her assigned appointments (`A101` and `A103`).

![Doctor Page Filtered Schedule](screenshots/04_doctor_filtered_schedule.png)

### 12.5 Flat-File Persistence Preview (`.txt` Data Files)
Shows the actual newline-delimited structure stored inside `patients.txt` (4 lines/record), `doctors.txt` (3 lines/record), and `appointments.txt` (6 lines/record).

![Flat-File Storage Preview](screenshots/05_data_files_preview.png)

---

## 13. Learning Outcomes

Through building the IST Hospital System, the following practical skills were strengthened:
- Applying C++ **structs, fixed arrays, pointers, loops, conditionals, and functions** together in a real multi-screen application.
- Designing safe **text-file CRUD operations** (`load`, `save`, `exists`, and `temp.txt`-based `delete`) using `ifstream`, `ofstream`, and `<cstdio>`.
- Building interactive desktop layouts using **Qt 6 Widgets** (`QStackedWidget`, `QGroupBox`, `QTableWidget`, `QComboBox`, `QLineEdit`, `QMessageBox`).
- Configuring and building C++ projects cross-platform with **CMake**.
- Implementing clean **input validation**, dark-mode-safe QSS styling, and intuitive UX flows (click-to-select & click-to-filter).
- Managing project documentation, screenshots, Git commits, and GitHub Pages showcase deployment.

---

## 14. Future Enhancements

- **In-Place Record Editing**: Add an **Update/Edit** button for modifying patient phone numbers, doctor specialties, or rescheduling appointments.
- **Search & Live Filtering**: Add search bars for filtering patients and appointments by name, ID, or date.
- **Unique Monotonic IDs & Conflict Detection**: Track the last assigned Appointment ID (avoiding reuse after deletions) and prevent double-booking the same doctor at the same date and time.
- **Relational Integrity / Cascade Handling**: Warn or automatically clean up appointments when a linked patient or doctor is deleted.
- **Dynamic Containers or SQLite Backend**: Migrate from `MAX = 100` arrays and `.txt` files to `std::vector` or SQLite for scalability.
- **Authentication & Billing**: Add role-based login (Receptionist / Doctor / Admin) and basic fee/receipt generation.
- **Date/Time Pickers & Column Sizing**: Replace plain text date/time inputs with `QDateEdit` / `QTimeEdit` and give the Doctor column extra width so full names display without ellipsis.

---

## 15. Conclusion

The **IST Hospital System** successfully fulfills the objectives of the **First Semester Programming Fundamentals Lab Final Project**. By combining clean C++17 file handling and core data structures (`Patient`, `Doctor`, and `Appointment` structs with arrays and pointers) with a responsive 3-page **Qt 6 Widgets** interface, the application replaces manual record keeping with an efficient, validated, and persistent desktop workflow. It demonstrates strong foundational programming skills and provides a clear foundation for future database-backed and multi-role enhancements.

---

## 16. References

1. Qt Group — *Qt 6 Widgets Documentation*: https://doc.qt.io/qt-6/qtwidgets-index.html
2. CMake — *CMake Reference Documentation*: https://cmake.org/documentation/
3. cppreference.com — *C++ Standard Library (`<fstream>`, `<string>`, `<cstdio>`)*: https://en.cppreference.com/
4. Programming Fundamentals Lab Semester Project Report Template (`PF-Lab-ProjectReport (2).pdf`), Institute of Space Technology (IST).
5. Bjarne Stroustrup — *Programming: Principles and Practice Using C++*.

---

## Project Structure

```text
IST-Hospital-System/
├── CMakeLists.txt           # CMake build configuration (C++17 + Qt6::Widgets)
├── main.cpp                 # Complete application logic & 3-page Qt 6 GUI
├── patients.txt             # Sample patient records (4 lines/record)
├── doctors.txt              # Sample doctor records (3 lines/record)
├── appointments.txt         # Sample appointment records (6 lines/record)
├── screenshots/             # Real Qt 6 UI & flat-file persistence screenshots
│   ├── 01_home_page.png
│   ├── 02_patient_appointments.png
│   ├── 03_doctor_all_schedule.png
│   ├── 04_doctor_filtered_schedule.png
│   └── 05_data_files_preview.png
├── showcase/                # Static web showcase ready for GitHub Pages / Netlify
│   ├── index.html
│   └── screenshots/
├── .gitignore               # Ignores build/ artifacts and temp.txt
└── README.md                # Full 16-section project report & documentation
```

## How to Build & Run

### Prerequisites
- **C++17 Compiler** (`g++`, `clang++`, or MSVC)
- **CMake 3.16+**
- **Qt 6 Widgets** development libraries (e.g., Ubuntu/Debian: `sudo apt install build-essential cmake qt6-base-dev`)

### Build & Launch (Linux / macOS)

```bash
git clone https://github.com/waqas-ul-hassan/IST-Hospital-System.git
cd IST-Hospital-System
cmake -S . -B build
cmake --build build -j
./build/ISTHospitalSystem
```

> **Note:** Run `./build/ISTHospitalSystem` from the **repository root directory** (not inside `build/`) so the program reads and writes `patients.txt`, `doctors.txt`, and `appointments.txt` in the project folder.

---

<div align="center">
  <strong>Created by Waqas (Waqas Ul Hassan — وقاص الحسن)</strong><br/>
  Roll No: <code>260201086</code> &nbsp;•&nbsp; GitHub: <a href="https://github.com/waqas-ul-hassan">@waqas-ul-hassan</a> &nbsp;•&nbsp; First Semester PF Lab Project
</div>
