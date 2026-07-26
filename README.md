# 🏥 Hospital Management System (C++)

A console-based Hospital Management System built using **Object-Oriented Programming (OOP)** concepts in **C++**. The project manages doctors, patients, appointments, emergency cases, and file persistence while preventing appointment conflicts.

---

## ✨ Features

- 👨‍⚕️ Doctor Management
  - Add doctors
  - Search doctors
  - Display doctor information

- 🧑‍🤝‍🧑 Patient Management
  - Register patients
  - Search patients
  - Display patient details
  - Emergency patient support

- 📅 Appointment System
  - Book appointments
  - Cancel appointments
  - Prevent double booking
  - Display all appointments

- 🚑 Emergency Handling
  - Auto-assign available doctor
  - Higher priority than normal appointments
  - Separate emergency appointment records

- 💾 File Persistence
  - Saves data before exit
  - Automatically loads data when restarted

---

# 🏗️ Project Structure

```
Hospital-Management-System/
│
├── code.cpp                     # Complete source code
├── patients.txt                 # Stored patient records
├── doctors.txt                  # Stored doctor records
├── appointments.txt             # Normal appointments
├── emergencyAppointments.txt    # Emergency appointments
├── schedule.txt                 # Doctor schedules
├── hospital_report.pdf          # Project report
└── README.md
```

---

# 📚 OOP Concepts Used

- Classes & Objects
- Encapsulation
- Constructors
- STL Map
- STL Vector
- File Handling
- Data Abstraction
- Composition

---

# 📦 STL Containers Used

| Container | Purpose |
|-----------|---------|
| `map<int, Patient>` | Fast patient lookup |
| `map<int, Doctor>` | Fast doctor lookup |
| `vector<Appointment>` | Normal appointments |
| `vector<Appointment>` | Emergency appointments |
| `map<string,int>` | Doctor schedule (time → patient) |

---

# ⚙️ How It Works

### Patient
Stores

- Patient ID
- Name
- Emergency Status

---

### Doctor

Stores

- Doctor ID
- Name
- Schedule
- Available Slots

---

### Appointment

Contains

- Patient ID
- Doctor ID
- Appointment Time

---

### Hospital System

Controls

- Patient Registration
- Doctor Registration
- Appointment Booking
- Appointment Cancellation
- Emergency Booking
- File Saving
- File Loading

---

# 🚀 Getting Started

### Clone Repository

```bash
git clone https://github.com/your-username/Hospital-Management-System.git
```

### Compile

```bash
g++ code.cpp -o hospital
```

### Run

Linux / macOS

```bash
./hospital
```

Windows

```bash
hospital.exe
```

---

# 📋 Menu

```
1. Add Patient
2. Add Doctor
3. Search Patient
4. Search Doctor
5. Book Appointment
6. Cancel Appointment
7. Book Emergency
8. Cancel Emergency
9. Display Patient
10. Display Doctor
11. Display All Appointments
0. Exit
```

---

# 💡 Key Features Explained

## ✅ Double Booking Prevention

Every doctor's schedule is stored using

```
map<string, int>
```

The appointment time acts as the key.

If a time already exists, booking is rejected.

---

## 🚑 Emergency Priority

Emergency patients are automatically assigned to the first available doctor.

They are stored separately from normal appointments and displayed first.

---

## 💾 Persistent Storage

The system stores all records in text files.

Files used:

- patients.txt
- doctors.txt
- appointments.txt
- emergencyAppointments.txt
- schedule.txt

When the application starts, all data is automatically restored.

---

# 🧪 Tested Functionalities

- Add Doctor
- Add Patient
- Search Doctor
- Search Patient
- Book Appointment
- Cancel Appointment
- Prevent Double Booking
- Emergency Auto Assignment
- Display Appointments
- Save Data
- Load Data

---

# 🛠️ Technologies Used

- C++
- Object-Oriented Programming
- STL
- File Handling

---

# 📖 Future Improvements

- Login System
- Password Authentication
- Better Date & Time Validation
- Search by ID
- Appointment Rescheduling
- Billing Module
- Medicine Inventory
- GUI Version (Qt)
- Database Integration (MySQL/SQLite)

---

# 👨‍💻 Author

**Purnendu Majumder**

Computer Science Engineering Student

---

## ⭐ If you found this project useful, consider giving it a star.