/* MediCore: Smart Hospital Management System - CSC113 PF Lab, IoBM */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* ===== Section A: Shared Constants ===== */

#define MAX_PATIENTS      100
#define MAX_DOCTORS       50
#define MAX_APPOINTMENTS  200
#define MAX_VISITS        200
#define MAX_BILLS         200

#define NAME_LEN      50
#define CONTACT_LEN   20
#define ADDRESS_LEN   100
#define TEXT_LEN      100
#define DAYS_LEN      50
#define SLOTS_LEN     50
#define DATE_LEN      12
#define TIME_LEN      8
#define STATUS_LEN    12

#define MIN_AGE           0
#define MAX_AGE           120
#define MIN_CONTACT_DIGITS 7
#define MAX_CONTACT_DIGITS 15

#define FIRST_PATIENT_ID      1001
#define FIRST_DOCTOR_ID       2001
#define FIRST_APPOINTMENT_ID  3001
#define FIRST_VISIT_ID        4001
#define FIRST_BILL_ID         5001

#define LINE_WIDTH  76

#define PATIENT_FILE      "patients.txt"
#define DOCTOR_FILE       "doctors.txt"
#define APPOINTMENT_FILE  "appointments.txt"
#define VISIT_FILE        "visits.txt"
#define BILL_FILE         "bills.txt"

/* ===== Section B: Shared Structures ===== */

typedef struct {
    int  id;
    char name[NAME_LEN];
    int  age;
    char contact[CONTACT_LEN];
    char address[ADDRESS_LEN];
} Patient;

typedef struct {
    int   id;
    char  name[NAME_LEN];
    char  specialty[NAME_LEN];
    char  department[NAME_LEN];
    char  contact[CONTACT_LEN];
    float fee;
    char  workingDays[DAYS_LEN];
    char  timeSlots[SLOTS_LEN];
} Doctor;

typedef struct {
    int  id;
    int  patientId;
    int  doctorId;
    char date[DATE_LEN];
    char time[TIME_LEN];
    char reason[TEXT_LEN];
    char status[STATUS_LEN];
} Appointment;

typedef struct {
    int  id;
    int  patientId;
    int  doctorId;
    char date[DATE_LEN];
    char diagnosis[TEXT_LEN];
    char notes[TEXT_LEN];
} Visit;

typedef struct {
    int   id;
    int   patientId;
    int   doctorId;
    char  date[DATE_LEN];
    float consultationFee;
    float labCharges;
    float medicineCharges;
    float otherCharges;
    float total;
    char  status[STATUS_LEN];
} Bill;

/* ===== Section C: Shared Global Arrays and Counters ===== */

Patient     patients[MAX_PATIENTS];
int         patientCount = 0;
int         nextPatientId = FIRST_PATIENT_ID;

Doctor      doctors[MAX_DOCTORS];
int         doctorCount = 0;
int         nextDoctorId = FIRST_DOCTOR_ID;

Appointment appointments[MAX_APPOINTMENTS];
int         appointmentCount = 0;
int         nextAppointmentId = FIRST_APPOINTMENT_ID;

Visit       visits[MAX_VISITS];
int         visitCount = 0;
int         nextVisitId = FIRST_VISIT_ID;

Bill        bills[MAX_BILLS];
int         billCount = 0;
int         nextBillId = FIRST_BILL_ID;

/* ===== Section D: Function Prototypes ===== */

/* ---- Member 1: Muhammad Faiq Mughal (screen helpers, doctors, schedule, main) ---- */
void printLine(char symbol);
void printTitle(char title[]);
void printSuccess(char message[]);
void printError(char message[]);
void pressEnterToContinue(void);
void printBanner(void);
void showMainMenu(void);
int  findDoctorIndex(int id);
char *getDoctorName(int id);
void printDoctorTableHeader(void);
void printDoctorRow(Doctor *d);
void addDoctor(void);
void viewAllDoctors(void);
void searchDoctorById(void);
void searchDoctorByName(void);
void updateDoctor(void);
void deleteDoctor(void);
void doctorMenu(void);
void viewAllSchedules(void);
void viewDoctorSchedule(void);
void updateDoctorSchedule(void);
void findDoctorsByDay(void);
void scheduleMenu(void);

/* ---- Member 2: Anoushay Owais (input/validation, patients, visit records) ---- */
void  clearInputBuffer(void);
int   readInt(char prompt[]);
int   readIntInRange(char prompt[], int min, int max);
float readPositiveFloat(char prompt[]);
void  readText(char prompt[], char text[], int size);
void  readContact(char prompt[], char contact[]);
int   isValidDate(char date[]);
void  readDate(char prompt[], char date[]);
int   isValidTime(char time[]);
void  readTime(char prompt[], char time[]);
int   readYesNo(char prompt[]);
int   findPatientIndex(int id);
char *getPatientName(int id);
void  printPatientTableHeader(void);
void  printPatientRow(Patient *p);
void  addPatient(void);
void  viewAllPatients(void);
void  searchPatientById(void);
void  searchPatientByName(void);
void  updatePatient(void);
void  deletePatient(void);
void  patientMenu(void);
void  addVisitRecord(void);
void  viewAllVisits(void);
void  viewPatientVisitHistory(void);
void  visitMenu(void);

/* ---- Member 3: Abdullah Abbasi (appointments, file handling) ---- */
int  findAppointmentIndex(int id);
int  isDoctorBusy(int doctorId, char date[], char time[]);
int  patientHasActiveAppointments(int patientId);
int  doctorHasActiveAppointments(int doctorId);
void printAppointmentTableHeader(void);
void printAppointmentRow(Appointment *a);
void bookAppointment(void);
void viewAllAppointments(void);
void rescheduleAppointment(void);
void cancelAppointment(void);
void appointmentMenu(void);
void savePatients(void);
void saveDoctors(void);
void saveAppointments(void);
void saveVisits(void);
void saveBills(void);
void saveAllData(void);
int  loadPatients(void);
int  loadDoctors(void);
int  loadAppointments(void);
int  loadVisits(void);
int  loadBills(void);
int  loadAllData(void);
void fileMenu(void);

/* ---- Member 4: Zohaib Ahmar (billing, search, reports, sorting, sample data) ---- */
int  findBillIndex(int id);
void calculateBillTotal(Bill *b);
void printItemizedBill(Bill *b);
void createBill(void);
void viewAllBills(void);
void viewBillById(void);
void updatePaymentStatus(void);
void billingMenu(void);
int  containsIgnoreCase(char text[], char word[]);
void searchDoctorsBySpecialty(void);
void showAppointmentsForPatient(void);
void showAppointmentsForDoctor(void);
void searchMenu(void);
void hospitalSummaryReport(void);
void billingSummaryReport(void);
void doctorWorkloadReport(void);
void sortedPatientReport(void);
void sortedDoctorFeeReport(void);
void reportsMenu(void);
void loadSampleData(void);

/* ===== Main program (Member 1: Muhammad Faiq Mughal) ===== */

int main(void)
{
    int choice;

    printBanner();

    if (loadAllData() == 1) {
        printSuccess("Saved records loaded from files.");
    } else {
        loadSampleData();
        printSuccess("No saved files found. Demo data loaded.");
    }
    pressEnterToContinue();

    do {
        showMainMenu();
        choice = readIntInRange("  Enter your choice (0-9): ", 0, 9);

        switch (choice) {
            case 1: patientMenu();     break;
            case 2: doctorMenu();      break;
            case 3: scheduleMenu();    break;
            case 4: appointmentMenu(); break;
            case 5: visitMenu();       break;
            case 6: billingMenu();     break;
            case 7: searchMenu();      break;
            case 8: reportsMenu();     break;
            case 9: fileMenu();        break;
            case 0:
                saveAllData();
                printf("\n");
                printLine('=');
                printf("  Thank you for using MediCore. Stay healthy!\n");
                printLine('=');
                break;
        }
    } while (choice != 0);

    return 0;
}

/* ===== Member 1: Muhammad Faiq Mughal - Screen helpers and main menu ===== */

void printLine(char symbol)
{
    int i;
    printf("  ");
    for (i = 0; i < LINE_WIDTH; i++) {
        printf("%c", symbol);
    }
    printf("\n");
}

void printTitle(char title[])
{
    printf("\n  +--------------------------------------------------------------------------+\n");
    printf("  |  %-72s|\n", title);
    printf("  +--------------------------------------------------------------------------+\n");
}

void printSuccess(char message[])
{
    printf("\n  [OK] %s\n", message);
}

