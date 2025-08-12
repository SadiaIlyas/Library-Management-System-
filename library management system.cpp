#include<iostream>
#include<fstream>
#include<string>
using namespace std;

void addbook() {
    ofstream file("library.txt", ios::app);
    string id, title;

    cin.ignore(); // Clear previous newline
    cout << "Enter book id: ";
    getline(cin, id);

    cout << "Enter the title of the book: ";
    getline(cin, title);

    file << id << "," << title << ",Available\n";
    file.close();

    cout << "Book record added successfully!\n";
}

void showbook() {
    ifstream file("library.txt");
    string line;
    cout << "**** Library Books ****\n";
    while (getline(file, line)) {
        cout << line << endl;
    }
    file.close();
}

void issueORreturnBook(string targetID, string newStatus) {
    ifstream file("library.txt");
    ofstream temp("temp.txt");
    string id, title, status;
    bool found = false;
    bool alreadyIssued = false;

    while (getline(file, id, ',') && getline(file, title, ',') && getline(file, status)) {
        if (id == targetID) {
            found = true;
            if (newStatus == "Issued" && status == "Issued") {
                alreadyIssued = true;
                temp << id << "," << title << "," << status << "\n";
            }
            else {
                temp << id << "," << title << "," << newStatus << "\n";
            }
        } 
        else {
            temp << id << "," << title << "," << status << "\n";
        }
    }

    file.close();
    temp.close();
    remove("library.txt");
    rename("temp.txt", "library.txt");

    if (found) {
        if (alreadyIssued) {
            cout << "Sorry! This book is already issued!\n";
        } 
        else {
            cout << "*** Book status updated successfully ***\n";
        }
    }
    else {
        cout << "**** Book not found ****\n";
    }
}

int main() {
    cout<<"welcome to sadia learning management system ";
    int choice;
    while (true) {
        cout << "\n1. Add Book\n2. Show Books\n3. Issue Book\n4. Return Book\n5. Exit\n";
        cin >> choice;

        if (choice == 1)
            addbook();
        else if (choice == 2)
            showbook();
        else if (choice == 3) {
            cin.ignore();
            string id;
            cout << "Enter book id to issue: ";
            getline(cin, id);
            issueORreturnBook(id, "Issued");
        }
        else if (choice == 4) {
            cin.ignore();
            string id;
            cout << "Enter book id to return: ";
            getline(cin, id);
            issueORreturnBook(id, "Available");
        }
        else if (choice == 5) {
            cout << "*** Thanks for coming ***\n";
            break;
        }
        else
            cout << "Invalid input, please enter a valid choice.\n";
    }
    return 0;
}
