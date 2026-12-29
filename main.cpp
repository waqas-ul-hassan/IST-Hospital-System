#include <QtWidgets>
#include <fstream>
#include <string>
#include <cstdio>

using namespace std;

// ==================== 1. STRUCTS & ARRAYS ====================
const int MAX = 100;

struct Patient     { string id, name, age, phone; };
struct Doctor      { string id, name, specialty; };
struct Appointment { string id, patientId, patientName, doctor, date, time; };

// ==================== 2. BASIC C++ FILE FUNCTIONS (WITH POINTERS) ====================
void loadPatients(Patient list[], int *count) {
    *count = 0;
    ifstream file("patients.txt");
    Patient t;
    while (*count < MAX && getline(file, t.id) && getline(file, t.name) &&
           getline(file, t.age) && getline(file, t.phone)) {
        list[*count] = t;
        (*count)++;
    }
}

void savePatient(Patient *p) {
    ofstream file("patients.txt", ios::app);
    file << p->id << "\n" << p->name << "\n" << p->age << "\n" << p->phone << "\n";
}

bool patientExists(string id) {
    Patient list[MAX]; int count = 0;
    loadPatients(list, &count);
    for (int i = 0; i < count; i++) if (list[i].id == id) return true;
    return false;
}

bool deletePatient(string targetId) {
    Patient list[MAX]; int count = 0;
    loadPatients(list, &count);
    ofstream temp("temp.txt");
    bool found = false;
    for (int i = 0; i < count; i++) {
        Patient *p = &list[i];
        if (p->id == targetId) found = true;
        else temp << p->id << "\n" << p->name << "\n" << p->age << "\n" << p->phone << "\n";
    }
    temp.close(); remove("patients.txt"); rename("temp.txt", "patients.txt");
    return found;
}

void loadDoctors(Doctor list[], int *count) {
    *count = 0;
    ifstream file("doctors.txt");
    Doctor t;
    while (*count < MAX && getline(file, t.id) && getline(file, t.name) && getline(file, t.specialty)) {
        list[*count] = t;
        (*count)++;
    }
}

void saveDoctor(Doctor *d) {
    ofstream file("doctors.txt", ios::app);
    file << d->id << "\n" << d->name << "\n" << d->specialty << "\n";
}

bool doctorExists(string id) {
    Doctor list[MAX]; int count = 0;
    loadDoctors(list, &count);
    for (int i = 0; i < count; i++) if (list[i].id == id) return true;
    return false;
}

bool deleteDoctor(string targetId) {
    Doctor list[MAX]; int count = 0;
    loadDoctors(list, &count);
    ofstream temp("temp.txt");
    bool found = false;
    for (int i = 0; i < count; i++) {
        Doctor *d = &list[i];
        if (d->id == targetId) found = true;
        else temp << d->id << "\n" << d->name << "\n" << d->specialty << "\n";
    }
    temp.close(); remove("doctors.txt"); rename("temp.txt", "doctors.txt");
    return found;
}

void loadAppointments(Appointment list[], int *count) {
    *count = 0;
    ifstream file("appointments.txt");
    Appointment t;
    while (*count < MAX && getline(file, t.id) && getline(file, t.patientId) &&
           getline(file, t.patientName) && getline(file, t.doctor) &&
           getline(file, t.date) && getline(file, t.time)) {
        list[*count] = t;
        (*count)++;
    }
}

void saveAppointment(Appointment *a) {
    ofstream file("appointments.txt", ios::app);
    file << a->id << "\n" << a->patientId << "\n" << a->patientName << "\n"
         << a->doctor << "\n" << a->date << "\n" << a->time << "\n";
}

bool appointmentExists(string id) {
    Appointment list[MAX]; int count = 0;
    loadAppointments(list, &count);
    for (int i = 0; i < count; i++) if (list[i].id == id) return true;
    return false;
}