void printError(char message[])
{
    printf("\n  [!] %s\n", message);
}

void pressEnterToContinue(void)
{
    printf("\n  Press Enter to continue...");
    clearInputBuffer();
}

void printBanner(void)
{
    printf("\n");
    printLine('=');
    printf("\n");
    printf("                              M E D I C O R E\n");
    printf("\n");
    printf("              S M A R T   H O S P I T A L   M A N A G E M E N T\n");
    printf("\n");
    printf("        Patients  |  Doctors  |  Appointments  |  Visits  |  Billing\n");
    printf("\n");
    printLine('=');
    printf("     Programming Fundamentals Lab (CSC113)  |  IoBM  |  Fictional data\n");
    printLine('=');
}

void showMainMenu(void)
{
    printTitle("MEDICORE HOSPITAL  -  MAIN MENU");
    printf("  |  %-35s%-37s|\n", "1. Patient Management",              "6. Billing Management");
    printf("  |  %-35s%-37s|\n", "2. Doctor Management",               "7. Search Records");
    printf("  |  %-35s%-37s|\n", "3. Doctor Schedule & Availability",  "8. Hospital Reports");
    printf("  |  %-35s%-37s|\n", "4. Appointment Management",          "9. Save / Load Records");
    printf("  |  %-35s%-37s|\n", "5. Medical Visit Records",           "0. Exit");
    printf("  +--------------------------------------------------------------------------+\n");
    printf("  Patients: %d   Doctors: %d   Appointments: %d   Visits: %d   Bills: %d\n",
           patientCount, doctorCount, appointmentCount, visitCount, billCount);
}

/* ===== Member 1: Muhammad Faiq Mughal - Doctor Management ===== */

int findDoctorIndex(int id)
{
    for (int i = 0; i < doctorCount; i++) {
        if (doctors[i].id == id) {
            return i;
        }
    }
    return -1;
}

char *getDoctorName(int id)
{
    int index = findDoctorIndex(id);

    if (index == -1) {
        return "(removed)";
    }
    return doctors[index].name;
}

void printDoctorTableHeader(void)
{
    printf("\n  %-5s %-19s %-13s %-13s %-12s %8s\n",
           "ID", "Name", "Specialty", "Department", "Contact", "Fee(Rs)");
    printLine('-');
}

void printDoctorRow(Doctor *d)
{
    printf("  %-5d %-19.19s %-13.13s %-13.13s %-12.12s %8.2f\n",
           d->id, d->name, d->specialty, d->department, d->contact, d->fee);
}

void addDoctor(void)
{
    Doctor newDoctor;

    printTitle("ADD NEW DOCTOR");

    if (doctorCount >= MAX_DOCTORS) {
        printError("Doctor list is full. Cannot add more doctors.");
        return;
    }

    newDoctor.id = nextDoctorId;
    printf("  Doctor ID (auto): %d\n\n", newDoctor.id);

    readText("  Full name        : ", newDoctor.name, NAME_LEN);
    readText("  Specialty        : ", newDoctor.specialty, NAME_LEN);
    readText("  Department       : ", newDoctor.department, NAME_LEN);
    readContact("  Contact number   : ", newDoctor.contact);
    newDoctor.fee = readPositiveFloat("  Consultation fee : Rs. ");
    readText("  Working days (e.g. Mon, Wed, Fri) : ", newDoctor.workingDays, DAYS_LEN);
    readText("  Time slots   (e.g. 09:00-13:00)   : ", newDoctor.timeSlots, SLOTS_LEN);

    doctors[doctorCount] = newDoctor;
    doctorCount++;
    nextDoctorId++;

    printSuccess("Doctor registered successfully.");
    printf("       Dr. %s has been given ID %d.\n", newDoctor.name, newDoctor.id);
}

void viewAllDoctors(void)
{
    printTitle("ALL DOCTORS");

    if (doctorCount == 0) {
        printError("No doctors registered yet.");
        return;
    }

    printDoctorTableHeader();
    for (int i = 0; i < doctorCount; i++) {
        printDoctorRow(&doctors[i]);
    }
    printLine('-');
    printf("  Total doctors: %d\n", doctorCount);
}

void searchDoctorById(void)
{
    int id, index;

    printTitle("SEARCH DOCTOR BY ID");
    id = readInt("  Enter doctor ID: ");
    index = findDoctorIndex(id);

    if (index == -1) {
        printError("No doctor found with this ID.");
        return;
    }

    printDoctorTableHeader();
    printDoctorRow(&doctors[index]);
    printf("\n  Working days : %s\n", doctors[index].workingDays);
    printf("  Time slots   : %s\n", doctors[index].timeSlots);
}

void searchDoctorByName(void)
{
    char word[NAME_LEN];
    int found = 0;

    printTitle("SEARCH DOCTOR BY NAME");
    readText("  Enter name or part of name: ", word, NAME_LEN);

    for (int i = 0; i < doctorCount; i++) {
        if (containsIgnoreCase(doctors[i].name, word)) {
            if (found == 0) {
                printDoctorTableHeader();
            }
            printDoctorRow(&doctors[i]);
            found++;
        }
    }

    if (found == 0) {
        printError("No doctor matches that name.");
    } else {
        printf("\n  %d doctor(s) found.\n", found);
    }
}

void updateDoctor(void)
{
    int id, index, choice;
    Doctor *d;

    printTitle("UPDATE DOCTOR");
    id = readInt("  Enter doctor ID: ");
    index = findDoctorIndex(id);

    if (index == -1) {
        printError("No doctor found with this ID.");
        return;
    }

    d = &doctors[index];

    printDoctorTableHeader();
    printDoctorRow(d);

    printf("\n  What would you like to update?\n");
    printf("  1. Name\n  2. Specialty\n  3. Department\n  4. Contact\n  5. Consultation fee\n  0. Cancel\n");
    choice = readIntInRange("  Enter choice: ", 0, 5);

    switch (choice) {
        case 1: readText("  New name: ", d->name, NAME_LEN); break;
        case 2: readText("  New specialty: ", d->specialty, NAME_LEN); break;
        case 3: readText("  New department: ", d->department, NAME_LEN); break;
        case 4: readContact("  New contact: ", d->contact); break;
        case 5: d->fee = readPositiveFloat("  New fee: Rs. "); break;
        case 0: printf("\n  Update cancelled.\n"); return;
    }

    printSuccess("Doctor record updated.");
}

void deleteDoctor(void)
{
    int id, index;

    printTitle("DELETE DOCTOR");
    id = readInt("  Enter doctor ID: ");
    index = findDoctorIndex(id);

    if (index == -1) {
        printError("No doctor found with this ID.");
        return;
    }

    if (doctorHasActiveAppointments(id)) {
        printError("This doctor still has booked appointments.");
        printf("      Cancel or reschedule them first.\n");
        return;
    }

    printf("\n  Doctor: Dr. %s (%s)\n", doctors[index].name, doctors[index].specialty);
    if (readYesNo("  Are you sure you want to delete this doctor? (y/n): ") == 0) {
        printf("\n  Delete cancelled.\n");
        return;
    }

    for (int i = index; i < doctorCount - 1; i++) {
        doctors[i] = doctors[i + 1];
    }
    doctorCount--;

    printSuccess("Doctor deleted.");
}

void doctorMenu(void)
{
    int choice;

    do {
        printTitle("DOCTOR MANAGEMENT");
        printf("  1. Add new doctor\n");
        printf("  2. View all doctors\n");
        printf("  3. Search doctor by ID\n");
        printf("  4. Search doctor by name\n");
        printf("  5. Search doctor by specialty\n");
        printf("  6. Update doctor\n");
        printf("  7. Delete doctor\n");
        printf("  8. View a doctor's appointments\n");
        printf("  0. Back to main menu\n");
        choice = readIntInRange("\n  Enter choice: ", 0, 8);

        switch (choice) {
            case 1: addDoctor(); break;
            case 2: viewAllDoctors(); break;
            case 3: searchDoctorById(); break;
            case 4: searchDoctorByName(); break;
            case 5: searchDoctorsBySpecialty(); break;
            case 6: updateDoctor(); break;
            case 7: deleteDoctor(); break;
            case 8: showAppointmentsForDoctor(); break;
        }
        if (choice != 0) {
            pressEnterToContinue();
        }
    } while (choice != 0);
}

/* ===== Member 1: Muhammad Faiq Mughal - Doctor Schedule & Availability ===== */

