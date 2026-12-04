#include <iostream>
#include <vector>
#include <fstream>
#include <string>
#include <limits>
#include <algorithm>
#include <cctype>

using namespace std;

// Structure to store contact information
struct Contact {
    string name;
    string phone;
    string email;
    string address;
};

// Dynamic vector to store contacts
vector<Contact> contacts;

const string FILE_NAME = "contacts.txt";

// Convert string to lowercase for searching
string toLowerCase(string str) {
    transform(str.begin(), str.end(), str.begin(),
        [](unsigned char c) {
            return static_cast<char>(tolower(c));
        });
    return str;
}

// Save contacts to file
void saveContacts() {
    ofstream file(FILE_NAME);

    if (!file) {
        cout << "Error: Unable to save contacts!\n";
        return;
    }

    for (const Contact& c : contacts) {
        file << c.name << '\n'
             << c.phone << '\n'
             << c.email << '\n'
             << c.address << '\n';
    }

    file.close();
    cout << "Contacts saved successfully!\n";
}

// Load contacts from file
void loadContacts() {
    ifstream file(FILE_NAME);

    if (!file) {
        return;
    }

    Contact c;

    while (getline(file, c.name)) {
        if (!getline(file, c.phone) ||
            !getline(file, c.email) ||
            !getline(file, c.address)) {
            break;
        }

        contacts.push_back(c);
    }

    file.close();
}

// Add a new contact
void addContact() {
    Contact c;

    cout << "\nEnter Name: ";
    getline(cin, c.name);

    cout << "Enter Phone: ";
    getline(cin, c.phone);

    cout << "Enter Email: ";
    getline(cin, c.email);

    cout << "Enter Address: ";
    getline(cin, c.address);

    contacts.push_back(c);
    saveContacts();

    cout << "Contact added successfully!\n";
}

// View all contacts
void viewContacts() {
    if (contacts.empty()) {
        cout << "\nNo contacts found!\n";
        return;
    }

    cout << "\n========== ALL CONTACTS ==========\n";

    for (size_t i = 0; i < contacts.size(); i++) {
        cout << "\nContact " << i + 1 << endl;
        cout << "Name: " << contacts[i].name << endl;
        cout << "Phone: " << contacts[i].phone << endl;
        cout << "Email: " << contacts[i].email << endl;
        cout << "Address: " << contacts[i].address << endl;
    }
}

// Search contact by name or phone
void searchContact() {
    string search;
    bool found = false;

    cout << "\nEnter name or phone to search: ";
    getline(cin, search);

    string keyword = toLowerCase(search);

    for (const Contact& c : contacts) {
        if (toLowerCase(c.name).find(keyword) != string::npos ||
            c.phone.find(search) != string::npos) {

            cout << "\nContact Found!\n";
            cout << "Name: " << c.name << endl;
            cout << "Phone: " << c.phone << endl;
            cout << "Email: " << c.email << endl;
            cout << "Address: " << c.address << endl;

            found = true;
        }
    }

    if (!found) {
        cout << "Contact not found!\n";
    }
}

// Edit an existing contact
void editContact() {
    string phone;

    cout << "\nEnter phone number of contact to edit: ";
    getline(cin, phone);

    for (Contact& c : contacts) {
        if (c.phone == phone) {
            cout << "\nContact found. Enter new details.\n";

            cout << "New Name: ";
            getline(cin, c.name);

            cout << "New Phone: ";
            getline(cin, c.phone);

            cout << "New Email: ";
            getline(cin, c.email);

            cout << "New Address: ";
            getline(cin, c.address);

            saveContacts();

            cout << "Contact updated successfully!\n";
            return;
        }
    }

    cout << "Contact not found!\n";
}

// Delete a contact
void deleteContact() {
    string phone;

    cout << "\nEnter phone number of contact to delete: ";
    getline(cin, phone);

    for (size_t i = 0; i < contacts.size(); i++) {
        if (contacts[i].phone == phone) {

            cout << "Are you sure you want to delete "
                 << contacts[i].name << "? (y/n): ";

            char choice;
            cin >> choice;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            if (choice == 'y' || choice == 'Y') {
                contacts.erase(contacts.begin() + i);
                saveContacts();

                cout << "Contact deleted successfully!\n";
            } else {
                cout << "Deletion cancelled.\n";
            }

            return;
        }
    }

    cout << "Contact not found!\n";
}

// Main menu
void displayMenu() {
    cout << "\n";
    cout << "====================================\n";
    cout << "      CONTACT MANAGEMENT SYSTEM\n";
    cout << "====================================\n";
    cout << "1. Add Contact\n";
    cout << "2. View All Contacts\n";
    cout << "3. Search Contact\n";
    cout << "4. Edit Contact\n";
    cout << "5. Delete Contact\n";
    cout << "6. Save Contacts\n";
    cout << "7. Exit\n";
    cout << "====================================\n";
    cout << "Enter your choice: ";
}

int main() {
    loadContacts();

    cout << "Welcome to Contact Management System!\n";
    cout << contacts.size() << " contact(s) loaded from file.\n";

    int choice;

    do {
        displayMenu();

        if (!(cin >> choice)) {
            cout << "\nInvalid input! Please enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice) {
            case 1:
                addContact();
                break;

            case 2:
                viewContacts();
                break;

            case 3:
                searchContact();
                break;

            case 4:
                editContact();
                break;

            case 5:
                deleteContact();
                break;

            case 6:
                saveContacts();
                break;

            case 7:
                saveContacts();
                cout << "\nThank you for using Contact Management System!\n";
                cout << "Goodbye!\n";
                break;

            default:
                cout << "Invalid choice! Please try again.\n";
        }

    } while (choice != 7);

    return 0;
}