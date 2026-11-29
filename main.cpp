#include <iostream>
#include <queue>
#include <string>
#include <limits>
using namespace std;

const int WARDS = 3;
const int BEDS_PER_WARD = 5;
const int MAX_PATIENTS = 100;
const string WARD_NAMES[WARDS] = {"General", "ICU", "Emergency"};

struct Patient {
    int id;
    string name;
    int age;
    int wardType;   
    int ward;       
    int bed;       
};

class Hospital {
private:
    int beds[WARDS][BEDS_PER_WARD];   
    queue<int> waiting[WARDS];        
    Patient records[MAX_PATIENTS];    
    int count;

    int binarySearch(int id) const {
        int low = 0, high = count - 1;
        while (low <= high) {
            int mid = (low + high) / 2;
            if (records[mid].id == id) return mid;
            else if (records[mid].id < id) low = mid + 1;
            else high = mid - 1;
        }
        return -1;
    }

    int findFreeBed(int ward) const {
        for (int j = 0; j < BEDS_PER_WARD; j++)
            if (beds[ward][j] == 0) return j;
        return -1;
    }

    void insertSorted(const Patient &p) {
        int i = count - 1;
        while (i >= 0 && records[i].id > p.id) {
            records[i + 1] = records[i];
            i--;
        }
        records[i + 1] = p;
        count++;
    }

    void removeRecord(int index) {
        for (int i = index; i < count - 1; i++)
            records[i] = records[i + 1];
        count--;
    }

public:
    Hospital() : count(0) {
        for (int i = 0; i < WARDS; i++)
            for (int j = 0; j < BEDS_PER_WARD; j++)
                beds[i][j] = 0;
    }

    void admitPatient(Patient p) {
        if (count >= MAX_PATIENTS) {
            cout << "Record storage full!\n";
            return;
        }
        if (binarySearch(p.id) != -1) {
            cout << "A patient with ID " << p.id << " already exists.\n";
            return;
        }

        int bed = findFreeBed(p.wardType);
        if (bed != -1) {
            beds[p.wardType][bed] = p.id;
            p.ward = p.wardType;
            p.bed = bed;
            insertSorted(p);
            cout << "Admitted " << p.name << " -> " << WARD_NAMES[p.ward]
                 << " ward, bed " << bed + 1 << ".\n";
        } else {
            p.ward = -1;
            p.bed = -1;
            insertSorted(p);
            waiting[p.wardType].push(p.id);
            cout << "No free bed in " << WARD_NAMES[p.wardType]
                 << " ward. " << p.name << " added to waiting queue (position "
                 << waiting[p.wardType].size() << ").\n";
        }
    }

    void dischargePatient(int id) {
        int idx = binarySearch(id);
        if (idx == -1) {
            cout << "Patient not found.\n";
            return;
        }
        if (records[idx].ward == -1) {
            cout << "Patient is still waiting for a bed (not admitted). "
                    "Cannot discharge.\n";
            return;
        }

        int ward = records[idx].ward;
        int bed = records[idx].bed;
        beds[ward][bed] = 0;
        cout << records[idx].name << " discharged from " << WARD_NAMES[ward]
             << " ward, bed " << bed + 1 << ".\n";
        removeRecord(idx);

        // Give the freed bed to the first patient waiting for this ward
        if (!waiting[ward].empty()) {
            int nextId = waiting[ward].front();
            waiting[ward].pop();
            int k = binarySearch(nextId);
            beds[ward][bed] = nextId;
            records[k].ward = ward;
            records[k].bed = bed;
            cout << "Waiting patient " << records[k].name << " (ID " << nextId
                 << ") allocated to " << WARD_NAMES[ward] << " ward, bed "
                 << bed + 1 << ".\n";
        }
    }

    void searchPatient(int id) const {
        int idx = binarySearch(id);
        if (idx == -1) {
            cout << "Patient not found.\n";
            return;
        }
        const Patient &p = records[idx];
        cout << "ID: " << p.id << " | Name: " << p.name << " | Age: " << p.age << "\n";
        if (p.ward == -1)
            cout << "Status: WAITING for a " << WARD_NAMES[p.wardType] << " bed.\n";
        else
            cout << "Status: Admitted in " << WARD_NAMES[p.ward]
                 << " ward, bed " << p.bed + 1 << ".\n";
    }


    void searchInBeds(int id) const {
        for (int i = 0; i < WARDS; i++)
            for (int j = 0; j < BEDS_PER_WARD; j++)
                if (beds[i][j] == id) {
                    cout << "[Linear search] Found in " << WARD_NAMES[i]
                         << " ward, bed " << j + 1 << ".\n";
                    return;
                }
        cout << "[Linear search] Patient is not occupying any bed.\n";
    }

    void displayBeds() const {
        for (int i = 0; i < WARDS; i++) {
            cout << WARD_NAMES[i] << " Ward: ";
            for (int j = 0; j < BEDS_PER_WARD; j++) {
                if (beds[i][j] == 0) cout << "[Free] ";
                else cout << "[ID " << beds[i][j] << "] ";
            }
            cout << "\n";
        }
    }

    void displayQueue() const {
        bool any = false;
        for (int i = 0; i < WARDS; i++) {
            if (waiting[i].empty()) continue;
            any = true;
            queue<int> temp = waiting[i];     // copy so original is untouched
            cout << WARD_NAMES[i] << " queue: ";
            while (!temp.empty()) {
                int k = binarySearch(temp.front());
                cout << records[k].name << " (ID " << records[k].id << ")  ";
                temp.pop();
            }
            cout << "\n";
        }
        if (!any) cout << "No patients are waiting.\n";
    }
};

int readInt(const string &prompt) {
    int x;
    cout << prompt;
    while (!(cin >> x)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. " << prompt;
    }
    return x;
}

int main() {
    Hospital h;
    int choice;

    do {
        cout << "\n===== HOSPITAL BED ALLOCATION SYSTEM =====\n"
                "1. Admit Patient\n"
                "2. Discharge Patient\n"
                "3. Search Patient (Binary Search)\n"
                "4. Find Patient's Bed (Linear Search)\n"
                "5. Display Bed Status\n"
                "6. Show Waiting Queue\n"
                "0. Exit\n";
        choice = readInt("Enter choice: ");

        switch (choice) {
            case 1: {
                Patient p;
                p.id = readInt("Patient ID (positive number): ");
                if (p.id <= 0) { cout << "ID must be positive.\n"; break; }
                cout << "Name: ";
                cin >> ws;
                getline(cin, p.name);
                p.age = readInt("Age: ");
                cout << "Ward: 1. General  2. ICU  3. Emergency\n";
                int w = readInt("Choose ward: ");
                if (w < 1 || w > WARDS) { cout << "Invalid ward.\n"; break; }
                p.wardType = w - 1;
                h.admitPatient(p);
                break;
            }
            case 2:
                h.dischargePatient(readInt("Patient ID to discharge: "));
                break;
            case 3:
                h.searchPatient(readInt("Patient ID to search: "));
                break;
            case 4:
                h.searchInBeds(readInt("Patient ID to find: "));
                break;
            case 5:
                h.displayBeds();
                break;
            case 6:
                h.displayQueue();
                break;
            case 0:
                cout << "Goodbye!\n";
                break;
            default:
                cout << "Invalid choice.\n";
        }
    } while (choice != 0);

    return 0;
}