void viewAllSchedules(void)
{
    printTitle("DOCTOR AVAILABILITY - ALL DOCTORS");

    if (doctorCount == 0) {
        printError("No doctors registered yet.");
        return;
    }

    printf("\n  %-5s %-20s %-25s %-20s\n", "ID", "Doctor", "Working Days", "Time Slots");
    printLine('-');
    for (int i = 0; i < doctorCount; i++) {
        printf("  %-5d %-20.20s %-25.25s %-20.20s\n",
               doctors[i].id, doctors[i].name,
               doctors[i].workingDays, doctors[i].timeSlots);
    }
    printLine('-');
}

void viewDoctorSchedule(void)
{
    int id, index;

    printTitle("VIEW ONE DOCTOR'S AVAILABILITY");
    id = readInt("  Enter doctor ID: ");
    index = findDoctorIndex(id);

    if (index == -1) {
        printError("No doctor found with this ID.");
        return;
    }

    printLine('-');
    printf("  Doctor       : Dr. %s\n", doctors[index].name);
    printf("  Specialty    : %s\n", doctors[index].specialty);
    printf("  Working days : %s\n", doctors[index].workingDays);
    printf("  Time slots   : %s\n", doctors[index].timeSlots);
    printLine('-');
}

void updateDoctorSchedule(void)
{
    int id, index;
    Doctor *d;

    printTitle("UPDATE DOCTOR AVAILABILITY");
    id = readInt("  Enter doctor ID: ");
    index = findDoctorIndex(id);

    if (index == -1) {
        printError("No doctor found with this ID.");
        return;
    }

    d = &doctors[index];
    printf("\n  Current working days : %s\n", d->workingDays);
    printf("  Current time slots   : %s\n\n", d->timeSlots);

    readText("  New working days (e.g. Mon, Wed, Fri) : ", d->workingDays, DAYS_LEN);
    readText("  New time slots   (e.g. 09:00-13:00)   : ", d->timeSlots, SLOTS_LEN);

    printSuccess("Availability updated.");
}

void findDoctorsByDay(void)
{
    char day[DAYS_LEN];
    int found = 0;

    printTitle("FIND DOCTORS BY WORKING DAY");
    readText("  Enter day (e.g. Mon): ", day, DAYS_LEN);

    for (int i = 0; i < doctorCount; i++) {
        if (containsIgnoreCase(doctors[i].workingDays, day)) {
            if (found == 0) {
                printf("\n  %-5s %-20s %-15s %-20s\n", "ID", "Doctor", "Specialty", "Time Slots");
                printLine('-');
            }
            printf("  %-5d %-20.20s %-15.15s %-20.20s\n",
                   doctors[i].id, doctors[i].name, doctors[i].specialty, doctors[i].timeSlots);
            found++;
        }
    }

    if (found == 0) {
        printError("No doctors work on that day.");
    } else {
        printf("\n  %d doctor(s) available on %s.\n", found, day);
    }
}

void scheduleMenu(void)
{
    int choice;

    do {
        printTitle("DOCTOR SCHEDULE & AVAILABILITY");
        printf("  1. View availability of all doctors\n");
        printf("  2. View one doctor's availability\n");
        printf("  3. Update a doctor's availability\n");
        printf("  4. Find doctors by working day\n");
        printf("  0. Back to main menu\n");
        choice = readIntInRange("\n  Enter choice: ", 0, 4);

        switch (choice) {
            case 1: viewAllSchedules(); break;
            case 2: viewDoctorSchedule(); break;
            case 3: updateDoctorSchedule(); break;
            case 4: findDoctorsByDay(); break;
        }
        if (choice != 0) {
            pressEnterToContinue();
        }
    } while (choice != 0);
}

/* ===== Member 2: Anoushay Owais - Input and Validation helpers ===== */

