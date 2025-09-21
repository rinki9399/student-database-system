#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
using namespace std;

struct Book {
    int id;
    string title;
    string author;
    bool isIssued;
};

class Library {
    vector<Book> books;
    const string filename = "library_db.txt";

public:
    Library() {
        loadFromFile();
    }

    void addBook(int id, string title, string author) {
        Book b = {id, title, author, false};
        books.push_back(b);
        saveToFile();
        cout << "Book added successfully!\n";
    }

    void displayBooks() {
        cout << left << setw(5) << "ID" 
             << setw(20) << "Title" 
             << setw(20) << "Author" 
             << setw(10) << "Issued\n";
        cout << "------------------------------------------------------\n";
        for (auto &b : books) {
            cout << left << setw(5) << b.id 
                 << setw(20) << b.title 
                 << setw(20) << b.author 
                 << setw(10) << (b.isIssued ? "Yes" : "No") << "\n";
        }
    }

    void issueBook(int id) {
        for (auto &b : books) {
            if (b.id == id) {
                if (!b.isIssued) {
                    b.isIssued = true;
                    saveToFile();
                    cout << "Book issued successfully!\n";
                    return;
                } else {
                    cout << "Book already issued!\n";
                    return;
                }
            }
        }
        cout << "Book not found!\n";
    }

    void returnBook(int id) {
        for (auto &b : books) {
            if (b.id == id) {
                if (b.isIssued) {
                    b.isIssued = false;
                    saveToFile();
                    cout << "Book returned successfully!\n";
                    return;
                } else {
                    cout << "Book was not issued!\n";
                    return;
                }
            }
        }
        cout << "Book not found!\n";
    }

    void searchBook(string title) {
        for (auto &b : books) {
            if (b.title == title) {
                cout << "Book Found -> ID: " << b.id 
                     << ", Author: " << b.author 
                     << ", Issued: " << (b.isIssued ? "Yes" : "No") << "\n";
                return;
            }
        }
        cout << "Book not found!\n";
    }

private:
    void saveToFile() {
        ofstream fout(filename);
        for (auto &b : books) {
            fout << b.id << "," << b.title << "," 
                 << b.author << "," << b.isIssued << "\n";
        }
        fout.close();
    }

    void loadFromFile() {
        ifstream fin(filename);
        if (!fin) return;
        books.clear();
        string line;
        while (getline(fin, line)) {
            Book b;
            size_t pos1 = line.find(',');
            size_t pos2 = line.find(',', pos1 + 1);
            size_t pos3 = line.find(',', pos2 + 1);

            b.id = stoi(line.substr(0, pos1));
            b.title = line.substr(pos1 + 1, pos2 - pos1 - 1);
            b.author = line.substr(pos2 + 1, pos3 - pos2 - 1);
            b.isIssued = stoi(line.substr(pos3 + 1));

            books.push_back(b);
        }
        fin.close();
    }
};

int main() {
    Library lib;
    int choice, id;
    string title, author;

    while (true) {
        cout << "\n===== Library Menu =====\n";
        cout << "1. Add Book\n2. Display Books\n3. Issue Book\n4. Return Book\n5. Search Book\n6. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter Book ID: ";
            cin >> id;
            cin.ignore();
            cout << "Enter Title: ";
            getline(cin, title);
            cout << "Enter Author: ";
            getline(cin, author);
            lib.addBook(id, title, author);
            break;
        case 2:
            lib.displayBooks();
            break;
        case 3:
            cout << "Enter Book ID to issue: ";
            cin >> id;
            lib.issueBook(id);
            break;
        case 4:
            cout << "Enter Book ID to return: ";
            cin >> id;
            lib.returnBook(id);
            break;
        case 5:
            cin.ignore();
            cout << "Enter Title to search: ";
            getline(cin, title);
            lib.searchBook(title);
            break;
        case 6:
            cout << "Exiting...\n";
            return 0;
        default:
            cout << "Invalid choice!\n";
        }
    }
}
