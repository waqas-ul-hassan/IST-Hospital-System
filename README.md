# IST Hospital System 🏥

A hospital management application originally built in **C++17 and Qt 6 (Widgets)** (April–May 2026), adapted and extended for **IST Hospital System** (Institute of Space Technology) with `PKR` billing, updated staff data, deployment configuration, and a standalone static **Web Edition** (`web/`).

---

## Project Development Timeline

This repository preserves its full Git commit history across both its original development phase and recent updates:

| Period | Commits | Summary |
|---|---|---|
| **Apr 6 – Apr 7, 2026** | `6dc5b49` – `c9f1791` | Initial repository setup and module layout (`HospitalSystem`, `ClinicsAndDoctors`, `PatientRecords`, `AppointmentSystem`, `FinancialSystem`) by original author Zeyad Waled. |
| **May 4, 2026** | `e785c78` – `a2d82cd` | Complete C++17 / Qt 6 Widgets desktop implementation, custom data structures, `.txt` file persistence, UI screenshots, MIT license, and `DOC/HMS Documentation.pdf`. |
| **Dec 10, 2026 (11:34–12:26 PKT)** | `d54f938`, `175c64a` | Adapted for **IST Hospital System**: updated application title/branding, converted billing display currency from `EGP` to `PKR` (keeping numeric prices unchanged), updated doctor `1003` to `Dr. Waqas ul hassan`, and updated documentation. |
| **Dec 10, 2026 (15:49–16:05 PKT)** | `1d52b87`, `fee2aac`, `9f87187` | Added Docker/noVNC container files (`Dockerfile`, `start.sh`, `.dockerignore`) and a matching client-side static web version (`web/`) for free browser hosting. |

> **About GitHub timestamps:** GitHub's file browser shows the timestamp of the *last commit that touched each individual file or folder*. Files untouched since May 2026 (such as `LICENSE`, `.gitignore`, `AppointmentSystem/`, `ClinicsAndDoctors/`, `DOC/`, and `screenshots/`) display ages from months ago, while files modified or added on December 10, 2026 (`doctors.txt`, `HospitalSystem/`, `PatientRecords/`, `FinancialSystem/`, `web/`, and `README.md`) display recent timestamps.

---

## Two Editions in This Repository

