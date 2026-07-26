#include<iostream>
#include <map>
#include<vector>
#include<fstream>
using namespace std;

class Patient{
    private:
    int id;
    string name;
    bool isEmergency;

    public:
    Patient(int id, string name, bool isEmergency) 
    : id(id), name(name), isEmergency(isEmergency) {};

    Patient() : id(0), name(""), isEmergency(false) {}

    bool getIsEmergency() const { return isEmergency; }
    string getName() const { return name; }
    int getId() const { return id; }

    void display() const{
        cout << "Patient's ID: "<< id << endl;
        cout << "Patient's name: "<< name << endl;
        cout << "Patient in emergency: "<< (isEmergency ? "Yes" : "No") << endl;
    }
};

class Doctor{
    private:
    int id;
    string name;
    map<string, int> schedule;

    public:
    Doctor(int id, string name)
    : id(id),name(name){};

    Doctor() : id(0), name("") {}

    bool isSlotFree(const string& time) {
        return schedule.find(time) == schedule.end();
    }

    void bookSlot(const string& time, int patientId) {
        if (!isSlotFree(time)) {
            cout << "Already booked\n";
            return;
        }
        schedule[time] = patientId;
    }

    void cancelSlot(const string& time) {
        schedule.erase(time); 
    }

    string getName() const { return name; }
    int getID() const { return id; }

    void saveSchedule(ofstream& file, int doctorId) {
        for (const auto& [time, patientId] : schedule) {
            file << doctorId << " " << time << " " << patientId << "\n";
        }
    }

    void display() const{
        cout << "Doctor's ID: "<< id << endl;
        cout << "Doctor's name: "<< name << endl;
        for (const auto& [time, patientId] : schedule) {
            cout << "Time: " << time << ", Patient: " << patientId << endl;
        }
    }
};

class Appointment{
    private:
    int patientID;
    int doctorID;
    string time;

    public:
    Appointment(int patientID, int doctorID, string time)
    : patientID(patientID), doctorID(doctorID),time(time){};

    void display() const {
        cout << "Appointment Info" << endl;
        cout << "Patient's ID: " << patientID << endl;
        cout << "Doctor's ID: " << doctorID << endl;
        cout << "Time: " << time << endl;
    }

    int getPatientId() const { return patientID; }
    int getDoctorId() const { return doctorID; }
    string getTime() const { return time; }
};

class HospitalSystem {
    private:
    map<int, Patient> patients;
    map<int, Doctor> doctors;
    vector<Appointment> appointments;
    vector<Appointment> emergencyAppointments;
    int nextPatientId;
    int nextDoctorId;

    public:
    HospitalSystem()
    : nextPatientId(1), nextDoctorId(1){};

    void addPatient(string& name, bool isEmergency) {
        Patient patient(nextPatientId, name, isEmergency);
        patients[nextPatientId++] = patient;
    }

    void searchPatient(string& name) {
        for (const auto& [id, patient] : patients) {
            if (patient.getName() == name) {
                patient.display();
                return;
            }
        }
        cout << "Patient not found\n";
    }

    void searchDoctor(string& name) {
        for (const auto& [id, doctor] : doctors) {
            if (doctor.getName() == name) {
                doctor.display();
                return;
            }
        }
        cout << "Doctor not found\n";
    }

    void addDoctor(string& name) {
        Doctor doctor(nextDoctorId, name);
        doctors[nextDoctorId++] = doctor;
    }

    void bookAppointment(int patientId, int doctorId, const string& time) {
        if (patients.find(patientId) == patients.end()) {
            cout << "Patient not found\n";
            return;
        }
        if (doctors.find(doctorId) == doctors.end()) {
            cout << "Doctor not found\n";
            return;
        }
        if (!doctors[doctorId].isSlotFree(time)) {
            cout << "Slot unavailable\n";
            return;
        }
        doctors[doctorId].bookSlot(time, patientId);
        appointments.push_back(Appointment(patientId, doctorId, time));
        cout << "Appointment booked successfully!\n";
    }

    void cancelAppointment(int patientId, int doctorId, const string& time) {
        bool found = false;
        for (auto it = appointments.begin(); it != appointments.end(); it++) {
            if (it->getPatientId() == patientId && it->getDoctorId() == doctorId && it->getTime() == time) {
                doctors[doctorId].cancelSlot(time);
                appointments.erase(it);
                found = true;
                break;
            }
        }
        if (!found) cout << "Appointment not found\n";
    }

    void bookEmergency(int patientId) {
        if (patients.find(patientId) == patients.end()) {
            cout << "Patient not found\n";
            return;
        }
        for (auto& [id, doctor] : doctors) {
            if (doctor.isSlotFree("IMMEDIATE")) {
                doctor.bookSlot("IMMEDIATE", patientId);
                emergencyAppointments.push_back(Appointment(patientId, doctor.getID(), "IMMEDIATE"));
                cout << "⚠️ EMERGENCY patient assigned to Doctor " << doctor.getID() << "\n";
                return;
            }
        }
        cout << "No doctors available\n";
    }

    void cancelEmergency(int patientId) {
        bool found = false;
        for (auto it = emergencyAppointments.begin(); it != emergencyAppointments.end(); it++) {
            if (it->getPatientId() == patientId) {
                doctors[it->getDoctorId()].cancelSlot("IMMEDIATE");
                emergencyAppointments.erase(it);
                found = true;
                break;
            }
        }
        if (!found) cout << "Emergency appointment not found\n";
    }

    void displayPatient(int id) {
        if (patients.find(id) == patients.end()) {
            cout << "Patient not found\n";
            return;
        }
        patients[id].display();
    }

