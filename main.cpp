#include <iostream>
#include <string>
using namespace std;
const int WARDS = 3;
const int Beds_per_ward = 5;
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
    int beds[WARDS][Beds_per_ward];   

public:
    Hospital() {
        for (int i=0;i<WARDS;i++)
            for (int j=0;j<Beds_per_ward;j++)
                beds[i][j]=0;
    }

    void displayBeds() const {
        for (int i=0;i<WARDS;i++) {
            cout << WARD_NAMES[i] << " Ward: ";
            for (int j=0;j<Beds_per_ward;j++) {
                if (beds[i][j]==0)cout<< "[Free] ";
                else cout<<"[ID "<<beds[i][j]<< "] ";
            }
            cout<<"\n";
        }
    }
};

int main() {
    Hospital h;
    int choice;

    do {
        cout << "\n===== HOSPITAL BED ALLOCATION SYSTEM =====\n"
                "1. Display Bed Status\n"
                "2. Exit\n";
       cout<<"Enter your choice: ";
        cin>>choice;

        switch (choice) {
            case 1:
                h.displayBeds();
                break;
            case 2:
                cout<<"Goodbye!\n";
                break;
            default:
                cout<<"Invalid choice.\n";
        }
    } while (choice!=2);

    return 0;
}