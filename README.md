# Dental Clinic Billing and Appointment Management System

## Project Overview
A console-based C++ project that manages dental treatments, patient visits, appointment scheduling, and itemised billing. It demonstrates object-oriented programming concepts.

## Features
- Stores dental treatment names and charges.
- Uses default and parameterised constructors.
- Combines two treatments with the overloaded `+` operator.
- Adds treatments to a patient visit with the overloaded `+=` operator.
- Stores up to 10 appointments for one dentist in an array.
- Rejects invalid or overlapping appointment times using exceptions.
- Prints an itemised bill for each booked patient.
- Includes sample visits for Rahul, Priya, and Amit.

## Classes and Structure
- **Treatment:** Stores a treatment name and charge; overloads `+`.
- **Visit:** Stores a patient name and a vector of treatments; overloads `+=` and prints bills.
- **Appointment:** Structure containing patient name, start time, end time, and visit.
- **Dentist:** Stores appointments in an array, checks time conflicts, and displays appointments.
- **Clinic:** Holds the clinic name and dentist, and provides appointment/display operations.

## C++ Concepts Demonstrated
- Classes and objects
- Default and parameterised constructors
- Operator overloading (`+` and `+=`)
- Array of objects
- STL `vector`
- Encapsulation
- Exception handling (`try`, `throw`, `catch`)

## Header Files
| Header | Purpose |
|---|---|
| `iostream` | Input and output |
| `string` | Text values |
| `vector` | Dynamic list of treatments |
| `array` | Fixed-size appointment storage |
| `stdexcept` | Standard exception types |
| `iomanip` | Bill formatting |

## Sample Appointment Times
Times are stored as minutes after midnight:
- Rahul: 09:00–09:30
- Priya: 09:30–10:30
- Amit: 10:30–11:15

A test appointment from 09:15–09:45 is rejected because it overlaps Rahul's appointment.

## Sample Bills
| Patient | Treatments | Total |
|---|---|---:|
| Rahul | Consultation, Teeth Cleaning + Dental X-Ray | ₹2,000 |
| Priya | Consultation, Tooth Filling, Root Canal | ₹6,000 |
| Amit | Consultation, Tooth Extraction, Teeth Polishing | ₹3,300 |

**Sample total revenue: ₹11,300**

## Requirements
- A C++ compiler such as G++.
- Visual Studio Code or another C++ editor (optional).

## Run in VS Code / Terminal
Compile:
```bash
g++ main.cpp -o dental
```

Run on Windows PowerShell:
```powershell
.\dental.exe
```

Run on Linux/macOS:
```bash
./dental
```

## Run in Google Colab
In the first code cell:
```cpp
%%writefile main.cpp
```
Paste the complete contents of `main.cpp` below that line and run the cell.

In a second code cell:
```bash
!g++ main.cpp -o dental
!./dental
```

## Limitations
- This is a demonstration console application.
- Patient and treatment data are hard-coded in `main()`.
- Appointments are not saved permanently after the program exits.
- The current Clinic class manages one dentist.
- Each dentist can store up to 10 appointments.
- It does not include a database, GUI, or online payments.

## Future Enhancements
- Add interactive patient input.
- Support multiple dentists.
- Add appointment cancellation and rescheduling.
- Save records in a database or file.
- Add a graphical interface and payment options.

## Conclusion
This project demonstrates how C++ OOP features can be applied to a practical clinic workflow by combining treatment management, appointment conflict checking, and automatic itemised billing.
