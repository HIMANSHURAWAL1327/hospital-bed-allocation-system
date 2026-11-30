#include <iostream>
#include <string>
#include <queue>
using namespace std;
const int WARDS = 3;
const int Beds_per_ward = 5;
const int MAX = 100;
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
    queue<int> waiting[WARDS];
    Patient list[MAX];
    int total;

public:
    Hospital() {
        total=0;
        for (int i=0;i<WARDS;i++)
            for (int j=0;j<Beds_per_ward;j++)
                beds[i][j]=0;
    }

    int findFreeBed(int w) {
        for (int j=0;j<Beds_per_ward;j++)
            if (beds[w][j]==0)
                return j;
        return -1;
    }

    int binarySearch(int id) {
        int low=0,high=total-1;
        while (low<=high) {
            int mid=(low+high)/2;
            if (list[mid].id==id)
                return mid;
            if (list[mid].id<id)
                low=mid+1;
            else
                high=mid-1;
        }
        return -1;
    }

    void admitPatient(Patient p) {
        if (total==MAX) {
            cout<<"No space for more records.\n";
            return;
        }
        if (binarySearch(p.id)!=-1) {
            cout<<"This ID already exists.\n";
            return;
        }
        int b=findFreeBed(p.wardType);
        if (b!=-1) {
            beds[p.wardType][b]=p.id;
            p.ward=p.wardType;
            p.bed=b;
            cout<<p.name<<" admitted in "<<WARD_NAMES[p.ward]<<" ward, bed "<<b+1<<"\n";
        }
        else {
            p.ward=-1;
            p.bed=-1;
            waiting[p.wardType].push(p.id);
            cout<<"No bed free in "<<WARD_NAMES[p.wardType]<<" ward, "<<p.name<<" added to queue\n";
        }
        int i=total-1;
        while (i>=0 && list[i].id>p.id) {
            list[i+1]=list[i];
            i--;
        }
        list[i+1]=p;
        total++;
    }

    void dischargePatient(int id) {
        int pos=binarySearch(id);
        if (pos==-1) {
            cout<<"Patient not found.\n";
            return;
        }
        if (list[pos].ward==-1) {
            cout<<"This patient is waiting, not admitted.\n";
            return;
        }
        int w=list[pos].ward;
        int b=list[pos].bed;
        beds[w][b]=0;
        cout<<list[pos].name<<" discharged from "<<WARD_NAMES[w]<<" ward, bed "<<b+1<<"\n";
        for (int i=pos;i<total-1;i++)
            list[i]=list[i+1];
        total--;

        if (!waiting[w].empty()) {
            int nextId=waiting[w].front();
            waiting[w].pop();
            int k=binarySearch(nextId);
            beds[w][b]=nextId;
            list[k].ward=w;
            list[k].bed=b;
            cout<<list[k].name<<" got the bed from queue\n";
        }
    }

    void searchPatient(int id) {
        int pos=binarySearch(id);
        if (pos==-1) {
            cout<<"Patient not found.\n";
            return;
        }
        cout<<"ID: "<<list[pos].id<<"  Name: "<<list[pos].name<<"  Age: "<<list[pos].age<<"\n";
        if (list[pos].ward==-1)
            cout<<"Waiting for a bed\n";
        else
            cout<<WARD_NAMES[list[pos].ward]<<" ward, bed "<<list[pos].bed+1<<"\n";
    }

    void searchInBeds(int id) {
        for (int i=0;i<WARDS;i++) {
            for (int j=0;j<Beds_per_ward;j++) {
                if (beds[i][j]==id) {
                    cout<<"Found in "<<WARD_NAMES[i]<<" ward, bed "<<j+1<<"\n";
                    return;
                }
            }
        }
        cout<<"This patient has no bed.\n";
    }

    void displayBeds() {
        for (int i=0;i<WARDS;i++) {
            cout << WARD_NAMES[i] << " Ward: ";
            for (int j=0;j<Beds_per_ward;j++) {
                if (beds[i][j]==0)cout<< "[Free] ";
                else cout<<"[ID "<<beds[i][j]<< "] ";
            }
            cout<<"\n";
        }
    }

    void displayQueue() {
        int found=0;
        for (int i=0;i<WARDS;i++) {
            if (waiting[i].empty())
                continue;
            found=1;
            queue<int> temp=waiting[i];
            cout<<WARD_NAMES[i]<<" queue: ";
            while (!temp.empty()) {
                cout<<temp.front()<<" ";
                temp.pop();
            }
            cout<<"\n";
        }
        if (found==0)
            cout<<"Nobody is waiting.\n";
    }
};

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
                "7. Exit\n";
        cout<<"Enter your choice: ";
        cin>>choice;

        switch (choice) {
            case 1: {
                Patient p;
                int w;
                cout<<"Enter patient ID: ";
                cin>>p.id;
                cout<<"Enter name: ";
                cin>>p.name;
                cout<<"Enter age: ";
                cin>>p.age;
                cout<<"Ward (1.General 2.ICU 3.Emergency): ";
                cin>>w;
                if (w<1 || w>WARDS) {
                    cout<<"Invalid ward.\n";
                    break;
                }
                p.wardType=w-1;
                h.admitPatient(p);
                break;
            }
            case 2: {
                int id;
                cout<<"Enter patient ID: ";
                cin>>id;
                h.dischargePatient(id);
                break;
            }
            case 3: {
                int id;
                cout<<"Enter patient ID: ";
                cin>>id;
                h.searchPatient(id);
                break;
            }
            case 4: {
                int id;
                cout<<"Enter patient ID: ";
                cin>>id;
                h.searchInBeds(id);
                break;
            }
            case 5:
                h.displayBeds();
                break;
            case 6:
                h.displayQueue();
                break;
            case 7:
                cout<<"Goodbye!\n";
                break;
            default:
                cout<<"Invalid choice.\n";
        }
    } while (choice!=7);

    return 0;
}