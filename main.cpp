#include <iostream>
#include <string>
#include <vector>
#include <array>
#include <stdexcept>
#include <iomanip>
using namespace std;

// CLASS 1: TREATMENT
class Treatment {
private:
    string name;
    double charge;

public:
    // Default constructor
    Treatment() {
        name = "Consultation";
        charge = 500;
    }

    // Parameterised constructor
    Treatment(string n, double c) {
        name = n;
        charge = c;
    }

    string getName() const {
        return name;
    }

    double getCharge() const {
        return charge;
    }

    // Overloading + operator
    Treatment operator+(const Treatment& t) const {
        return Treatment(
            name + " + " + t.name,
            charge + t.charge
        );
    }
};

// CLASS 2: VISIT
class Visit {
private:
    string patientName;
    vector<Treatment> treatments;

public:
    // Default constructor
    Visit() {
        patientName = "Walk-in Patient";
    }

    // Parameterised constructor
    Visit(string name) {
        patientName = name;
    }

    // Overloading += operator
    Visit& operator+=(const Treatment& t) {
        treatments.push_back(t);
        return *this;
    }

    // Print itemised bill
    void printBill() const {
        double total = 0;

        cout << "\n====================================\n";
        cout << "          DENTAL CLINIC BILL\n";
        cout << "====================================\n";
        cout << "Patient Name: " << patientName << endl;
        cout << "------------------------------------\n";

        cout << left << setw(27) << "Treatment"
             << right << setw(10) << "Charge" << endl;
        cout << "------------------------------------\n";

        for (const auto& t : treatments) {
            cout << left << setw(27) << t.getName()
                 << right << setw(10) << fixed
                 << setprecision(2) << t.getCharge() << endl;

            total += t.getCharge();
        }

        cout << "------------------------------------\n";
        cout << "Total Bill: Rs. " << fixed
             << setprecision(2) << total << endl;
        cout << "====================================\n";
    }
};

// APPOINTMENT STRUCTURE
struct Appointment {
    string patientName;
    int startTime;
    int endTime;
    Visit visit;

    Appointment() {
        patientName = "";
        startTime = 0;
        endTime = 0;
    }
};

// CLASS 3: DENTIST
class Dentist {
private:
    string dentistName;
    array<Appointment, 10> appointments;
    int appointmentCount;

public:
    // Default constructor
    Dentist() {
        dentistName = "Default Dentist";
        appointmentCount = 0;
    }

    // Parameterised constructor
    Dentist(string name) {
        dentistName = name;
        appointmentCount = 0;
    }

    // Book appointment
    void bookAppointment(string patient, int start, int end, const Visit& v) {
        if (start < 0 || end > 1440 || start >= end) {
            throw invalid_argument("Invalid appointment time!");
        }

        if (appointmentCount >= 10) {
            throw runtime_error("Appointment list is full!");
        }

        // Check overlapping appointments
        for (int i = 0; i < appointmentCount; i++) {
            if (start < appointments[i].endTime &&
                end > appointments[i].startTime) {
                throw runtime_error(
                    "Appointment overlaps with another appointment!"
                );
            }
        }

        appointments[appointmentCount].patientName = patient;
        appointments[appointmentCount].startTime = start;
        appointments[appointmentCount].endTime = end;
        appointments[appointmentCount].visit = v;

        appointmentCount++;

        cout << "Appointment booked successfully for "
             << patient << endl;
    }

    // Convert minutes into HH:MM
    string formatTime(int time) const {
        int hours = time / 60;
        int minutes = time % 60;

        string result = "";

        if (hours < 10) result += "0";
        result += to_string(hours);
        result += ":";

        if (minutes < 10) result += "0";
        result += to_string(minutes);

        return result;
    }

    // Display appointments and bills
    void displayAppointments() const {
        cout << "\nDentist: " << dentistName << endl;
        cout << "\n======= APPOINTMENT LIST =======\n";

        for (int i = 0; i < appointmentCount; i++) {
            cout << "\nPatient: " << appointments[i].patientName << endl;

            cout << "Time: "
                 << formatTime(appointments[i].startTime)
                 << " - "
                 << formatTime(appointments[i].endTime)
                 << endl;

            appointments[i].visit.printBill();
        }
    }
};

// CLASS 4: CLINIC
class Clinic {
private:
    string clinicName;
    Dentist dentist;

public:
    // Default constructor
    Clinic() {
        clinicName = "Dental Clinic";
    }

    // Parameterised constructor
    Clinic(string name, Dentist d) {
        clinicName = name;
        dentist = d;
    }

    void showClinicName() const {
        cout << "\n====================================\n";
        cout << "   " << clinicName << endl;
        cout << "====================================\n";
    }

    void addAppointment(string patient, int start, int end, const Visit& v) {
        dentist.bookAppointment(patient, start, end, v);
    }

    void displayAll() const {
        dentist.displayAppointments();
    }
};

// MAIN FUNCTION
int main() {
    Dentist d1("Dr. Sharma");
    Clinic clinic("Smile Care Dental Clinic", d1);

    clinic.showClinicName();

    // Default consultation treatment
    Treatment consultation;

    // PATIENT 1
    Visit v1("Rahul");
    Treatment cleaning("Teeth Cleaning", 1000);
    Treatment xray("Dental X-Ray", 500);

    // Using + operator
    Treatment combined = cleaning + xray;

    // Using += operator
    v1 += consultation;
    v1 += combined;

    // PATIENT 2
    Visit v2("Priya");
    Treatment filling("Tooth Filling", 1500);
    Treatment rootCanal("Root Canal", 4000);

    v2 += consultation;
    v2 += filling;
    v2 += rootCanal;

    // PATIENT 3
    Visit v3("Amit");
    Treatment extraction("Tooth Extraction", 2000);
    Treatment polishing("Teeth Polishing", 800);

    v3 += consultation;
    v3 += extraction;
    v3 += polishing;

    // BOOK APPOINTMENTS
    try {
        clinic.addAppointment("Rahul", 540, 570, v1);
        clinic.addAppointment("Priya", 570, 630, v2);
        clinic.addAppointment("Amit", 630, 675, v3);

        // This appointment overlaps with Rahul's appointment
        Visit testVisit("Test Patient");
        clinic.addAppointment("Test Patient", 555, 585, testVisit);
    }
    catch (const exception& e) {
        cout << "\nAppointment Error: " << e.what() << endl;
    }

    // DISPLAY ALL APPOINTMENTS AND BILLS
    clinic.displayAll();

    cout << "\nThank you for visiting our clinic!\n";

    return 0;
}