bool deleteAppointment(string targetId) {
    Appointment list[MAX]; int count = 0;
    loadAppointments(list, &count);
    ofstream temp("temp.txt");
    bool found = false;
    for (int i = 0; i < count; i++) {
        Appointment *a = &list[i];
        if (a->id == targetId) found = true;
        else temp << a->id << "\n" << a->patientId << "\n" << a->patientName << "\n"
                  << a->doctor << "\n" << a->date << "\n" << a->time << "\n";
    }
    temp.close(); remove("appointments.txt"); rename("temp.txt", "appointments.txt");
    return found;
}

// ==================== 3. SIMPLE QT 6 GUI (NO CUSTOM CLASSES) ====================
int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    app.setStyle("Fusion"); // Dark-mode safe: typed text stays clearly visible

    ofstream("patients.txt", ios::app);
    ofstream("doctors.txt", ios::app);
    ofstream("appointments.txt", ios::app);

    QWidget window;
    window.setWindowTitle("IST Hospital System");
    window.resize(860, 560);
    window.setStyleSheet(
        "QWidget { background: #F0FDFA; color: #0F172A; font-size: 13px; }"
        "QLineEdit, QComboBox { background: #FFFFFF; color: #0F172A; border: 1px solid #5EEAD4; border-radius: 5px; padding: 6px; }"
        "QComboBox QAbstractItemView { background: #FFFFFF; color: #0F172A; }"
        "QPushButton { background: #0F766E; color: #FFFFFF; border-radius: 5px; padding: 8px 14px; font-weight: bold; }"
        "QPushButton:hover { background: #115E59; }"
        "QPushButton#del { background: #DC2626; }"
        "QTableWidget { background: #FFFFFF; color: #0F172A; border: 1px solid #99F6E4; }"
        "QHeaderView::section { background: #0F766E; color: #FFFFFF; padding: 6px; font-weight: bold; }"
        "QTabBar::tab { background: #CCFBF1; color: #0F172A; padding: 8px 18px; font-weight: bold; }"
        "QTabBar::tab:selected { background: #0F766E; color: #FFFFFF; }"
    );

    QVBoxLayout *mainLayout = new QVBoxLayout(&window);
    QLabel *title = new QLabel("IST Hospital System");
    title->setStyleSheet("font-size: 22px; font-weight: bold; color: #0F766E; padding: 4px;");
    QTabWidget *tabs = new QTabWidget();
    mainLayout->addWidget(title);
    mainLayout->addWidget(tabs);

    // ---------- TAB 1: PATIENTS ----------
    QWidget *pTab = new QWidget();
    QVBoxLayout *pLay = new QVBoxLayout(pTab);
    QFormLayout *pForm = new QFormLayout();
    QLineEdit *pId = new QLineEdit(), *pName = new QLineEdit(), *pAge = new QLineEdit(), *pPhone = new QLineEdit();
    pForm->addRow("Patient ID:", pId); pForm->addRow("Patient Name:", pName);
    pForm->addRow("Age:", pAge);       pForm->addRow("Phone Number:", pPhone);
    QHBoxLayout *pBtns = new QHBoxLayout();
    QPushButton *pAdd = new QPushButton("Add Patient"), *pDel = new QPushButton("Delete Patient"), *pView = new QPushButton("View Patients");
    pDel->setObjectName("del");
    pBtns->addWidget(pAdd); pBtns->addWidget(pDel); pBtns->addWidget(pView); pBtns->addStretch();
    QTableWidget *pTable = new QTableWidget(0, 4);
    pTable->setHorizontalHeaderLabels({"Patient ID", "Patient Name", "Age", "Phone Number"});
    pTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    pTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    pLay->addLayout(pForm); pLay->addLayout(pBtns); pLay->addWidget(pTable);
    tabs->addTab(pTab, "Patients");

    // ---------- TAB 2: DOCTORS ----------
    QWidget *dTab = new QWidget();
    QVBoxLayout *dLay = new QVBoxLayout(dTab);
    QFormLayout *dForm = new QFormLayout();
    QLineEdit *dId = new QLineEdit(), *dName = new QLineEdit(), *dSpec = new QLineEdit();
    dForm->addRow("Doctor ID:", dId); dForm->addRow("Doctor Name:", dName); dForm->addRow("Specialization:", dSpec);
    QHBoxLayout *dBtns = new QHBoxLayout();
    QPushButton *dAdd = new QPushButton("Add Doctor"), *dDel = new QPushButton("Delete Doctor"), *dView = new QPushButton("View Doctors");
    dDel->setObjectName("del");
    dBtns->addWidget(dAdd); dBtns->addWidget(dDel); dBtns->addWidget(dView); dBtns->addStretch();
    QTableWidget *dTable = new QTableWidget(0, 3);
    dTable->setHorizontalHeaderLabels({"Doctor ID", "Doctor Name", "Specialization"});
    dTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    dTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    dLay->addLayout(dForm); dLay->addLayout(dBtns); dLay->addWidget(dTable);
    tabs->addTab(dTab, "Doctors");

    // ---------- TAB 3: APPOINTMENTS ----------
    QWidget *aTab = new QWidget();
    QVBoxLayout *aLay = new QVBoxLayout(aTab);
    QFormLayout *aForm = new QFormLayout();
    QLineEdit *aId = new QLineEdit(), *aPid = new QLineEdit(), *aPname = new QLineEdit(), *aDate = new QLineEdit(), *aTime = new QLineEdit();
    QComboBox *aDoc = new QComboBox(); aDoc->setEditable(true);
    aForm->addRow("Appointment ID:", aId); aForm->addRow("Patient ID:", aPid); aForm->addRow("Patient Name:", aPname);
    aForm->addRow("Doctor Name:", aDoc);   aForm->addRow("Date:", aDate);      aForm->addRow("Time:", aTime);
    QHBoxLayout *aBtns = new QHBoxLayout();
    QPushButton *aBook = new QPushButton("Book Appointment"), *aDel = new QPushButton("Delete Appointment"), *aView = new QPushButton("View Appointments");
    aDel->setObjectName("del");
    aBtns->addWidget(aBook); aBtns->addWidget(aDel); aBtns->addWidget(aView); aBtns->addStretch();
    QTableWidget *aTable = new QTableWidget(0, 6);
    aTable->setHorizontalHeaderLabels({"Appt ID", "Patient ID", "Patient Name", "Doctor", "Date", "Time"});
    aTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    aTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    aLay->addLayout(aForm); aLay->addLayout(aBtns); aLay->addWidget(aTable);
    tabs->addTab(aTab, "Appointments");

    // ---------- VIEW ACTIONS ----------
    auto viewPatients = [&]() {
        pTable->setRowCount(0);
        Patient list[MAX]; int count = 0; loadPatients(list, &count);
        for (int i = 0; i < count; i++) {
            pTable->insertRow(i);
            pTable->setItem(i, 0, new QTableWidgetItem(QString::fromStdString(list[i].id)));
            pTable->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(list[i].name)));
            pTable->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(list[i].age)));
            pTable->setItem(i, 3, new QTableWidgetItem(QString::fromStdString(list[i].phone)));
        }
    };
    auto viewDoctors = [&]() {
        dTable->setRowCount(0); aDoc->clear();
        Doctor list[MAX]; int count = 0; loadDoctors(list, &count);
        for (int i = 0; i < count; i++) {
            dTable->insertRow(i);
            dTable->setItem(i, 0, new QTableWidgetItem(QString::fromStdString(list[i].id)));
            dTable->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(list[i].name)));
            dTable->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(list[i].specialty)));
            aDoc->addItem(QString::fromStdString(list[i].name + " (" + list[i].specialty + ")"));
        }
    };
    auto viewAppointments = [&]() {
        aTable->setRowCount(0);
        Appointment list[MAX]; int count = 0; loadAppointments(list, &count);
        for (int i = 0; i < count; i++) {
            aTable->insertRow(i);
            aTable->setItem(i, 0, new QTableWidgetItem(QString::fromStdString(list[i].id)));
            aTable->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(list[i].patientId)));
            aTable->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(list[i].patientName)));
            aTable->setItem(i, 3, new QTableWidgetItem(QString::fromStdString(list[i].doctor)));
            aTable->setItem(i, 4, new QTableWidgetItem(QString::fromStdString(list[i].date)));
            aTable->setItem(i, 5, new QTableWidgetItem(QString::fromStdString(list[i].time)));
        }
    };

    // ---------- BUTTON CLICKS ----------
    QObject::connect(pView, &QPushButton::clicked, viewPatients);
    QObject::connect(pAdd, &QPushButton::clicked, [&]() {
        Patient p = {pId->text().trimmed().toStdString(), pName->text().trimmed().toStdString(),
                     pAge->text().trimmed().toStdString(), pPhone->text().trimmed().toStdString()};
        bool ok = false; int age = pAge->text().trimmed().toInt(&ok);
        if (p.id == "" || p.name == "" || p.age == "" || p.phone == "") QMessageBox::warning(&window, "Error", "Fill all fields!");
        else if (!ok || age < 1 || age > 120) QMessageBox::warning(&window, "Error", "Enter valid age (1-120)!");
        else if (patientExists(p.id)) QMessageBox::warning(&window, "Error", "Patient ID already exists!");
        else { savePatient(&p); pId->clear(); pName->clear(); pAge->clear(); pPhone->clear(); viewPatients(); }
    });
    QObject::connect(pDel, &QPushButton::clicked, [&]() {
        string id = pId->text().trimmed().toStdString();
        if (id == "" && pTable->currentRow() >= 0) id = pTable->item(pTable->currentRow(), 0)->text().toStdString();
        if (id != "" && deletePatient(id)) { pId->clear(); viewPatients(); }
        else QMessageBox::warning(&window, "Error", "Patient ID not found!");
    });
    QObject::connect(dView, &QPushButton::clicked, viewDoctors);
    QObject::connect(dAdd, &QPushButton::clicked, [&]() {
        Doctor d = {dId->text().trimmed().toStdString(), dName->text().trimmed().toStdString(), dSpec->text().trimmed().toStdString()};
        if (d.id == "" || d.name == "" || d.specialty == "") QMessageBox::warning(&window, "Error", "Fill all fields!");
        else if (doctorExists(d.id)) QMessageBox::warning(&window, "Error", "Doctor ID already exists!");
        else { saveDoctor(&d); dId->clear(); dName->clear(); dSpec->clear(); viewDoctors(); }
    });
    QObject::connect(dDel, &QPushButton::clicked, [&]() {
        string id = dId->text().trimmed().toStdString();
        if (id == "" && dTable->currentRow() >= 0) id = dTable->item(dTable->currentRow(), 0)->text().toStdString();
        if (id != "" && deleteDoctor(id)) { dId->clear(); viewDoctors(); }
        else QMessageBox::warning(&window, "Error", "Doctor ID not found!");
    });
    QObject::connect(aView, &QPushButton::clicked, viewAppointments);
    QObject::connect(aBook, &QPushButton::clicked, [&]() {
        Appointment a = {aId->text().trimmed().toStdString(), aPid->text().trimmed().toStdString(),
                         aPname->text().trimmed().toStdString(), aDoc->currentText().trimmed().toStdString(),
                         aDate->text().trimmed().toStdString(), aTime->text().trimmed().toStdString()};
        if (a.id == "" || a.patientId == "" || a.patientName == "" || a.doctor == "" || a.date == "" || a.time == "")
            QMessageBox::warning(&window, "Error", "Fill all fields!");
        else if (appointmentExists(a.id)) QMessageBox::warning(&window, "Error", "Appointment ID already exists!");
        else if (!patientExists(a.patientId)) QMessageBox::warning(&window, "Error", "Patient ID not found! Add patient first.");
        else { saveAppointment(&a); aId->clear(); aPid->clear(); aPname->clear(); aDate->clear(); aTime->clear(); viewAppointments(); }
    });
    QObject::connect(aDel, &QPushButton::clicked, [&]() {
        string id = aId->text().trimmed().toStdString();
        if (id == "" && aTable->currentRow() >= 0) id = aTable->item(aTable->currentRow(), 0)->text().toStdString();
        if (id != "" && deleteAppointment(id)) { aId->clear(); viewAppointments(); }
        else QMessageBox::warning(&window, "Error", "Appointment ID not found!");
    });

    viewPatients(); viewDoctors(); viewAppointments();
    window.show();
    return app.exec();
}
