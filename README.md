# hospital-bed-allocation-system
DSA lab project:-
# Hospital Bed Allocation System

A console-based C++ project that manages hospital beds. It admits patients, gives them free beds, puts them in a waiting queue when the ward is full, and lets you search for patients.

**Student:** Himanshu Kumar
**Project ID:** 25EACCS129
**Subject:** Data Structures and Algorithms (DSA) lab project

## Data structures and concepts used

| Concept | Where it is used |
|---|---|
| **2D Array** | `beds[WARDS][Beds_per_ward]` stores all beds. Each row is a ward and each cell is a bed. `0` means free, otherwise it holds the patient ID. |
| **Queue** | `queue<int> waiting[WARDS]` keeps one waiting line for each ward. When a ward is full the patient waits here (first come, first served). |
| **Linear Search** | Finds the first free bed in a ward, and finds which bed a patient is using. |
| **Binary Search** | Finds a patient by ID in the patient list, which is kept sorted by ID. |
| **Insertion into sorted array** | Each new patient is placed in the correct position so the list stays sorted. |
| **Struct and Class** | `Patient` struct stores patient details. `Hospital` class holds the data and all functions. |

## Wards

The hospital has 3 wards with 5 beds each:

1. General
2. ICU
3. Emergency

## Features

1. **Admit Patient** - gives a free bed in the chosen ward, or adds the patient to that ward's waiting queue if it is full. Duplicate IDs are not allowed.
2. **Discharge Patient** - frees the bed. If someone is waiting for that ward, the first patient in the queue gets the bed automatically.
3. **Search Patient (Binary Search)** - shows a patient's details and bed or waiting status.
4. **Find Patient's Bed (Linear Search)** - searches the bed grid for a patient ID.
5. **Display Bed Status** - shows all beds as `[Free]` or `[ID n]`.
6. **Show Waiting Queue** - shows the patient IDs waiting in each ward.
7. **Exit**

## How it works

- **Admit:** `findFreeBed()` checks the ward's beds one by one. If a free bed is found, the patient ID is stored in the 2D array. If not, the patient ID is pushed into the ward's queue. The patient is then inserted into the sorted list.
- **Discharge:** `binarySearch()` finds the patient, the bed is set back to `0`, and the patient is removed from the list. If the ward's queue is not empty, the first waiting patient is taken out of the queue and given the free bed.
- **Search:** `binarySearch()` checks the middle of the sorted list and discards half of it each time, so it is faster than checking every patient.

## How to run

You need a C++ compiler such as g++ (MinGW).

```
g++ main.cpp -o hospital
./hospital
```

On Windows PowerShell use `.\hospital` to run.

## Sample run

```
===== HOSPITAL BED ALLOCATION SYSTEM =====
1. Admit Patient
2. Discharge Patient
3. Search Patient (Binary Search)
4. Find Patient's Bed (Linear Search)
5. Display Bed Status
6. Show Waiting Queue
7. Exit
Enter your choice: 1
Enter patient ID: 101
Enter name: Aman
Enter age: 30
Ward (1.General 2.ICU 3.Emergency): 2
Aman admitted in ICU ward, bed 1
```

## Notes

- Enter numbers only at the menu.
- Patient name is read as a single word (no spaces).
- Patient IDs must be unique.
- A maximum of 100 patient records can be stored.

## Project files

```
hospital-bed-allocation-system/
├── main.cpp      # full source code
├── README.md     # project description
└── .gitignore    # ignores compiled files
```
