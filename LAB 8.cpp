#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
using namespace std;

class Member {
public:
    int id;
    string name;
    int age;
    string membershipType; // e.g. Monthly, Quarterly, Annual

    void input() {
        cout << "\nEnter Member ID: ";
        cin >> id;
        cin.ignore();
        cout << "Enter Name: ";
        getline(cin, name);
        cout << "Enter Age: ";
        cin >> age;
        cin.ignore();
        cout << "Enter Membership Type (Monthly/Quarterly/Annual): ";
        getline(cin, membershipType);
    }

    void display() const {
        cout << left << setw(10) << id
             << setw(20) << name
             << setw(10) << age
             << setw(15) << membershipType << endl;
    }
};

void addMember() {
    Member m;
    m.input();

    ofstream file("members.dat", ios::binary | ios::app);
    file.write(reinterpret_cast<char*>(&m), sizeof(m));
    file.close();

    cout << "\n✅ Member added successfully!\n";
}

void viewAllMembers() {
    ifstream file("members.dat", ios::binary);
    if (!file) {
        cout << "⚠️ No member records found!\n";
        return;
    }

    Member m;
    cout << "\n--- Member List ---\n";
    cout << left << setw(10) << "ID"
         << setw(20) << "Name"
         << setw(10) << "Age"
         << setw(15) << "Membership" << endl;
    cout << "------------------------------------------------\n";

    while (file.read(reinterpret_cast<char*>(&m), sizeof(m))) {
        m.display();
    }
    file.close();
}

void searchMember() {
    int id;
    cout << "\nEnter Member ID to search: ";
    cin >> id;

    ifstream file("members.dat", ios::binary);
    if (!file) {
        cout << "⚠️ File not found!\n";
        return;
    }

    Member m;
    bool found = false;
    while (file.read(reinterpret_cast<char*>(&m), sizeof(m))) {
        if (m.id == id) {
            cout << "\n--- Member Found ---\n";
            m.display();
            found = true;
            break;
        }
    }

    if (!found) cout << "❌ Member not found!\n";
    file.close();
}

void updateMember() {
    int id;
    cout << "\nEnter Member ID to update: ";
    cin >> id;

    fstream file("members.dat", ios::binary | ios::in | ios::out);
    if (!file) {
        cout << "⚠️ File not found!\n";
        return;
    }

    Member m;
    bool found = false;
    while (file.read(reinterpret_cast<char*>(&m), sizeof(m))) {
        if (m.id == id) {
            cout << "\nEnter new details:\n";
            m.input();

            int pos = -1 * static_cast<int>(sizeof(m));
            file.seekp(pos, ios::cur);
            file.write(reinterpret_cast<char*>(&m), sizeof(m));
            cout << "\n✅ Member updated successfully!\n";
            found = true;
            break;
        }
    }

    if (!found) cout << "❌ Member not found!\n";
    file.close();
}

void deleteMember() {
    int id;
    cout << "\nEnter Member ID to delete: ";
    cin >> id;

    ifstream file("members.dat", ios::binary);
    ofstream temp("temp.dat", ios::binary);
    if (!file) {
        cout << "⚠️ File not found!\n";
        return;
    }

    Member m;
    bool found = false;
    while (file.read(reinterpret_cast<char*>(&m), sizeof(m))) {
        if (m.id != id) {
            temp.write(reinterpret_cast<char*>(&m), sizeof(m));
        } else {
            found = true;
        }
    }

    file.close();
    temp.close();
    remove("members.dat");
    rename("temp.dat", "members.dat");

    if (found) cout << "✅ Member deleted successfully!\n";
    else cout << "❌ Member not found!\n";
}

int main() {
    int choice;

    do {
        cout << "\n==============================\n";
        cout << "     🏋️ Gym Management Menu\n";
        cout << "==============================\n";
        cout << "1. Add Member\n";
        cout << "2. View All Members\n";
        cout << "3. Search Member\n";
        cout << "4. Update Member\n";
        cout << "5. Delete Member\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addMember(); break;
            case 2: viewAllMembers(); break;
            case 3: searchMember(); break;
            case 4: updateMember(); break;
            case 5: deleteMember(); break;
            case 0: cout << "👋 Exiting... Thank you!\n"; break;
            default: cout << "❌ Invalid choice!\n";
        }
    } while (choice != 0);

    return 0;
}
