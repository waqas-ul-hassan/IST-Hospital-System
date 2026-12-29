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

// ==================== 2. BASIC C++ FILE FUNCTIONS ====================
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
        if (list[i].id == targetId) found = true;
        else temp << list[i].id << "\n" << list[i].name << "\n" << list[i].age << "\n" << list[i].phone << "\n";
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
        if (list[i].id == targetId) found = true;
        else temp << list[i].id << "\n" << list[i].name << "\n" << list[i].specialty << "\n";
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

bool deleteAppointment(string targetId) {
    Appointment list[MAX]; int count = 0;
    loadAppointments(list, &count);
    ofstream temp("temp.txt");
    bool found = false;
    for (int i = 0; i < count; i++) {
        if (list[i].id == targetId) found = true;
        else temp << list[i].id << "\n" << list[i].patientId << "\n" << list[i].patientName << "\n"
                  << list[i].doctor << "\n" << list[i].date << "\n" << list[i].time << "\n";
    }
    temp.close(); remove("appointments.txt"); rename("temp.txt", "appointments.txt");
    return found;
}

// ==================== 3. SIMPLE QT 6 GUI ====================
int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    app.setStyle("Fusion"); // Dark-mode safe: typed text stays clearly visible

    ofstream("patients.txt", ios::app);
    ofstream("doctors.txt", ios::app);
    ofstream("appointments.txt", ios::app);

    QWidget window;
    window.setWindowTitle("IST Hospital System");
    window.resize(980, 640);
    window.setStyleSheet(
        "QWidget { background: #F0FDFA; color: #07122c; font-size: 13px; }"
        "QGroupBox { background: #FFFFFF; border: 1px solid #99F6E4; border-radius: 8px; margin-top: 10px; padding: 10px; font-weight: bold; color: #0F766E; }"
        "QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 6px; }"
        "QLineEdit, QComboBox { background: #FFFFFF; color: #0F172A; border: 1px solid #5EEAD4; border-radius: 5px; padding: 6px; }"
        "QComboBox QAbstractItemView { background: #FFFFFF; color: #0F172A; }"
        "QPushButton { background: #0F766E; color: #FFFFFF; border-radius: 5px; padding: 7px 14px; font-weight: bold; }"
        "QPushButton:hover { background: #115E59; }"
        "QPushButton#del { background: #DC2626; }"
        "QPushButton#light { background: #FFFFFF; color: #0F766E; border: 1px solid #0F766E; }"
        "QTableWidget { background: #FFFFFF; color: #0F172A; border: 1px solid #99F6E4; selection-background-color: #CCFBF1; selection-color: #0F172A; }"
        "QHeaderView::section { background: #0F766E; color: #FFFFFF; padding: 6px; font-weight: bold; }"
    );

    QStackedWidget *pages = new QStackedWidget(&window);
    QVBoxLayout *root = new QVBoxLayout(&window);
    root->addWidget(pages);

    // -------------------- PAGE 0: MAIN PAGE --------------------
    QWidget *homePage = new QWidget();
    QVBoxLayout *homeLay = new QVBoxLayout(homePage);
    homeLay->setAlignment(Qt::AlignCenter);
    homeLay->setSpacing(16);
    QLabel *mainTitle = new QLabel("IST Hospital System");
    mainTitle->setStyleSheet("font-size: 30px; font-weight: bold; color: #0F766E;");
    mainTitle->setAlignment(Qt::AlignCenter);
    QLabel *subTitle = new QLabel("Simple Patient, Doctor & Appointment Management");
    subTitle->setStyleSheet("font-size: 15px; color: #475569;");
    subTitle->setAlignment(Qt::AlignCenter);
    QPushButton *goPatient = new QPushButton("Patient Page");
    QPushButton *goDoctor  = new QPushButton("Doctor Page");
    goPatient->setMinimumSize(280, 48); goDoctor->setMinimumSize(280, 48);
    homeLay->addWidget(mainTitle); homeLay->addWidget(subTitle); homeLay->addSpacing(18);
    homeLay->addWidget(goPatient, 0, Qt::AlignCenter); homeLay->addWidget(goDoctor, 0, Qt::AlignCenter);
    pages->addWidget(homePage);

    // -------------------- PAGE 1: PATIENT & QUICK APPOINTMENT PAGE --------------------
    QWidget *patPage = new QWidget();
    QVBoxLayout *patRoot = new QVBoxLayout(patPage);
    QHBoxLayout *patTop = new QHBoxLayout();
    QPushButton *back1 = new QPushButton("Back to Home"); back1->setObjectName("light");
    QLabel *patHead = new QLabel("Patient & Appointment Page");
    patHead->setStyleSheet("font-size: 20px; font-weight: bold; color: #0F766E;");
    patTop->addWidget(back1); patTop->addSpacing(10); patTop->addWidget(patHead); patTop->addStretch();
    patRoot->addLayout(patTop);

    // Section 1: Add & View Patients
    QGroupBox *pBox = new QGroupBox("1. Patients (Add patient, then click a row below to book appointment)");
    QVBoxLayout *pLay = new QVBoxLayout(pBox);
    QHBoxLayout *pRow = new QHBoxLayout();
    QLineEdit *pId = new QLineEdit(), *pName = new QLineEdit(), *pAge = new QLineEdit(), *pPhone = new QLineEdit();
    pId->setPlaceholderText("Patient ID (P101)"); pName->setPlaceholderText("Patient Name");
    pAge->setPlaceholderText("Age");              pPhone->setPlaceholderText("Phone");
    QPushButton *pAdd = new QPushButton("Add Patient"), *pDel = new QPushButton("Delete Patient");
    pDel->setObjectName("del");
    pRow->addWidget(pId); pRow->addWidget(pName); pRow->addWidget(pAge); pRow->addWidget(pPhone);
    pRow->addWidget(pAdd); pRow->addWidget(pDel);
    QTableWidget *pTable = new QTableWidget(0, 4);
    pTable->setHorizontalHeaderLabels({"Patient ID", "Patient Name", "Age", "Phone"});
    pTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    pTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    pTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    pLay->addLayout(pRow); pLay->addWidget(pTable);

    // Section 2: Quick Book Appointment (just click patient above + pick doctor!)
    QGroupBox *aBox = new QGroupBox("2. Quick Appointment (Select patient above -> Choose Doctor -> Click Book)");
    QVBoxLayout *aLay = new QVBoxLayout(aBox);
    QHBoxLayout *aRow = new QHBoxLayout();
    QLabel *selPatient = new QLabel("Selected Patient: None");
    selPatient->setStyleSheet("font-weight: bold; color: #0F766E; padding: 4px;");
    QComboBox *aDoc = new QComboBox(); aDoc->setEditable(true);
    QLineEdit *aDate = new QLineEdit("2026-12-30"), *aTime = new QLineEdit("10:30 AM");
    QPushButton *aBook = new QPushButton("Book Appointment"), *aDel = new QPushButton("Delete Appt");
    aDel->setObjectName("del");
    aRow->addWidget(selPatient); aRow->addWidget(aDoc, 2); aRow->addWidget(aDate, 1);
    aRow->addWidget(aTime, 1); aRow->addWidget(aBook); aRow->addWidget(aDel);
    QTableWidget *aTable = new QTableWidget(0, 6);
    aTable->setHorizontalHeaderLabels({"Appt ID", "Patient ID", "Patient Name", "Doctor", "Date", "Time"});
    aTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    aTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    aTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    aLay->addLayout(aRow); aLay->addWidget(aTable);

    patRoot->addWidget(pBox, 5); patRoot->addWidget(aBox, 5);
    pages->addWidget(patPage);

    // -------------------- PAGE 2: DOCTOR PAGE (DOCTORS + SCHEDULE) --------------------
    QWidget *docPage = new QWidget();
    QVBoxLayout *docRoot = new QVBoxLayout(docPage);
    QHBoxLayout *docTop = new QHBoxLayout();
    QPushButton *back2 = new QPushButton("Back to Home"); back2->setObjectName("light");
    QLabel *docHead = new QLabel("Doctor Page & Schedule");
    docHead->setStyleSheet("font-size: 20px; font-weight: bold; color: #0F766E;");
    docTop->addWidget(back2); docTop->addSpacing(10); docTop->addWidget(docHead); docTop->addStretch();
    docRoot->addLayout(docTop);

    QGroupBox *dBox = new QGroupBox("1. Doctors (Click a doctor row to view their appointments)");
    QVBoxLayout *dLay = new QVBoxLayout(dBox);
    QHBoxLayout *dRow = new QHBoxLayout();
    QLineEdit *dId = new QLineEdit(), *dName = new QLineEdit(), *dSpec = new QLineEdit();
    dId->setPlaceholderText("Doctor ID (D101)"); dName->setPlaceholderText("Doctor Name"); dSpec->setPlaceholderText("Specialization");
    QPushButton *dAdd = new QPushButton("Add Doctor"), *dDel = new QPushButton("Delete Doctor");
    dDel->setObjectName("del");
    dRow->addWidget(dId); dRow->addWidget(dName); dRow->addWidget(dSpec); dRow->addWidget(dAdd); dRow->addWidget(dDel);
    QTableWidget *dTable = new QTableWidget(0, 3);
    dTable->setHorizontalHeaderLabels({"Doctor ID", "Doctor Name", "Specialization"});
    dTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    dTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    dTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    dLay->addLayout(dRow); dLay->addWidget(dTable);

    QGroupBox *daBox = new QGroupBox("2. Doctor's Appointments");
    QVBoxLayout *daLay = new QVBoxLayout(daBox);
    QTableWidget *dApptTable = new QTableWidget(0, 5);
    dApptTable->setHorizontalHeaderLabels({"Appt ID", "Patient ID", "Patient Name", "Date", "Time"});
    dApptTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    dApptTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    daLay->addWidget(dApptTable);

    docRoot->addWidget(dBox, 5); docRoot->addWidget(daBox, 5);
    pages->addWidget(docPage);

    // -------------------- REFRESH FUNCTIONS --------------------
    string pickedPatId = "", pickedPatName = "";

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
    auto viewDoctorAppointments = [&](string filterDoctor) {
        dApptTable->setRowCount(0);
        Appointment list[MAX]; int count = 0; loadAppointments(list, &count);
        for (int i = 0; i < count; i++) {
            if (filterDoctor == "" || list[i].doctor.find(filterDoctor) != string::npos) {
                int r = dApptTable->rowCount();
                dApptTable->insertRow(r);
                dApptTable->setItem(r, 0, new QTableWidgetItem(QString::fromStdString(list[i].id)));
                dApptTable->setItem(r, 1, new QTableWidgetItem(QString::fromStdString(list[i].patientId)));
                dApptTable->setItem(r, 2, new QTableWidgetItem(QString::fromStdString(list[i].patientName)));
                dApptTable->setItem(r, 3, new QTableWidgetItem(QString::fromStdString(list[i].date)));
                dApptTable->setItem(r, 4, new QTableWidgetItem(QString::fromStdString(list[i].time)));
            }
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
        viewDoctorAppointments("");
    };

    // -------------------- BUTTON CONNECTIONS --------------------
    QObject::connect(goPatient, &QPushButton::clicked, [&]() { viewPatients(); viewDoctors(); viewAppointments(); pages->setCurrentIndex(1); });
    QObject::connect(goDoctor,  &QPushButton::clicked, [&]() { viewDoctors(); pages->setCurrentIndex(2); });
    QObject::connect(back1, &QPushButton::clicked, [&]() { pages->setCurrentIndex(0); });
    QObject::connect(back2, &QPushButton::clicked, [&]() { pages->setCurrentIndex(0); });

    // Click patient row -> automatically selects that patient for appointment!
    QObject::connect(pTable, &QTableWidget::cellClicked, [&](int row, int) {
        if (row >= 0 && pTable->item(row, 0)) {
            pickedPatId = pTable->item(row, 0)->text().toStdString();
            pickedPatName = pTable->item(row, 1)->text().toStdString();
            selPatient->setText(QString::fromStdString("Selected: " + pickedPatId + " - " + pickedPatName));
        }
    });

    QObject::connect(pAdd, &QPushButton::clicked, [&]() {
        Patient p = {pId->text().trimmed().toStdString(), pName->text().trimmed().toStdString(),
                     pAge->text().trimmed().toStdString(), pPhone->text().trimmed().toStdString()};
        bool ok = false; int age = pAge->text().trimmed().toInt(&ok);
        if (p.id == "" || p.name == "" || p.age == "" || p.phone == "") QMessageBox::warning(&window, "Error", "Fill all patient fields!");
        else if (!ok || age < 1 || age > 120) QMessageBox::warning(&window, "Error", "Enter valid age (1-120)!");
        else if (patientExists(p.id)) QMessageBox::warning(&window, "Error", "Patient ID already exists!");
        else {
            savePatient(&p);
            pickedPatId = p.id; pickedPatName = p.name;
            selPatient->setText(QString::fromStdString("Selected: " + pickedPatId + " - " + pickedPatName));
            pId->clear(); pName->clear(); pAge->clear(); pPhone->clear();
            viewPatients();
        }
    });
    QObject::connect(pDel, &QPushButton::clicked, [&]() {
        string id = pId->text().trimmed().toStdString();
        if (id == "" && pTable->currentRow() >= 0) id = pTable->item(pTable->currentRow(), 0)->text().toStdString();
        if (id != "" && deletePatient(id)) { pId->clear(); viewPatients(); }
        else QMessageBox::warning(&window, "Error", "Select a patient or enter Patient ID to delete!");
    });

    QObject::connect(aBook, &QPushButton::clicked, [&]() {
        Appointment list[MAX]; int count = 0; loadAppointments(list, &count);
        Appointment a = {"A" + to_string(101 + count), pickedPatId, pickedPatName,
                         aDoc->currentText().trimmed().toStdString(),
                         aDate->text().trimmed().toStdString(), aTime->text().trimmed().toStdString()};
        if (a.patientId == "") QMessageBox::warning(&window, "Error", "First click a patient in the table above!");
        else if (a.doctor == "" || a.date == "" || a.time == "") QMessageBox::warning(&window, "Error", "Select Doctor, Date, and Time!");
        else { saveAppointment(&a); viewAppointments(); }
    });
    QObject::connect(aDel, &QPushButton::clicked, [&]() {
        if (aTable->currentRow() >= 0 && deleteAppointment(aTable->item(aTable->currentRow(), 0)->text().toStdString())) viewAppointments();
        else QMessageBox::warning(&window, "Error", "Click an appointment row to delete!");
    });

    QObject::connect(dAdd, &QPushButton::clicked, [&]() {
        Doctor d = {dId->text().trimmed().toStdString(), dName->text().trimmed().toStdString(), dSpec->text().trimmed().toStdString()};
        if (d.id == "" || d.name == "" || d.specialty == "") QMessageBox::warning(&window, "Error", "Fill all doctor fields!");
        else if (doctorExists(d.id)) QMessageBox::warning(&window, "Error", "Doctor ID already exists!");
        else { saveDoctor(&d); dId->clear(); dName->clear(); dSpec->clear(); viewDoctors(); }
    });
    QObject::connect(dDel, &QPushButton::clicked, [&]() {
        string id = dId->text().trimmed().toStdString();
        if (id == "" && dTable->currentRow() >= 0) id = dTable->item(dTable->currentRow(), 0)->text().toStdString();
        if (id != "" && deleteDoctor(id)) { dId->clear(); viewDoctors(); }
        else QMessageBox::warning(&window, "Error", "Select a doctor or enter Doctor ID to delete!");
    });
    QObject::connect(dTable, &QTableWidget::cellClicked, [&](int row, int) {
        if (row >= 0 && dTable->item(row, 1)) viewDoctorAppointments(dTable->item(row, 1)->text().toStdString());
    });

    viewPatients(); viewDoctors(); viewAppointments();
    window.show();
    return app.exec();
}