| Aspect | Desktop App (Original Core) | Web Edition (`web/`, Dec 2026) |
|---|---|---|
| **Technology** | C++17 + Qt 6 Widgets (`qmake`) | HTML5 + CSS3 + Vanilla JavaScript |
| **Location** | `HospitalSystem/`, `PatientRecords/`, `AppointmentSystem/`, `FinancialSystem/`, `ClinicsAndDoctors/` | `web/` (`index.html`, `styles.css`, `app.js`) |
| **Persistence** | Local text files (`doctors.txt`, `patient.txt`, `mr.txt`, `financial_records.txt`) | Browser `localStorage` (with **Reset Demo Data** control) |
| **How to Access** | Build and run locally with Qt 6 | Live Space: [IST Hospital System on Hugging Face](https://huggingface.co/spaces/Waqashasanist/IST-Hospital-System) ([direct app](https://waqashasanist-ist-hospital-system.static.hf.space)) |

---

## Features (5 Modules)

Both the C++/Qt 6 desktop application and the `web/` edition implement the same five hospital management views:

- **Dashboard** — Live KPI summary cards (Total Patients, Today's Appointments, Revenue in `PKR`, Doctors On Duty), quick-action shortcuts (`+ Book Appointment`, `New Bill`), and Today's Appointments table with status badges.
- **Appointments** — Book appointments by patient name, doctor, date, and time; auto-populates the clinic from the selected doctor's specialization; checks doctor time-slot conflicts before booking; displays the selected doctor's daily schedule and full appointment list.
- **Patients** — Searchable patient list, add/edit patient modal dialogs (with optional insurance selection), patient summary card, and chronological Medical Records Timeline linked to doctor IDs and clinics.
- **Financial & Billing** — Fixed clinic consultation pricing (**ENT**: `500 PKR`, **Dermatology**: `600 PKR`, **Cardiology**: `1,000 PKR`), automatic insurance coverage calculation (**AXA**: `80%`, **Metlife**: `70%`, **Allianz**: `90%`), card validation (cardholder name, `8+` digit card number, `3+` digit CVV, cleared after processing), billing breakdown, recent billing table, and revenue KPI totals.
- **Doctors Schedule** — 7-day weekly shift calendar (`Friday`–`Thursday`), Available Doctors panel, and dialogs to add a doctor to selected days or remove a doctor from a day's shift.

---

## Tech Stack

### Desktop Application (Original Core)
- **Language:** C++17
- **GUI Framework:** Qt 6 (`core`, `gui`, `widgets`)
- **Build System:** `qmake` (`HospitalSystem/AlNoorHospital.pro`)
- **Data Storage:** Plain structured text files (`doctors.txt`, `patient.txt`, `mr.txt`, `financial_records.txt`)

### Web Edition (`web/`)
- **Frontend:** HTML5, CSS3, Vanilla JavaScript (ES6+)
- **Storage:** Browser `localStorage`

---

## Repository Structure

```text
IST-Hospital-System/
│
├── HospitalSystem/                  # Desktop app entry point, window shell & unified backend (Qt 6)
│   ├── AlNoorHospital.pro           # qmake project file (TARGET = AlNoorHospital)
│   ├── backend.h                    # Unified header used by all compiled Qt pages
│   ├── main.cpp                     # Sets QApplication metadata ("IST Hospital System")
│   ├── mainwindow.h / .cpp          # Sidebar navigation, styling, fallback data & page switching
│   └── resources.qrc
│
├── AppointmentSystem/
│   ├── appointmentspage.h / .cpp    # Appointment booking UI, conflict check & schedule tables
│   └── Queue_backend.h              # Standalone module header from original development
│
├── ClinicsAndDoctors/
│   ├── schedulepage.h / .cpp        # Weekly doctor schedule UI & shift management dialogs
│   └── Doctors&Clinicsbackend.h     # Standalone module header from original development
│
├── FinancialSystem/
│   ├── financialpage.h / .cpp       # PKR billing, insurance calculation & payment form UI
│   └── Financebackend.h             # Standalone module header from original development
│
├── PatientRecords/
│   ├── dashboardpage.h / .cpp       # KPI cards (including Revenue in PKR) & today's appointments
│   ├── patientspage.h / .cpp        # Patient directory, search, modals & medical timeline UI
│   └── Patientbackend.h             # Standalone module header from original development
│
├── web/                             # Static web edition (added Dec 10, 2026)
│   ├── index.html
│   ├── styles.css
│   └── app.js
│
├── DOC/
│   └── HMS Documentation.pdf        # Original project documentation PDF (May 2026)
├── screenshots/                     # Original UI screenshots (May 2026)
├── Dockerfile                       # Container setup (Xvfb + Openbox + x11vnc + noVNC, Dec 2026)
├── start.sh                         # Container entrypoint script (Dec 2026)
├── .dockerignore
├── doctors.txt                      # Initial doctor list (includes 1003,Dr. Waqas ul hassan,ENT)
├── patient.txt                      # Initial patient list
├── mr.txt                           # Medical records data file
├── LICENSE                          # MIT License
└── README.md
```

---

## How to Run

### 1. Desktop Application (C++ / Qt 6)

**Requirements:** Qt 6 (`qt6-base-dev` / Qt Widgets), `qmake6` (or Qt Creator), and a C++17 compiler (`g++` / MSVC).

```bash
git clone https://github.com/waqas-ul-hassan/IST-Hospital-System.git
cd IST-Hospital-System
```

Because `HospitalSystem/AlNoorHospital.pro` references all `.cpp` and `.h` files relative to a single build directory, gather the active Qt sources into `build/` (ignored by `.gitignore`), build, and run from the repository root so the app reads `doctors.txt`, `patient.txt`, and `mr.txt`:

```bash
mkdir -p build
cp HospitalSystem/* \
   PatientRecords/dashboardpage.* PatientRecords/patientspage.* \
   AppointmentSystem/appointmentspage.* \
   FinancialSystem/financialpage.* \
   ClinicsAndDoctors/schedulepage.* build/
(cd build && qmake6 AlNoorHospital.pro && make -j"$(nproc)")
./build/AlNoorHospital
```

*(In Qt Creator on Windows/Linux, you can also open `AlNoorHospital.pro` with the page `.h`/`.cpp` files and `backend.h` in the project build directory, or configure a shadow build and set the working directory to the repository root.)*

### 2. Web Edition (`web/`)

- **Live Hosted App:** https://waqashasanist-ist-hospital-system.static.hf.space (Space page: https://huggingface.co/spaces/Waqashasanist/IST-Hospital-System)
- **Run Locally:**

```bash
cd web
python3 -m http.server 8000
# Open http://localhost:8000 in your browser
```

---

## Data File Formats

`doctors.txt` — `ID,Name,Specialization`
```csv
1001,Dr. Samy Abdullah,ENT
1003,Dr. Waqas ul hassan,ENT
1007,Dr. Sherif Mahmoud,Cardiology
```

`patient.txt` — `ID,Name,Age,InsuranceProvider`
```csv
P-101,Basma,20,AXA
P-102,Adam,19,AXA
P-103,Mai,19,Allianz
P-104,Zeyad waleed,21,Allianz
```

`mr.txt` — `RecordID,PatientID,Date,Clinic,Diagnosis,DoctorID`
```csv
REC-201,P-101,2026-04-09,ENT,Ear Infection,1001
```

If these files are absent at startup, the desktop application loads built-in fallback sample doctors (`1001`–`1008`) and sample patients (`P-101`–`P-104`).

---

## Original UI Screenshots

> *Note: The screenshots below capture the original April–May 2026 UI layout before the December 2026 IST Hospital System / PKR branding updates.*

![Dashboard](screenshots/Dashboard.png)
![Appointments](screenshots/appointments.png)
![Patients](screenshots/patients.png)
![Financial](screenshots/financial.png)
![Schedule](screenshots/schedule.png)

---

## Credits & Attribution

- **Original C++ / Qt 6 Project (MIT License, April–May 2026):** Developed as a Data Structures course project at the Egyptian Chinese University (ECU), Faculty of Software Engineering:
  - Zeyad Waleed Amin ([@Zeyad-101](https://github.com/Zeyad-101))
  - Mai Ahmed Khalaf ([@MaiKhalaf](https://github.com/MaiKhalaf))
  - Adam Tamer Ghobashy ([@Adam-Ghobashy](https://github.com/Adam-Ghobashy))
  - Basma Mohamed Ibrahim ([@basmamohamedd0](https://github.com/basmamohamedd0))
  - Hazem Mohamed Hmady ([@hazemMo7amed](https://github.com/hazemMo7amed))
  - Judy Ehab Abdelmagied
  - Maha Mohamed Nasr ([@mahhanasr](https://github.com/mahhanasr))
  - Original Figma UI prototype: [View Figma Design](https://www.figma.com/make/OaFT4mH0KySLfhhEsafaQL/Untitled?t=U76pxIBsgvBBZMpF-1&preview-route=%2Fpatients)
- **IST Adaptation, Hosting & Web Edition (December 2026):** Adapted for **IST Hospital System** (Institute of Space Technology, Faculty of Software Engineering) with `PKR` billing, updated staff data, deployment configuration, and the static web edition (`web/`).

---

## Notes & Limitations

- The current codebase operates as a **single-user session** with direct access to all five views (no login screen or role-based access enforcement is implemented in code).
- Appointment booking checks whether the selected doctor already has an appointment at the selected time slot; it does not block a patient from booking two different doctors at the same time.
- Card numbers and CVV inputs are cleared immediately after payment processing and are never written to disk or `localStorage`.
- On the desktop app, edits save on write operations (`patient.txt`, `mr.txt`, `financial_records.txt`); in the web edition, data persists only in the current browser's `localStorage`.
