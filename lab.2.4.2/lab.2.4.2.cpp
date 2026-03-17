#include <iostream>
#include "WorkTeacher.h"

using namespace std;

#pragma pack(push, 1)
struct MemoryCheck {
    char label[10];
    int items;
    double val;
};
#pragma pack(pop)

int main() {
    WorkTeacher myTeacher("Kovalenko", "17.03.2026", 10);
    int menu;

    do {
        cout << "\n=== TEACHER WORKLOAD SYSTEM ===\n";
        cout << "1. Prof Info | 2. Add Subject | 3. Display All | 4. Memory Stats | 0. Exit\n";
        cout << "Your choice: "; cin >> menu;

        if (menu == 1) cin >> myTeacher;
        else if (menu == 2) {
            Discipline d;
            cin >> d;
            myTeacher.addSubject(d);
        }
        else if (menu == 3) cout << myTeacher << endl;
        else if (menu == 4) {
            cout << "Class size: " << sizeof(WorkTeacher) << " bytes\n";
            cout << "Packed structure: " << sizeof(MemoryCheck) << " bytes\n";
        }
    } while (menu != 0);

    return 0;
}