    void displayDoctor(int id) {
        if (doctors.find(id) == doctors.end()) {
            cout << "Doctor not found\n";
            return;
        }
        doctors[id].display();
    }

    void displayAllAppointments() {
        cout << "⚠️ EMERGENCY APPOINTMENTS:\n";
        for (const auto& apt : emergencyAppointments) {
            apt.display();
        }
        cout << "\nNORMAL APPOINTMENTS:\n";
        for (const auto& apt : appointments) {
            apt.display();
        }
    }

    void saveToFile() {
        ofstream file("patients.txt");
        for (const auto& [id, patient] : patients) {
            file << patient.getId() << " " << patient.getName() << " " << patient.getIsEmergency() << "\n";
        }
        file.close();

        ofstream docFile("doctors.txt");
        for (const auto& [id, doctor] : doctors) {
            docFile << doctor.getID() << " " << doctor.getName() << "\n";
        }
        docFile.close();

        ofstream schedFile("schedule.txt");
        for (auto& [id, doctor] : doctors) {
            doctor.saveSchedule(schedFile, id);
        }
        schedFile.close();

        ofstream aptFile("appointments.txt");
        for (const auto& apt : appointments) {
            aptFile << apt.getPatientId() << " " << apt.getDoctorId() << " " << apt.getTime() << "\n";
        }
        aptFile.close();

        ofstream emergFile("emergencyAppointments.txt");
        for (const auto& apt : emergencyAppointments) {
            emergFile << apt.getPatientId() << " " << apt.getDoctorId() << " " << apt.getTime() << "\n";
        }
        emergFile.close();

        cout << "Data saved!\n";
    }

    void loadFromFile() {
        ifstream file("patients.txt");
        int id; string name; bool isEmergency;
        while(file >> id >> name >> isEmergency) {
            patients[id] = Patient(id, name, isEmergency);
            nextPatientId = id + 1;
        }
        file.close();

        ifstream docFile("doctors.txt");
        int docId; string docName;
        while(docFile >> docId >> docName) {
            doctors[docId] = Doctor(docId, docName);
            nextDoctorId = docId + 1;
        }
        docFile.close();

        ifstream schedFile("schedule.txt");
        int dId, patId; string time;
        while(schedFile >> dId >> time >> patId) {
            doctors[dId].bookSlot(time, patId);
        }
        schedFile.close();

        ifstream aptFile("appointments.txt");
        int patientId, doctorId; string aptTime;
        while(aptFile >> patientId >> doctorId >> aptTime) {
            appointments.push_back(Appointment(patientId, doctorId, aptTime));
        }
        aptFile.close();

        ifstream emergFile("emergencyAppointments.txt");
        int ePatientId, eDoctorId; string eTime;
        while(emergFile >> ePatientId >> eDoctorId >> eTime) {
            emergencyAppointments.push_back(Appointment(ePatientId, eDoctorId, eTime));
        }
        emergFile.close();
    }
};

int main() {
    HospitalSystem hs;
    hs.loadFromFile();
    int choice;

    while(true) {
        cout << "\n=== HOSPITAL MENU ===\n";
        cout << "1.AddPatient  2.AddDoctor  3.SearchPatient  4.SearchDoctor\n";
        cout << "5.BookAppt    6.CancelAppt 7.BookEmergency  8.CancelEmergency\n";
        cout << "9.DispPatient 10.DispDoctor 11.DispAll       0.Exit\n";
        cout << "Choice: ";
        cin >> choice;

        switch(choice) {
            case 1: {
                string name;
                bool isEmergency;
                cout << "Enter name (no spaces e.g. JohnDoe): ";
                cin >> name;
                cout << "Emergency? (1/0): ";
                cin >> isEmergency;
                hs.addPatient(name, isEmergency);
                break;
            }
            case 2: {
                string name;
                cout << "Enter name (no spaces): ";
                cin >> name;
                hs.addDoctor(name);
                break;
            }
            case 3: {
                string name;
                cout << "Enter Patient name: ";
                cin >> name;
                hs.searchPatient(name);
                break;
            }
            case 4: {
                string name;
                cout << "Enter Doctor name: ";
                cin >> name;
                hs.searchDoctor(name);
                break;
            }
            case 5: {
                int patientId, doctorId;
                string time;
                cout << "Enter Patient's ID: ";
                cin >> patientId;
                cout << "Enter Doctor's ID: ";
                cin >> doctorId;
                cout << "Enter time (e.g. 10:00AM): ";
                cin >> time;
                hs.bookAppointment(patientId, doctorId, time);
                break;
            }
            case 6: {
                int patientId, doctorId;
                string time;
                cout << "Enter Patient's ID: ";
                cin >> patientId;
                cout << "Enter Doctor's ID: ";
                cin >> doctorId;
                cout << "Enter time (e.g. 10:00AM): ";
                cin >> time;
                hs.cancelAppointment(patientId, doctorId, time);
                break;
            }
            case 7: {
                int patientId;
                cout << "Enter Patient's ID: ";
                cin >> patientId;
                hs.bookEmergency(patientId);
                break;
            }
            case 8: {
                int patientId;
                cout << "Enter Patient's ID: ";
                cin >> patientId;
                hs.cancelEmergency(patientId);
                break;
            }
            case 9: {
                int id;
                cout << "Enter Patient's ID: ";
                cin >> id;
                hs.displayPatient(id);
                break;
            }
            case 10: {
                int id;
                cout << "Enter Doctor's ID: ";
                cin >> id;
                hs.displayDoctor(id);
                break;
            }
            case 11: {
                hs.displayAllAppointments();
                break;
            }
            case 0:
                hs.saveToFile();
                return 0;
        }
    }
}