void clearInputBuffer(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

int readInt(char prompt[])
{
    int value;

    printf("%s", prompt);
    while (scanf("%d", &value) != 1) {
        if (feof(stdin)) {
            exit(0);
        }
        clearInputBuffer();
        printf("  [!] Please enter a number: ");
    }
    clearInputBuffer();
    return value;
}

int readIntInRange(char prompt[], int min, int max)
{
    int value = readInt(prompt);

    while (value < min || value > max) {
        printf("  [!] Please enter a number from %d to %d: ", min, max);
        value = readInt("");
    }
    return value;
}

float readPositiveFloat(char prompt[])
{
    float value;

    printf("%s", prompt);
    while (scanf("%f", &value) != 1 || value < 0) {
        if (feof(stdin)) {
            exit(0);
        }
        clearInputBuffer();
        printf("  [!] Please enter an amount of 0 or more: ");
    }
    clearInputBuffer();
    return value;
}

void readText(char prompt[], char text[], int size)
{
    int length;

    do {
        printf("%s", prompt);
        if (fgets(text, size, stdin) == NULL) {
            exit(0);
        }

        length = strlen(text);
        if (length > 0 && text[length - 1] == '\n') {
            text[length - 1] = '\0';
            length--;
        } else if (length == size - 1) {
            clearInputBuffer();
        }

        for (int i = 0; i < length; i++) {
            if (text[i] == '|') {
                text[i] = '/';
            }
        }

        if (length == 0) {
            printf("  [!] This field cannot be empty.\n");
        }
    } while (length == 0);
}

void readContact(char prompt[], char contact[])
{
    int valid;
    int length;

    do {
        readText(prompt, contact, CONTACT_LEN);
        length = strlen(contact);
        valid = 1;

        if (length < MIN_CONTACT_DIGITS || length > MAX_CONTACT_DIGITS) {
            valid = 0;
        }
        for (int i = 0; i < length; i++) {
            if (contact[i] < '0' || contact[i] > '9') {
                valid = 0;
            }
        }

        if (valid == 0) {
            printf("  [!] Use digits only, %d to %d digits (e.g. 03001234567).\n",
                   MIN_CONTACT_DIGITS, MAX_CONTACT_DIGITS);
        }
    } while (valid == 0);
}

int isValidDate(char date[])
{
    int day, month, year;

    if (strlen(date) != 10 || sscanf(date, "%d-%d-%d", &day, &month, &year) != 3) {
        return 0;
    }
    if (day < 1 || day > 31 || month < 1 || month > 12 || year < 2000 || year > 2100) {
        return 0;
    }
    return 1;
}

void readDate(char prompt[], char date[])
{
    readText(prompt, date, DATE_LEN);
    while (isValidDate(date) == 0) {
        printf("  [!] Please use the format DD-MM-YYYY (e.g. 20-12-2026).\n");
        readText(prompt, date, DATE_LEN);
    }
}

int isValidTime(char time[])
{
    int hour, minute;

    if (strlen(time) != 5 || sscanf(time, "%d:%d", &hour, &minute) != 2) {
        return 0;
    }
    if (hour < 0 || hour > 23 || minute < 0 || minute > 59) {
        return 0;
    }
    return 1;
}

void readTime(char prompt[], char time[])
{
    readText(prompt, time, TIME_LEN);
    while (isValidTime(time) == 0) {
        printf("  [!] Please use the format HH:MM, 24-hour (e.g. 14:30).\n");
        readText(prompt, time, TIME_LEN);
    }
}

int readYesNo(char prompt[])
{
    char answer[10];

    while (1) {
        readText(prompt, answer, 10);
        if (answer[0] == 'y' || answer[0] == 'Y') {
            return 1;
        }
        if (answer[0] == 'n' || answer[0] == 'N') {
            return 0;
        }
        printf("  [!] Please type y or n.\n");
    }
}

/* ===== Member 2: Anoushay Owais - Patient Management ===== */

int findPatientIndex(int id)
{
    for (int i = 0; i < patientCount; i++) {
        if (patients[i].id == id) {
            return i;
        }
    }
    return -1;
}

char *getPatientName(int id)
{
    int index = findPatientIndex(id);

    if (index == -1) {
        return "(removed)";
    }
    return patients[index].name;
}

void printPatientTableHeader(void)
{
    printf("\n  %-6s %-22s %-4s %-14s %-26s\n", "ID", "Name", "Age", "Contact", "Address");
    printLine('-');
}

void printPatientRow(Patient *p)
{
    printf("  %-6d %-22.22s %-4d %-14.14s %-26.26s\n",
           p->id, p->name, p->age, p->contact, p->address);
}

void addPatient(void)
{
    Patient newPatient;

    printTitle("REGISTER NEW PATIENT");

    if (patientCount >= MAX_PATIENTS) {
        printError("Patient list is full. Cannot add more patients.");
        return;
    }

    newPatient.id = nextPatientId;
    printf("  Patient ID (auto): %d\n\n", newPatient.id);

    readText("  Full name      : ", newPatient.name, NAME_LEN);
    newPatient.age = readIntInRange("  Age (0-120)    : ", MIN_AGE, MAX_AGE);
    readContact("  Contact number : ", newPatient.contact);
    readText("  Address        : ", newPatient.address, ADDRESS_LEN);

    patients[patientCount] = newPatient;
    patientCount++;
    nextPatientId++;

    printSuccess("Patient registered successfully.");
    printf("       %s has been given Patient ID %d.\n", newPatient.name, newPatient.id);
}

void viewAllPatients(void)
{
    printTitle("ALL PATIENTS");

    if (patientCount == 0) {
        printError("No patients registered yet.");
        return;
    }

    printPatientTableHeader();
    for (int i = 0; i < patientCount; i++) {
        printPatientRow(&patients[i]);
    }
    printLine('-');
    printf("  Total patients: %d\n", patientCount);
}

void searchPatientById(void)
{
    int id, index;

    printTitle("SEARCH PATIENT BY ID");
    id = readInt("  Enter patient ID: ");
    index = findPatientIndex(id);

    if (index == -1) {
        printError("No patient found with this ID.");
        return;
    }

    printPatientTableHeader();
    printPatientRow(&patients[index]);
}

void searchPatientByName(void)
{
    char word[NAME_LEN];
    int found = 0;

    printTitle("SEARCH PATIENT BY NAME");
    readText("  Enter name or part of name: ", word, NAME_LEN);

    for (int i = 0; i < patientCount; i++) {
        if (containsIgnoreCase(patients[i].name, word)) {
            if (found == 0) {
                printPatientTableHeader();
            }
            printPatientRow(&patients[i]);
            found++;
        }
    }

    if (found == 0) {
        printError("No patient matches that name.");
    } else {
        printf("\n  %d patient(s) found.\n", found);
    }
}

void updatePatient(void)
{
    int id, index, choice;
    Patient *p;

    printTitle("UPDATE PATIENT");
    id = readInt("  Enter patient ID: ");
    index = findPatientIndex(id);

    if (index == -1) {
        printError("No patient found with this ID.");
        return;
    }

    p = &patients[index];

    printPatientTableHeader();
    printPatientRow(p);

    printf("\n  What would you like to update?\n");
    printf("  1. Name\n  2. Age\n  3. Contact number\n  4. Address\n  0. Cancel\n");
    choice = readIntInRange("  Enter choice: ", 0, 4);

    switch (choice) {
        case 1: readText("  New name: ", p->name, NAME_LEN); break;
        case 2: p->age = readIntInRange("  New age (0-120): ", MIN_AGE, MAX_AGE); break;
        case 3: readContact("  New contact number: ", p->contact); break;
        case 4: readText("  New address: ", p->address, ADDRESS_LEN); break;
        case 0: printf("\n  Update cancelled.\n"); return;
    }

    printSuccess("Patient record updated.");
}

void deletePatient(void)
{
    int id, index;

    printTitle("DELETE PATIENT");
    id = readInt("  Enter patient ID: ");
    index = findPatientIndex(id);

    if (index == -1) {
        printError("No patient found with this ID.");
        return;
    }

    if (patientHasActiveAppointments(id)) {
        printError("This patient still has booked appointments.");
        printf("      Cancel them first.\n");
        return;
    }

    printf("\n  Patient: %s (ID %d)\n", patients[index].name, patients[index].id);
    if (readYesNo("  Are you sure you want to delete this patient? (y/n): ") == 0) {
        printf("\n  Delete cancelled.\n");
        return;
    }

    for (int i = index; i < patientCount - 1; i++) {
        patients[i] = patients[i + 1];
    }
    patientCount--;

    printSuccess("Patient deleted.");
}

void patientMenu(void)
{
    int choice;

    do {
        printTitle("PATIENT MANAGEMENT");
        printf("  1. Register new patient\n");
        printf("  2. View all patients\n");
        printf("  3. Search patient by ID\n");
        printf("  4. Search patient by name\n");
        printf("  5. Update patient\n");
        printf("  6. Delete patient\n");
        printf("  0. Back to main menu\n");
        choice = readIntInRange("\n  Enter choice: ", 0, 6);

        switch (choice) {
            case 1: addPatient(); break;
            case 2: viewAllPatients(); break;
            case 3: searchPatientById(); break;
            case 4: searchPatientByName(); break;
            case 5: updatePatient(); break;
            case 6: deletePatient(); break;
        }
        if (choice != 0) {
            pressEnterToContinue();
        }
    } while (choice != 0);
}

/* ===== Member 2: Anoushay Owais - Medical Visit Records ===== */

void addVisitRecord(void)
{
    Visit newVisit;
    int patientIndex, doctorIndex;

    printTitle("ADD MEDICAL VISIT RECORD");

    if (visitCount >= MAX_VISITS) {
        printError("Visit record list is full.");
        return;
    }

    newVisit.patientId = readInt("  Patient ID : ");
    patientIndex = findPatientIndex(newVisit.patientId);
    if (patientIndex == -1) {
        printError("No patient found with this ID.");
        return;
    }
    printf("  Patient    : %s\n", patients[patientIndex].name);

    newVisit.doctorId = readInt("  Doctor ID  : ");
    doctorIndex = findDoctorIndex(newVisit.doctorId);
    if (doctorIndex == -1) {
        printError("No doctor found with this ID.");
        return;
    }
    printf("  Doctor     : Dr. %s\n\n", doctors[doctorIndex].name);

    readDate("  Visit date (DD-MM-YYYY) : ", newVisit.date);
    readText("  Short diagnosis         : ", newVisit.diagnosis, TEXT_LEN);
    readText("  Treatment notes         : ", newVisit.notes, TEXT_LEN);

    newVisit.id = nextVisitId;
    visits[visitCount] = newVisit;
    visitCount++;
    nextVisitId++;

    printSuccess("Visit record saved.");
    printf("       Visit ID: %d\n", newVisit.id);
}

void viewAllVisits(void)
{
    printTitle("ALL VISIT RECORDS");

    if (visitCount == 0) {
        printError("No visit records yet.");
        return;
    }

    printf("\n  %-6s %-11s %-16s %-16s %-21s\n", "ID", "Date", "Patient", "Doctor", "Diagnosis");
    printLine('-');
    for (int i = 0; i < visitCount; i++) {
        printf("  %-6d %-11s %-16.16s %-16.16s %-21.21s\n",
               visits[i].id, visits[i].date,
               getPatientName(visits[i].patientId),
               getDoctorName(visits[i].doctorId),
               visits[i].diagnosis);
    }
    printLine('-');
    printf("  Total visit records: %d\n", visitCount);
}

void viewPatientVisitHistory(void)
{
    int patientId, pIndex;
    int found = 0;

    printTitle("PATIENT VISIT HISTORY");
    patientId = readInt("  Enter patient ID: ");
    pIndex = findPatientIndex(patientId);

    if (pIndex == -1) {
        printError("No patient found with this ID.");
        return;
    }

    printf("\n  Patient: %s (ID %d, Age %d)\n",
           patients[pIndex].name, patients[pIndex].id, patients[pIndex].age);

    for (int i = 0; i < visitCount; i++) {
        if (visits[i].patientId == patientId) {
            found++;
            printLine('-');
            printf("  Visit #%d   (Record %d)   Date: %s\n", found, visits[i].id, visits[i].date);
            printf("  Doctor    : Dr. %s\n", getDoctorName(visits[i].doctorId));
            printf("  Diagnosis : %s\n", visits[i].diagnosis);
            printf("  Notes     : %s\n", visits[i].notes);
        }
    }

    printLine('-');
    if (found == 0) {
        printf("  No previous visits for this patient.\n");
    } else {
        printf("  %d visit(s) on record.\n", found);
    }
}

void visitMenu(void)
{
    int choice;

    do {
        printTitle("MEDICAL VISIT RECORDS");
        printf("  1. Add visit record\n");
        printf("  2. View all visit records\n");
        printf("  3. View a patient's visit history\n");
        printf("  0. Back to main menu\n");
        choice = readIntInRange("\n  Enter choice: ", 0, 3);

        switch (choice) {
            case 1: addVisitRecord(); break;
            case 2: viewAllVisits(); break;
            case 3: viewPatientVisitHistory(); break;
        }
        if (choice != 0) {
            pressEnterToContinue();
        }
    } while (choice != 0);
}

/* ===== Member 3: Abdullah Abbasi - Appointment Management ===== */

int findAppointmentIndex(int id)
{
    for (int i = 0; i < appointmentCount; i++) {
        if (appointments[i].id == id) {
            return i;
        }
    }
    return -1;
}

int isDoctorBusy(int doctorId, char date[], char time[])
{
    for (int i = 0; i < appointmentCount; i++) {
        if (appointments[i].doctorId == doctorId &&
            strcmp(appointments[i].status, "Booked") == 0 &&
            strcmp(appointments[i].date, date) == 0 &&
            strcmp(appointments[i].time, time) == 0) {
            return 1;
        }
    }
    return 0;
}

int patientHasActiveAppointments(int patientId)
{
    for (int i = 0; i < appointmentCount; i++) {
        if (appointments[i].patientId == patientId &&
            strcmp(appointments[i].status, "Booked") == 0) {
            return 1;
        }
    }
    return 0;
}

int doctorHasActiveAppointments(int doctorId)
{
    for (int i = 0; i < appointmentCount; i++) {
        if (appointments[i].doctorId == doctorId &&
            strcmp(appointments[i].status, "Booked") == 0) {
            return 1;
        }
    }
    return 0;
}

void printAppointmentTableHeader(void)
{
    printf("\n  %-5s %-17s %-17s %-11s %-6s %-10s\n",
           "ID", "Patient", "Doctor", "Date", "Time", "Status");
    printLine('-');
}

void printAppointmentRow(Appointment *a)
{
    printf("  %-5d %-17.17s %-17.17s %-11s %-6s %-10s\n",
           a->id, getPatientName(a->patientId), getDoctorName(a->doctorId),
           a->date, a->time, a->status);
}

void bookAppointment(void)
{
    Appointment newApp;
    int pIndex, dIndex;

    printTitle("BOOK APPOINTMENT");

    if (appointmentCount >= MAX_APPOINTMENTS) {
        printError("Appointment list is full.");
        return;
    }

    newApp.patientId = readInt("  Patient ID : ");
    pIndex = findPatientIndex(newApp.patientId);
    if (pIndex == -1) {
        printError("No patient found with this ID. Register the patient first.");
        return;
    }
    printf("  Patient    : %s\n", patients[pIndex].name);

    newApp.doctorId = readInt("  Doctor ID  : ");
    dIndex = findDoctorIndex(newApp.doctorId);
    if (dIndex == -1) {
        printError("No doctor found with this ID.");
        return;
    }
    printf("  Doctor     : Dr. %s (%s)\n", doctors[dIndex].name, doctors[dIndex].specialty);
    printf("  Available  : %s, %s\n\n", doctors[dIndex].workingDays, doctors[dIndex].timeSlots);

    readDate("  Date (DD-MM-YYYY) : ", newApp.date);
    readTime("  Time (HH:MM)      : ", newApp.time);

    if (isDoctorBusy(newApp.doctorId, newApp.date, newApp.time)) {
        printError("The doctor already has an appointment at that date and time.");
        return;
    }

    readText("  Reason for visit  : ", newApp.reason, TEXT_LEN);

    newApp.id = nextAppointmentId;
    strcpy(newApp.status, "Booked");

    appointments[appointmentCount] = newApp;
    appointmentCount++;
    nextAppointmentId++;

    printSuccess("Appointment booked.");
    printf("       Appointment ID %d: %s with Dr. %s on %s at %s.\n",
           newApp.id, patients[pIndex].name, doctors[dIndex].name, newApp.date, newApp.time);
}

void viewAllAppointments(void)
{
    int booked = 0;

    printTitle("ALL APPOINTMENTS");

    if (appointmentCount == 0) {
        printError("No appointments yet.");
        return;
    }

    printAppointmentTableHeader();
    for (int i = 0; i < appointmentCount; i++) {
        printAppointmentRow(&appointments[i]);
        if (strcmp(appointments[i].status, "Booked") == 0) {
            booked++;
        }
    }
    printLine('-');
    printf("  Total: %d   Booked: %d   Cancelled: %d\n",
           appointmentCount, booked, appointmentCount - booked);
}

void rescheduleAppointment(void)
{
    int id, index;
    char newDate[DATE_LEN];
    char newTime[TIME_LEN];
    Appointment *a;

    printTitle("RESCHEDULE APPOINTMENT");
    id = readInt("  Enter appointment ID: ");
    index = findAppointmentIndex(id);

    if (index == -1) {
        printError("No appointment found with this ID.");
        return;
    }

    a = &appointments[index];
    if (strcmp(a->status, "Cancelled") == 0) {
        printError("This appointment was cancelled and cannot be rescheduled.");
        return;
    }

    printAppointmentTableHeader();
    printAppointmentRow(a);
    printf("\n");

    readDate("  New date (DD-MM-YYYY) : ", newDate);
    readTime("  New time (HH:MM)      : ", newTime);

    if (isDoctorBusy(a->doctorId, newDate, newTime)) {
        printError("The doctor already has an appointment at that date and time.");
        return;
    }

    strcpy(a->date, newDate);
    strcpy(a->time, newTime);
    printSuccess("Appointment rescheduled.");
}

void cancelAppointment(void)
{
    int id, index;

    printTitle("CANCEL APPOINTMENT");
    id = readInt("  Enter appointment ID: ");
    index = findAppointmentIndex(id);

    if (index == -1) {
        printError("No appointment found with this ID.");
        return;
    }

    if (strcmp(appointments[index].status, "Cancelled") == 0) {
        printError("This appointment is already cancelled.");
        return;
    }

    printAppointmentTableHeader();
    printAppointmentRow(&appointments[index]);

    if (readYesNo("\n  Cancel this appointment? (y/n): ") == 1) {
        strcpy(appointments[index].status, "Cancelled");
        printSuccess("Appointment cancelled.");
    } else {
        printf("\n  Appointment kept.\n");
    }
}

void appointmentMenu(void)
{
    int choice;

    do {
        printTitle("APPOINTMENT MANAGEMENT");
        printf("  1. Book appointment\n");
        printf("  2. View all appointments\n");
        printf("  3. Reschedule appointment\n");
        printf("  4. Cancel appointment\n");
        printf("  0. Back to main menu\n");
        choice = readIntInRange("\n  Enter choice: ", 0, 4);

        switch (choice) {
            case 1: bookAppointment(); break;
            case 2: viewAllAppointments(); break;
            case 3: rescheduleAppointment(); break;
            case 4: cancelAppointment(); break;
        }
        if (choice != 0) {
            pressEnterToContinue();
        }
    } while (choice != 0);
}

/* ===== Member 3: Abdullah Abbasi - File Handling ===== */

void savePatients(void)
{
    FILE *fp = fopen(PATIENT_FILE, "w");

    if (fp == NULL) {
        printError("Could not open " PATIENT_FILE " for saving.");
        return;
    }
    for (int i = 0; i < patientCount; i++) {
        fprintf(fp, "%d|%s|%d|%s|%s\n",
                patients[i].id, patients[i].name, patients[i].age,
                patients[i].contact, patients[i].address);
    }
    fclose(fp);
}

void saveDoctors(void)
{
    FILE *fp = fopen(DOCTOR_FILE, "w");

    if (fp == NULL) {
        printError("Could not open " DOCTOR_FILE " for saving.");
        return;
    }
    for (int i = 0; i < doctorCount; i++) {
        fprintf(fp, "%d|%s|%s|%s|%s|%.2f|%s|%s\n",
                doctors[i].id, doctors[i].name, doctors[i].specialty,
                doctors[i].department, doctors[i].contact, doctors[i].fee,
                doctors[i].workingDays, doctors[i].timeSlots);
    }
    fclose(fp);
}

void saveAppointments(void)
{
    FILE *fp = fopen(APPOINTMENT_FILE, "w");

    if (fp == NULL) {
        printError("Could not open " APPOINTMENT_FILE " for saving.");
        return;
    }
    for (int i = 0; i < appointmentCount; i++) {
        fprintf(fp, "%d|%d|%d|%s|%s|%s|%s\n",
                appointments[i].id, appointments[i].patientId, appointments[i].doctorId,
                appointments[i].date, appointments[i].time,
                appointments[i].reason, appointments[i].status);
    }
    fclose(fp);
}

void saveVisits(void)
{
    FILE *fp = fopen(VISIT_FILE, "w");

    if (fp == NULL) {
        printError("Could not open " VISIT_FILE " for saving.");
        return;
    }
    for (int i = 0; i < visitCount; i++) {
        fprintf(fp, "%d|%d|%d|%s|%s|%s\n",
                visits[i].id, visits[i].patientId, visits[i].doctorId,
                visits[i].date, visits[i].diagnosis, visits[i].notes);
    }
    fclose(fp);
}

void saveBills(void)
{
    FILE *fp = fopen(BILL_FILE, "w");

    if (fp == NULL) {
        printError("Could not open " BILL_FILE " for saving.");
        return;
    }
    for (int i = 0; i < billCount; i++) {
        fprintf(fp, "%d|%d|%d|%s|%.2f|%.2f|%.2f|%.2f|%s\n",
                bills[i].id, bills[i].patientId, bills[i].doctorId, bills[i].date,
                bills[i].consultationFee, bills[i].labCharges,
                bills[i].medicineCharges, bills[i].otherCharges, bills[i].status);
    }
    fclose(fp);
}

void saveAllData(void)
{
    savePatients();
    saveDoctors();
    saveAppointments();
    saveVisits();
    saveBills();
    printSuccess("All records saved to files.");
}

int loadPatients(void)
{
    FILE *fp = fopen(PATIENT_FILE, "r");
    Patient p;

    if (fp == NULL) {
        return 0;
    }

    patientCount = 0;
    nextPatientId = FIRST_PATIENT_ID;
    while (patientCount < MAX_PATIENTS &&
           fscanf(fp, " %d|%49[^|]|%d|%19[^|]|%99[^\n]",
                  &p.id, p.name, &p.age, p.contact, p.address) == 5) {
        patients[patientCount] = p;
        patientCount++;
        if (p.id >= nextPatientId) {
            nextPatientId = p.id + 1;
        }
    }
    fclose(fp);
    return 1;
}

int loadDoctors(void)
{
    FILE *fp = fopen(DOCTOR_FILE, "r");
    Doctor d;

    if (fp == NULL) {
        return 0;
    }

    doctorCount = 0;
    nextDoctorId = FIRST_DOCTOR_ID;
    while (doctorCount < MAX_DOCTORS &&
           fscanf(fp, " %d|%49[^|]|%49[^|]|%49[^|]|%19[^|]|%f|%49[^|]|%49[^\n]",
                  &d.id, d.name, d.specialty, d.department, d.contact,
                  &d.fee, d.workingDays, d.timeSlots) == 8) {
        doctors[doctorCount] = d;
        doctorCount++;
        if (d.id >= nextDoctorId) {
            nextDoctorId = d.id + 1;
        }
    }
    fclose(fp);
    return 1;
}

int loadAppointments(void)
{
    FILE *fp = fopen(APPOINTMENT_FILE, "r");
    Appointment a;

    if (fp == NULL) {
        return 0;
    }

    appointmentCount = 0;
    nextAppointmentId = FIRST_APPOINTMENT_ID;
    while (appointmentCount < MAX_APPOINTMENTS &&
           fscanf(fp, " %d|%d|%d|%11[^|]|%7[^|]|%99[^|]|%11[^\n]",
                  &a.id, &a.patientId, &a.doctorId, a.date, a.time,
                  a.reason, a.status) == 7) {
        appointments[appointmentCount] = a;
        appointmentCount++;
        if (a.id >= nextAppointmentId) {
            nextAppointmentId = a.id + 1;
        }
    }
    fclose(fp);
    return 1;
}

int loadVisits(void)
{
    FILE *fp = fopen(VISIT_FILE, "r");
    Visit v;

    if (fp == NULL) {
        return 0;
    }

    visitCount = 0;
    nextVisitId = FIRST_VISIT_ID;
    while (visitCount < MAX_VISITS &&
           fscanf(fp, " %d|%d|%d|%11[^|]|%99[^|]|%99[^\n]",
                  &v.id, &v.patientId, &v.doctorId, v.date,
                  v.diagnosis, v.notes) == 6) {
        visits[visitCount] = v;
        visitCount++;
        if (v.id >= nextVisitId) {
            nextVisitId = v.id + 1;
        }
    }
    fclose(fp);
    return 1;
}

int loadBills(void)
{
    FILE *fp = fopen(BILL_FILE, "r");
    Bill b;

    if (fp == NULL) {
        return 0;
    }

    billCount = 0;
    nextBillId = FIRST_BILL_ID;
    while (billCount < MAX_BILLS &&
           fscanf(fp, " %d|%d|%d|%11[^|]|%f|%f|%f|%f|%11[^\n]",
                  &b.id, &b.patientId, &b.doctorId, b.date, &b.consultationFee,
                  &b.labCharges, &b.medicineCharges, &b.otherCharges, b.status) == 9) {
        calculateBillTotal(&b);
        bills[billCount] = b;
        billCount++;
        if (b.id >= nextBillId) {
            nextBillId = b.id + 1;
        }
    }
    fclose(fp);
    return 1;
}

int loadAllData(void)
{
    int found = loadPatients();

    loadDoctors();
    loadAppointments();
    loadVisits();
    loadBills();
    return found;
}

void fileMenu(void)
{
    int choice;

    do {
        printTitle("SAVE / LOAD RECORDS");
        printf("  1. Save all records to files\n");
        printf("  2. Load records from files (unsaved changes are lost)\n");
        printf("  3. Reset to demo data (unsaved changes are lost)\n");
        printf("  0. Back to main menu\n");
        choice = readIntInRange("\n  Enter choice: ", 0, 3);

        switch (choice) {
            case 1:
                saveAllData();
                break;
            case 2:
                if (readYesNo("  Reload from files? (y/n): ") == 1) {
                    if (loadAllData() == 1) {
                        printSuccess("Records loaded from files.");
                    } else {
                        printError("No saved files were found.");
                    }
                }
                break;
            case 3:
                if (readYesNo("  Replace all current records with demo data? (y/n): ") == 1) {
                    loadSampleData();
                    printSuccess("Demo data loaded. Choose 'Save' to keep it in files.");
                }
                break;
        }
        if (choice != 0) {
            pressEnterToContinue();
        }
    } while (choice != 0);
}

/* ===== Member 4: Zohaib Ahmar - Billing Management ===== */

int findBillIndex(int id)
{
    for (int i = 0; i < billCount; i++) {
        if (bills[i].id == id) {
            return i;
        }
    }
    return -1;
}

void calculateBillTotal(Bill *b)
{
    b->total = b->consultationFee + b->labCharges + b->medicineCharges + b->otherCharges;
}

void printItemizedBill(Bill *b)
{
    printf("\n  +--------------------------------------------------+\n");
    printf("  |             MEDICORE HOSPITAL - BILL             |\n");
    printf("  +--------------------------------------------------+\n");
    printf("  |  Bill No : %-10d         Date : %-10s  |\n", b->id, b->date);
    printf("  |  Patient : %-37.37s |\n", getPatientName(b->patientId));
    printf("  |  Doctor  : %-37.37s |\n", getDoctorName(b->doctorId));
    printf("  +--------------------------------------------------+\n");
    printf("  |  Consultation fee            Rs. %12.2f    |\n", b->consultationFee);
    printf("  |  Laboratory charges          Rs. %12.2f    |\n", b->labCharges);
    printf("  |  Medicine charges            Rs. %12.2f    |\n", b->medicineCharges);
    printf("  |  Other services              Rs. %12.2f    |\n", b->otherCharges);
    printf("  +--------------------------------------------------+\n");
    printf("  |  TOTAL                       Rs. %12.2f    |\n", b->total);
    printf("  |  Payment status : %-30s |\n", b->status);
    printf("  +--------------------------------------------------+\n");
}

void createBill(void)
{
    Bill newBill;
    int pIndex, dIndex;

    printTitle("CREATE BILL");

    if (billCount >= MAX_BILLS) {
        printError("Bill list is full.");
        return;
    }

    newBill.patientId = readInt("  Patient ID : ");
    pIndex = findPatientIndex(newBill.patientId);
    if (pIndex == -1) {
        printError("No patient found with this ID.");
        return;
    }
    printf("  Patient    : %s\n", patients[pIndex].name);

    newBill.doctorId = readInt("  Doctor ID  : ");
    dIndex = findDoctorIndex(newBill.doctorId);
    if (dIndex == -1) {
        printError("No doctor found with this ID.");
        return;
    }

    newBill.consultationFee = doctors[dIndex].fee;
    printf("  Doctor     : Dr. %s  (consultation fee Rs. %.2f)\n\n",
           doctors[dIndex].name, newBill.consultationFee);

    readDate("  Bill date (DD-MM-YYYY)     : ", newBill.date);
    newBill.labCharges      = readPositiveFloat("  Laboratory charges     Rs. ");
    newBill.medicineCharges = readPositiveFloat("  Medicine charges       Rs. ");
    newBill.otherCharges    = readPositiveFloat("  Other service charges  Rs. ");

    if (readYesNo("  Has the bill been paid? (y/n): ") == 1) {
        strcpy(newBill.status, "Paid");
    } else {
        strcpy(newBill.status, "Unpaid");
    }

    newBill.id = nextBillId;
    calculateBillTotal(&newBill);

    bills[billCount] = newBill;
    billCount++;
    nextBillId++;

    printSuccess("Bill created.");
    printItemizedBill(&newBill);
}

void viewAllBills(void)
{
    printTitle("ALL BILLS");

    if (billCount == 0) {
        printError("No bills yet.");
        return;
    }

    printf("\n  %-6s %-11s %-22s %14s %-8s\n", "Bill", "Date", "Patient", "Total (Rs)", "Status");
    printLine('-');
    for (int i = 0; i < billCount; i++) {
        printf("  %-6d %-11s %-22.22s %14.2f %-8s\n",
               bills[i].id, bills[i].date, getPatientName(bills[i].patientId),
               bills[i].total, bills[i].status);
    }
    printLine('-');
}

void viewBillById(void)
{
    int id, index;

    printTitle("VIEW ITEMIZED BILL");
    id = readInt("  Enter bill number: ");
    index = findBillIndex(id);

    if (index == -1) {
        printError("No bill found with this number.");
        return;
    }
    printItemizedBill(&bills[index]);
}

void updatePaymentStatus(void)
{
    int id, index;

    printTitle("UPDATE PAYMENT STATUS");
    id = readInt("  Enter bill number: ");
    index = findBillIndex(id);

    if (index == -1) {
        printError("No bill found with this number.");
        return;
    }

    printf("\n  Bill %d total: Rs. %.2f   Current status: %s\n",
           bills[index].id, bills[index].total, bills[index].status);

    if (readYesNo("  Mark this bill as Paid? (y = Paid, n = Unpaid): ") == 1) {
        strcpy(bills[index].status, "Paid");
    } else {
        strcpy(bills[index].status, "Unpaid");
    }
    printSuccess("Payment status updated.");
}

void billingMenu(void)
{
    int choice;

    do {
        printTitle("BILLING MANAGEMENT");
        printf("  1. Create new bill\n");
        printf("  2. View all bills\n");
        printf("  3. View itemized bill\n");
        printf("  4. Update payment status\n");
        printf("  0. Back to main menu\n");
        choice = readIntInRange("\n  Enter choice: ", 0, 4);

        switch (choice) {
            case 1: createBill(); break;
            case 2: viewAllBills(); break;
            case 3: viewBillById(); break;
            case 4: updatePaymentStatus(); break;
        }
        if (choice != 0) {
            pressEnterToContinue();
        }
    } while (choice != 0);
}

/* ===== Member 4: Zohaib Ahmar - Search Records ===== */

int containsIgnoreCase(char text[], char word[])
{
    char lowerText[TEXT_LEN];
    char lowerWord[TEXT_LEN];
    int i;

    for (i = 0; text[i] != '\0' && i < TEXT_LEN - 1; i++) {
        lowerText[i] = text[i];
        if (text[i] >= 'A' && text[i] <= 'Z') {
            lowerText[i] = text[i] + 32;
        }
    }
    lowerText[i] = '\0';

    for (i = 0; word[i] != '\0' && i < TEXT_LEN - 1; i++) {
        lowerWord[i] = word[i];
        if (word[i] >= 'A' && word[i] <= 'Z') {
            lowerWord[i] = word[i] + 32;
        }
    }
    lowerWord[i] = '\0';

    if (strstr(lowerText, lowerWord) != NULL) {
        return 1;
    }
    return 0;
}

void searchDoctorsBySpecialty(void)
{
    char word[NAME_LEN];
    int found = 0;

    printTitle("SEARCH DOCTOR BY SPECIALTY");
    readText("  Enter specialty (e.g. Cardiology): ", word, NAME_LEN);

    for (int i = 0; i < doctorCount; i++) {
        if (containsIgnoreCase(doctors[i].specialty, word)) {
            if (found == 0) {
                printDoctorTableHeader();
            }
            printDoctorRow(&doctors[i]);
            found++;
        }
    }

    if (found == 0) {
        printError("No doctor has that specialty.");
    } else {
        printf("\n  %d doctor(s) found.\n", found);
    }
}

void showAppointmentsForPatient(void)
{
    int patientId, pIndex;
    int found = 0;

    printTitle("APPOINTMENTS OF A PATIENT");
    patientId = readInt("  Enter patient ID: ");
    pIndex = findPatientIndex(patientId);

    if (pIndex == -1) {
        printError("No patient found with this ID.");
        return;
    }

    printf("\n  Patient: %s\n", patients[pIndex].name);
    for (int i = 0; i < appointmentCount; i++) {
        if (appointments[i].patientId == patientId) {
            if (found == 0) {
                printAppointmentTableHeader();
            }
            printAppointmentRow(&appointments[i]);
            found++;
        }
    }

    if (found == 0) {
        printError("This patient has no appointments.");
    }
}

void showAppointmentsForDoctor(void)
{
    int doctorId, dIndex;
    int found = 0;

    printTitle("APPOINTMENTS OF A DOCTOR");
    doctorId = readInt("  Enter doctor ID: ");
    dIndex = findDoctorIndex(doctorId);

    if (dIndex == -1) {
        printError("No doctor found with this ID.");
        return;
    }

    printf("\n  Doctor: Dr. %s (%s)\n", doctors[dIndex].name, doctors[dIndex].specialty);
    for (int i = 0; i < appointmentCount; i++) {
        if (appointments[i].doctorId == doctorId) {
            if (found == 0) {
                printAppointmentTableHeader();
            }
            printAppointmentRow(&appointments[i]);
            found++;
        }
    }

    if (found == 0) {
        printError("This doctor has no appointments.");
    }
}

void searchMenu(void)
{
    int choice;

    do {
        printTitle("SEARCH RECORDS");
        printf("  1. Search patient by ID\n");
        printf("  2. Search patient by name\n");
        printf("  3. Search doctor by ID\n");
        printf("  4. Search doctor by name\n");
        printf("  5. Search doctor by specialty\n");
        printf("  6. Appointments of a patient\n");
        printf("  7. Appointments of a doctor\n");
        printf("  8. Find bill by number\n");
        printf("  0. Back to main menu\n");
        choice = readIntInRange("\n  Enter choice: ", 0, 8);

        switch (choice) {
            case 1: searchPatientById(); break;
            case 2: searchPatientByName(); break;
            case 3: searchDoctorById(); break;
            case 4: searchDoctorByName(); break;
            case 5: searchDoctorsBySpecialty(); break;
            case 6: showAppointmentsForPatient(); break;
            case 7: showAppointmentsForDoctor(); break;
            case 8: viewBillById(); break;
        }
        if (choice != 0) {
            pressEnterToContinue();
        }
    } while (choice != 0);
}

/* ===== Member 4: Zohaib Ahmar - Hospital Reports and Sorting ===== */

void hospitalSummaryReport(void)
{
    int booked = 0, cancelled = 0;

    for (int i = 0; i < appointmentCount; i++) {
        if (strcmp(appointments[i].status, "Booked") == 0) {
            booked++;
        } else {
            cancelled++;
        }
    }

    printTitle("HOSPITAL SUMMARY REPORT");
    printf("\n  %-32s %8d\n", "Registered patients", patientCount);
    printf("  %-32s %8d\n", "Registered doctors", doctorCount);
    printf("  %-32s %8d\n", "Appointments (total)", appointmentCount);
    printf("  %-32s %8d\n", "   - Booked", booked);
    printf("  %-32s %8d\n", "   - Cancelled", cancelled);
    printf("  %-32s %8d\n", "Medical visit records", visitCount);
    printf("  %-32s %8d\n", "Bills issued", billCount);
    printLine('-');
}

void billingSummaryReport(void)
{
    float totalBilled = 0, totalPaid = 0, totalUnpaid = 0;
    int paidCount = 0;

    for (int i = 0; i < billCount; i++) {
        totalBilled = totalBilled + bills[i].total;
        if (strcmp(bills[i].status, "Paid") == 0) {
            totalPaid = totalPaid + bills[i].total;
            paidCount++;
        } else {
            totalUnpaid = totalUnpaid + bills[i].total;
        }
    }

    printTitle("BILLING SUMMARY REPORT");
    printf("\n  %-30s %10d\n", "Bills issued", billCount);
    printf("  %-30s %10d\n", "Bills paid", paidCount);
    printf("  %-30s %10d\n", "Bills unpaid", billCount - paidCount);
    printLine('-');
    printf("  %-26s Rs. %10.2f\n", "Total amount billed", totalBilled);
    printf("  %-26s Rs. %10.2f\n", "Amount received (paid)", totalPaid);
    printf("  %-26s Rs. %10.2f\n", "Amount pending (unpaid)", totalUnpaid);
    if (billCount > 0) {
        printf("  %-26s Rs. %10.2f\n", "Average bill", totalBilled / billCount);
    }
    printLine('-');
}

void doctorWorkloadReport(void)
{
    int count;

    printTitle("DOCTOR WORKLOAD REPORT (booked appointments)");

    if (doctorCount == 0) {
        printError("No doctors registered yet.");
        return;
    }

    printf("\n  %-5s %-22s %-16s %10s\n", "ID", "Doctor", "Specialty", "Booked");
    printLine('-');
    for (int i = 0; i < doctorCount; i++) {
        count = 0;
        for (int j = 0; j < appointmentCount; j++) {
            if (appointments[j].doctorId == doctors[i].id &&
                strcmp(appointments[j].status, "Booked") == 0) {
                count++;
            }
        }
        printf("  %-5d %-22.22s %-16.16s %10d\n",
               doctors[i].id, doctors[i].name, doctors[i].specialty, count);
    }
    printLine('-');
}

void sortedPatientReport(void)
{
    Patient sorted[MAX_PATIENTS];
    Patient temp;

    printTitle("PATIENTS SORTED BY NAME (A-Z)");

    if (patientCount == 0) {
        printError("No patients registered yet.");
        return;
    }

    for (int i = 0; i < patientCount; i++) {
        sorted[i] = patients[i];
    }

    for (int i = 0; i < patientCount - 1; i++) {
        for (int j = 0; j < patientCount - 1 - i; j++) {
            if (strcmp(sorted[j].name, sorted[j + 1].name) > 0) {
                temp = sorted[j];
                sorted[j] = sorted[j + 1];
                sorted[j + 1] = temp;
            }
        }
    }

    printPatientTableHeader();
    for (int i = 0; i < patientCount; i++) {
        printPatientRow(&sorted[i]);
    }
    printLine('-');
}

void sortedDoctorFeeReport(void)
{
    Doctor sorted[MAX_DOCTORS];
    Doctor temp;

    printTitle("DOCTORS SORTED BY FEE (LOW TO HIGH)");

    if (doctorCount == 0) {
        printError("No doctors registered yet.");
        return;
    }

    for (int i = 0; i < doctorCount; i++) {
        sorted[i] = doctors[i];
    }

    for (int i = 0; i < doctorCount - 1; i++) {
        for (int j = 0; j < doctorCount - 1 - i; j++) {
            if (sorted[j].fee > sorted[j + 1].fee) {
                temp = sorted[j];
                sorted[j] = sorted[j + 1];
                sorted[j + 1] = temp;
            }
        }
    }

    printDoctorTableHeader();
    for (int i = 0; i < doctorCount; i++) {
        printDoctorRow(&sorted[i]);
    }
    printLine('-');
}

void reportsMenu(void)
{
    int choice;

    do {
        printTitle("HOSPITAL REPORTS");
        printf("  1. Hospital summary (counts)\n");
        printf("  2. Billing summary\n");
        printf("  3. Doctor workload\n");
        printf("  4. All appointments\n");
        printf("  5. Patients sorted by name\n");
        printf("  6. Doctors sorted by fee\n");
        printf("  0. Back to main menu\n");
        choice = readIntInRange("\n  Enter choice: ", 0, 6);

        switch (choice) {
            case 1: hospitalSummaryReport(); break;
            case 2: billingSummaryReport(); break;
            case 3: doctorWorkloadReport(); break;
            case 4: viewAllAppointments(); break;
            case 5: sortedPatientReport(); break;
            case 6: sortedDoctorFeeReport(); break;
        }
        if (choice != 0) {
            pressEnterToContinue();
        }
    } while (choice != 0);
}

/* ===== Member 4: Zohaib Ahmar - Fictional demo data ===== */

void loadSampleData(void)
{
    Patient samplePatients[5] = {
        {1001, "Ayesha Khan",    34, "03001234567", "House 12, Gulshan-e-Iqbal, Karachi"},
        {1002, "Bilal Ahmed",    52, "03111234567", "Flat 4B, Clifton Block 5, Karachi"},
        {1003, "Fatima Noor",     8, "03211234567", "Street 7, North Nazimabad, Karachi"},
        {1004, "Hamza Siddiqui", 27, "03331234567", "House 45, DHA Phase 6, Karachi"},
        {1005, "Zainab Raza",    61, "03451234567", "Block 13, Gulistan-e-Jauhar, Karachi"}
    };

    Doctor sampleDoctors[5] = {
        {2001, "Sana Malik",   "Cardiology",   "Heart Centre",  "02134560001", 3000, "Mon, Wed, Fri", "09:00-13:00"},
        {2002, "Imran Qureshi","Pediatrics",   "Child Care",    "02134560002", 2000, "Tue, Thu, Sat", "10:00-14:00"},
        {2003, "Hira Javed",   "Dermatology",  "Skin Clinic",   "02134560003", 2500, "Mon, Tue, Thu", "14:00-18:00"},
        {2004, "Usman Tariq",  "Orthopedics",  "Bone & Joint",  "02134560004", 2800, "Wed, Fri, Sat", "11:00-15:00"},
        {2005, "Mariam Shah",  "General Medicine", "OPD",       "02134560005", 1500, "Mon, Tue, Wed, Thu, Fri, Sat", "08:00-12:00"}
    };

    Appointment sampleAppointments[5] = {
        {3001, 1001, 2001, "21-12-2026", "09:30", "Routine heart check-up", "Booked"},
        {3002, 1003, 2002, "22-12-2026", "10:30", "Fever and cough",        "Booked"},
        {3003, 1002, 2005, "21-12-2026", "08:30", "General check-up",       "Booked"},
        {3004, 1004, 2004, "23-12-2026", "11:00", "Knee pain after sports", "Cancelled"},
        {3005, 1005, 2003, "24-12-2026", "15:00", "Skin rash",              "Booked"}
    };

    Visit sampleVisits[4] = {
        {4001, 1001, 2001, "10-11-2026", "Mild high blood pressure", "Advised low-salt diet, review in 4 weeks"},
        {4002, 1003, 2002, "15-11-2026", "Seasonal flu",             "Rest and fluids, follow-up if fever stays"},
        {4003, 1002, 2005, "20-11-2026", "Routine check, normal",    "No treatment needed"},
        {4004, 1005, 2003, "01-12-2026", "Dry skin",                 "Moisturiser twice daily"}
    };

    Bill sampleBills[4] = {
        {5001, 1001, 2001, "10-11-2026", 3000, 1500, 800, 0,   0, "Paid"},
        {5002, 1003, 2002, "15-11-2026", 2000,    0, 450, 0,   0, "Paid"},
        {5003, 1002, 2005, "20-11-2026", 1500,  900,   0, 200, 0, "Unpaid"},
        {5004, 1005, 2003, "01-12-2026", 2500,    0, 650, 0,   0, "Unpaid"}
    };

    patientCount     = 5;
    doctorCount      = 5;
    appointmentCount = 5;
    visitCount       = 4;
    billCount        = 4;

    for (int i = 0; i < patientCount; i++)     patients[i] = samplePatients[i];
    for (int i = 0; i < doctorCount; i++)      doctors[i] = sampleDoctors[i];
    for (int i = 0; i < appointmentCount; i++) appointments[i] = sampleAppointments[i];
    for (int i = 0; i < visitCount; i++)       visits[i] = sampleVisits[i];
    for (int i = 0; i < billCount; i++) {
        bills[i] = sampleBills[i];
        calculateBillTotal(&bills[i]);
    }

    nextPatientId     = FIRST_PATIENT_ID + patientCount;
    nextDoctorId      = FIRST_DOCTOR_ID + doctorCount;
    nextAppointmentId = FIRST_APPOINTMENT_ID + appointmentCount;
    nextVisitId       = FIRST_VISIT_ID + visitCount;
    nextBillId        = FIRST_BILL_ID + billCount;
}
