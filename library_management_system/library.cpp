
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <cstdlib>
#include <cctype>
#include <limits>
#include <windows.h>

using namespace std;

// ==========================================
//             CONSOLE COLORS
// ==========================================

bool darkMode = true;

void color(int c) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), c);
}

void clearScreen() {
    system("cls");
}

void pauseScreen() {
    color(8);
    cout << "\n  Press ENTER to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
    color(7);
}

// ==========================================
//              THEME TOGGLE (D KEY)
// ==========================================

void toggleTheme() {

    darkMode = !darkMode;

    if (darkMode) {
        system("color 07");
        color(7);
        cout << "\n  Display theme changed to DARK MODE.\n";
    }
    else {
        system("color 70");
        color(112);
        cout << "\n  Display theme changed to LIGHT MODE.\n";
    }
}

string shorten(string text, int width) {
    if (text.length() > width)
        return text.substr(0, width - 3) + "...";

    return text;
}

// ==========================================
//              DESIGN HEADER
// ==========================================

void header() {

    color(11);

    cout << "\n";
    cout << "  ================================================================\n";
    cout << "                   SMART LIBRARY MANAGEMENT\n";
    cout << "  ================================================================\n";

    color(8);
    cout << "                    BOOKS | MEMBERS | RECORDS\n";

    color(11);
    cout << "  ----------------------------------------------------------------\n";

    color(7);
}

void sectionTitle(string title) {

    color(14);
    cout << "\n  >>> " << title << "\n";

    color(8);
    cout << "  ---------------------------------------------------------------\n";

    color(7);
}

void successMessage(string message) {
    color(10);
    cout << "\n  [SUCCESS] " << message << "\n";
    color(7);
}

void errorMessage(string message) {
    color(12);
    cout << "\n  [ERROR] " << message << "\n";
    color(7);
}

// ==========================================
//                  GENRE
// ==========================================

enum Genre {
    fiction, nonfiction, periodical, biography, children
};

string genreName(Genre g) {

    switch (g) {
        case fiction: return "Fiction";
        case nonfiction: return "Nonfiction";
        case periodical: return "Periodical";
        case biography: return "Biography";
        case children: return "Children";
    }

    return "Unknown";
}

// ==========================================
//                ACTIVITY
// ==========================================

enum Activity {
    check_out, check_in
};

// ==========================================
//                BOOK CLASS
// ==========================================

class Book {

private:

    string ISBN, title, author;
    int copyrightDate;
    bool checked_out;
    Genre genre;

public:

    Book(string i, string t, string a, int d, Genre g) {

        ISBN = i;
        title = t;
        author = a;
        copyrightDate = d;
        genre = g;
        checked_out = false;
    }

    string getISBN() { return ISBN; }
    string getTitle() { return title; }
    string getAuthor() { return author; }

    int getCopyrightDate() {
        return copyrightDate;
    }

    bool isCheckedOut() {
        return checked_out;
    }

    Genre getGenre() {
        return genre;
    }

    void checkOut() {
        checked_out = true;
    }

    void checkIn() {
        checked_out = false;
    }

    void setCheckedOut(bool status) {
        checked_out = status;
    }

    bool operator==(Book b) {
        return ISBN == b.ISBN;
    }

    bool operator!=(Book b) {
        return ISBN != b.ISBN;
    }

    friend ostream& operator<<(ostream& out, Book b) {

        out << "Title: " << b.title << endl;
        out << "Author: " << b.author << endl;
        out << "ISBN: " << b.ISBN << endl;
        out << "Genre: " << genreName(b.genre) << endl;

        return out;
    }
};

// ==========================================
//                PATRON CLASS
// ==========================================

class Patron {

private:

    string username, cardNumber;
    int owedFees;

public:

    Patron(string u, string c, int f) {

        username = u;
        cardNumber = c;
        owedFees = f;
    }

    string getUsername() {
        return username;
    }

    string getCardNumber() {
        return cardNumber;
    }

    int getOwedFees() {
        return owedFees;
    }

    bool owesFees() {
        return owedFees > 0;
    }

    void setFees(int f) {
        owedFees = f;
    }
};

// ==========================================
//              TRANSACTION CLASS
// ==========================================

class Transaction {

private:

    Book book;
    Patron patron;
    Activity activity;
    string date;

public:

    Transaction(Book b, Patron p, Activity a, string d)
        : book(b), patron(p), activity(a), date(d) {
    }

    void display() {

        cout << left
             << setw(23) << shorten(book.getTitle(), 21)
             << setw(20) << shorten(patron.getUsername(), 18);

        if (activity == check_out) {
            color(10);
            cout << setw(16) << "Borrowed";
        }
        else {
            color(11);
            cout << setw(16) << "Returned";
        }

        color(7);

        cout << date << endl;
    }
};

// ==========================================
//               LIBRARY CLASS
// ==========================================

class Library {

private:

    vector<Book> books;
    vector<Patron> patrons;
    vector<Transaction> transactions;

public:

    // --------------------------------------
    // LOAD BOOKS
    // --------------------------------------

    void loadBooks() {

        ifstream file("books.txt");

        if (!file) {
            ofstream newFile("books.txt");
            newFile.close();
            return;
        }

        string line;

        while (getline(file, line)) {
            if (line.empty()) continue;

            stringstream ss(line);
            string isbn, title, author;
            string yearText, genreText, statusText;

            if (!getline(ss, isbn, '|') ||
                !getline(ss, title, '|') ||
                !getline(ss, author, '|') ||
                !getline(ss, yearText, '|') ||
                !getline(ss, genreText, '|') ||
                !getline(ss, statusText)) {
                continue;
            }

            try {
                int year = stoi(yearText);
                int g = stoi(genreText);
                int status = stoi(statusText);

                if (isbn.empty() || title.empty() || author.empty() ||
                    g < 0 || g > 4 || (status != 0 && status != 1)) {
                    continue;
                }

                Book b(isbn, title, author, year, (Genre)g);
                b.setCheckedOut(status);
                books.push_back(b);
            }
            catch (...) {
                continue;
            }
        }

        file.close();
    }

    // --------------------------------------
    // LOAD PATRONS
    // --------------------------------------

    void loadPatrons() {

        ifstream file("patrons.txt");

        if (!file) {
            ofstream newFile("patrons.txt");
            newFile.close();
            return;
        }

        string line;

        while (getline(file, line)) {
            if (line.empty()) continue;

            stringstream ss(line);
            string username, card, feesText;

            if (!getline(ss, username, '|') ||
                !getline(ss, card, '|') ||
                !getline(ss, feesText)) {
                continue;
            }

            try {
                int fees = stoi(feesText);

                if (username.empty() || card.empty() || fees < 0) {
                    continue;
                }

                Patron p(username, card, fees);
                patrons.push_back(p);
            }
            catch (...) {
                continue;
            }
        }

        file.close();
    }

    // --------------------------------------
    // SAVE BOOKS
    // --------------------------------------

    void saveBooks() {

        ofstream file("books.txt");

        if (!file) {
            errorMessage("Could not save books.");
            return;
        }

        for (int i = 0; i < books.size(); i++) {

            file << books[i].getISBN() << "|"
                 << books[i].getTitle() << "|"
                 << books[i].getAuthor() << "|"
                 << books[i].getCopyrightDate() << "|"
                 << books[i].getGenre() << "|"
                 << books[i].isCheckedOut() << endl;
        }

        file.close();
    }

    // --------------------------------------
    // SAVE PATRONS
    // --------------------------------------

    void savePatrons() {

        ofstream file("patrons.txt");

        if (!file) {
            errorMessage("Could not save patrons.");
            return;
        }

        for (int i = 0; i < patrons.size(); i++) {

            file << patrons[i].getUsername() << "|"
                 << patrons[i].getCardNumber() << "|"
                 << patrons[i].getOwedFees() << endl;
        }

        file.close();
    }

    // --------------------------------------
    // DASHBOARD STATISTICS
    // --------------------------------------

    int availableBooks() {

        int count = 0;

        for (int i = 0; i < books.size(); i++) {

            if (!books[i].isCheckedOut())
                count++;
        }

        return count;
    }

    int borrowedBooks() {

        int count = 0;

        for (int i = 0; i < books.size(); i++) {

            if (books[i].isCheckedOut())
                count++;
        }

        return count;
    }

    int totalFees() {

        int total = 0;

        for (int i = 0; i < patrons.size(); i++) {
            total += patrons[i].getOwedFees();
        }

        return total;
    }

    void dashboard() {

        header();

        sectionTitle("LIBRARY DASHBOARD");

        color(11);
        cout << "\n  LIBRARY OVERVIEW\n\n";

        color(14);
        cout << "  +----------------------+  +----------------------+\n";
        cout << "  | TOTAL BOOKS          |  | REGISTERED MEMBERS   |\n";

        color(10);
        cout << "  | " << left << setw(20) << books.size()
             << "|  | " << setw(20) << patrons.size() << "|\n";

        color(14);
        cout << "  +----------------------+  +----------------------+\n";

        cout << "  | AVAILABLE BOOKS      |  | BORROWED BOOKS       |\n";

        color(10);
        cout << "  | " << setw(20) << availableBooks()
             << "|  | " << setw(20) << borrowedBooks() << "|\n";

        color(14);
        cout << "  +----------------------+  +----------------------+\n";

        cout << "  | OUTSTANDING FEES     |\n";

        color(12);
        cout << "  | " << setw(20) << totalFees() << "|\n";

        color(14);
        cout << "  +----------------------+\n";

        color(8);
        cout << "\n  Keep track of your books and members easily.\n";

        color(7);
    }

    // --------------------------------------
    // ADD BOOK
    // --------------------------------------

    void addBook(Book b) {

        for (int i = 0; i < books.size(); i++) {

            if (books[i].getISBN() == b.getISBN()) {

                errorMessage("A book with this ISBN already exists.");
                return;
            }
        }

        books.push_back(b);

        saveBooks();

        successMessage("Book added successfully.");
    }

    // --------------------------------------
    // ADD PATRON
    // --------------------------------------

    void addPatron(Patron p) {

        for (int i = 0; i < patrons.size(); i++) {

            if (patrons[i].getCardNumber() == p.getCardNumber()) {

                errorMessage("This card number is already registered.");
                return;
            }
        }

        patrons.push_back(p);

        savePatrons();

        successMessage("Patron registered successfully.");
    }

    // --------------------------------------
    // DISPLAY BOOK CATALOG
    // --------------------------------------

    void displayBooks() {

        sectionTitle("BOOK COLLECTION");

        if (books.empty()) {

            errorMessage("No books available in the library.");
            return;
        }

        color(11);

        cout << "\n";
        cout << left
             << setw(6) << "No."
             << setw(22) << "BOOK TITLE"
             << setw(19) << "AUTHOR"
             << setw(14) << "ISBN"
             << setw(13) << "GENRE"
             << setw(10) << "YEAR"
             << "STATUS\n";

        color(8);

        cout << "  -------------------------------------------------------------------------------\n";

        for (int i = 0; i < books.size(); i++) {

            color(7);

            cout << left
                 << setw(6) << i + 1
                 << setw(22) << shorten(books[i].getTitle(), 19)
                 << setw(19) << shorten(books[i].getAuthor(), 16)
                 << setw(14) << books[i].getISBN()
                 << setw(13) << genreName(books[i].getGenre())
                 << setw(10) << books[i].getCopyrightDate();

            if (books[i].isCheckedOut()) {

                color(12);
                cout << "Borrowed\n";
            }
            else {

                color(10);
                cout << "Available\n";
            }
        }

        color(8);
        cout << "  -------------------------------------------------------------------------------\n";

        color(7);
        cout << "\n  Total books: " << books.size() << endl;
    }

    // --------------------------------------
    // DISPLAY PATRONS
    // --------------------------------------

    void displayPatrons() {

        sectionTitle("REGISTERED LIBRARY MEMBERS");

        if (patrons.empty()) {

            errorMessage("No members registered.");
            return;
        }

        color(11);

        cout << "\n";
        cout << left
             << setw(7) << "No."
             << setw(27) << "MEMBER NAME"
             << setw(22) << "CARD NUMBER"
             << "OWED FEES\n";

        color(8);
        cout << "  ---------------------------------------------------------------\n";

        for (int i = 0; i < patrons.size(); i++) {

            color(7);

            cout << left
                 << setw(7) << i + 1
                 << setw(27) << shorten(patrons[i].getUsername(), 24)
                 << setw(22) << patrons[i].getCardNumber();

            if (patrons[i].owesFees()) {

                color(12);
                cout << patrons[i].getOwedFees() << "  [UNPAID]\n";
            }
            else {

                color(10);
                cout << "0  [CLEAR]\n";
            }
        }

        color(8);
        cout << "  ---------------------------------------------------------------\n";

        color(7);
        cout << "\n  Total registered members: " << patrons.size() << endl;
    }

    // --------------------------------------
    // SEARCH BOOK BY TITLE
    // --------------------------------------

    void searchBook(string searchTitle) {

        sectionTitle("BOOK SEARCH");

        bool found = false;

        for (int i = 0; i < books.size(); i++) {

            string title = books[i].getTitle();

            string search = searchTitle;

            for (int j = 0; j < title.length(); j++)
                title[j] = tolower((unsigned char)title[j]);

            for (int j = 0; j < search.length(); j++)
                search[j] = tolower((unsigned char)search[j]);

            if (title.find(search) != string::npos) {

                found = true;

                cout << "\n  Book: " << books[i].getTitle();
                cout << "\n  Author: " << books[i].getAuthor();
                cout << "\n  ISBN: " << books[i].getISBN();
                cout << "\n  Genre: " << genreName(books[i].getGenre());
                cout << "\n  Year: " << books[i].getCopyrightDate();

                cout << "\n  Status: ";

                if (books[i].isCheckedOut()) {
                    color(12);
                    cout << "Borrowed\n";
                }
                else {
                    color(10);
                    cout << "Available\n";
                }

                color(7);
                cout << "  ----------------------------------------\n";
            }
        }

        if (!found)
            errorMessage("No matching book found.");
    }

    // --------------------------------------
    // BORROW BOOK
    // --------------------------------------

    void borrowBook(string isbn, string card, string date) {

        int bookIndex = -1;
        int patronIndex = -1;

        for (int i = 0; i < books.size(); i++) {

            if (books[i].getISBN() == isbn) {
                bookIndex = i;
                break;
            }
        }

        for (int i = 0; i < patrons.size(); i++) {

            if (patrons[i].getCardNumber() == card) {
                patronIndex = i;
                break;
            }
        }

        if (bookIndex == -1) {
            errorMessage("Book not found.");
            return;
        }

        if (patronIndex == -1) {
            errorMessage("Patron not found.");
            return;
        }

        if (patrons[patronIndex].owesFees()) {
            errorMessage("Member has outstanding library fees.");
            return;
        }

        if (books[bookIndex].isCheckedOut()) {
            errorMessage("This book is already borrowed.");
            return;
        }

        books[bookIndex].checkOut();

        Transaction t(books[bookIndex], patrons[patronIndex],
                      check_out, date);

        transactions.push_back(t);

        saveBooks();

        successMessage("Book borrowed successfully.");
    }

    // --------------------------------------
    // RETURN BOOK
    // --------------------------------------

    void returnBook(string isbn, string card, string date) {

        int bookIndex = -1;
        int patronIndex = -1;

        for (int i = 0; i < books.size(); i++) {

            if (books[i].getISBN() == isbn) {
                bookIndex = i;
                break;
            }
        }

        for (int i = 0; i < patrons.size(); i++) {

            if (patrons[i].getCardNumber() == card) {
                patronIndex = i;
                break;
            }
        }

        if (bookIndex == -1 || patronIndex == -1) {
            errorMessage("Book or patron not found.");
            return;
        }

        if (!books[bookIndex].isCheckedOut()) {
            errorMessage("This book has not been borrowed.");
            return;
        }

        books[bookIndex].checkIn();

        Transaction t(books[bookIndex], patrons[patronIndex],
                      check_in, date);

        transactions.push_back(t);

        saveBooks();

        successMessage("Book returned successfully.");
    }

    // --------------------------------------
    // UPDATE PATRON FEES
    // --------------------------------------

    void updateFees(string card, int fees) {

        for (int i = 0; i < patrons.size(); i++) {

            if (patrons[i].getCardNumber() == card) {

                patrons[i].setFees(fees);

                savePatrons();

                successMessage("Patron fees updated successfully.");
                return;
            }
        }

        errorMessage("Patron not found.");
    }

    // --------------------------------------
    // DISPLAY PATRONS WITH FEES
    // --------------------------------------

    void displayPatronsWithFees() {

        sectionTitle("MEMBERS WITH OUTSTANDING FEES");

        bool found = false;

        for (int i = 0; i < patrons.size(); i++) {

            if (patrons[i].owesFees()) {

                found = true;

                color(12);

                cout << "\n  Member: " << patrons[i].getUsername();
                cout << "\n  Card: " << patrons[i].getCardNumber();
                cout << "\n  Outstanding fees: " << patrons[i].getOwedFees();
                cout << "\n  ----------------------------------------\n";
            }
        }

        if (!found) {

            color(10);
            cout << "\n  No members have outstanding fees.\n";
        }

        color(7);
    }

    // --------------------------------------
    // DISPLAY TRANSACTIONS
    // --------------------------------------

    void displayTransactions() {

        sectionTitle("LIBRARY TRANSACTION HISTORY");

        if (transactions.empty()) {

            errorMessage("No transactions available in this session.");
            return;
        }

        color(11);

        cout << "\n";
        cout << left
             << setw(23) << "BOOK TITLE"
             << setw(20) << "MEMBER"
             << setw(16) << "ACTIVITY"
             << "DATE\n";

        color(8);
        cout << "  ------------------------------------------------------------------\n";

        for (int i = 0; i < transactions.size(); i++) {
            transactions[i].display();
        }

        color(8);
        cout << "  ------------------------------------------------------------------\n";

        color(7);
    }

};

// ==========================================
//               MAIN FUNCTION
// ==========================================

int main() {

    Library library;

    // LOAD SAVED INFORMATION

    color(11);

    cout << "\n\n  Initializing Smart Library System...\n";

    color(10);
    cout << "  Loading books and members...\n";

    library.loadBooks();
    library.loadPatrons();

    system("timeout /t 1 > nul");

    int choice;

    do {

        clearScreen();

        // DASHBOARD

        library.dashboard();

        // MAIN MENU

        sectionTitle("MAIN MENU");

        color(11);
        cout << "\n  BOOK MANAGEMENT\n";

        color(7);
        cout << "  1.  Add New Book\n";
        cout << "  2.  View Book Collection\n";
        cout << "  3.  Search Book by Title\n";

        color(11);
        cout << "\n  MEMBER MANAGEMENT\n";

        color(7);
        cout << "  4.  Register New Member\n";
        cout << "  5.  View Registered Members\n";
        cout << "  6.  Update Member Fees\n";
        cout << "  7.  View Members With Outstanding Fees\n";

        color(11);
        cout << "\n  LIBRARY OPERATIONS\n";

        color(7);
        cout << "  8.  Borrow a Book\n";
        cout << "  9.  Return a Book\n";
        cout << "  10. View Transaction History\n";

        color(14);
        cout << "\n  D.  Toggle Display Theme\n";

        color(12);
        cout << "\n  0.  Exit System\n";

        color(14);
        cout << "\n  ---------------------------------------------------------------\n";

        color(10);
        cout << "  Enter your choice: ";

        color(7);

        // Check for D/d before reading the numeric menu choice.
        // This keeps option 10 working correctly.

        cin >> ws;

        if (cin.peek() == 'D' || cin.peek() == 'd') {

            char themeChoice;
            cin >> themeChoice;

            clearScreen();
            header();

            toggleTheme();

            pauseScreen();

            continue;
        }

        if (!(cin >> choice)) {

            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            errorMessage("Please enter a valid number or D.");
            pauseScreen();
            continue;
        }

        clearScreen();
        header();

        // ----------------------------------
        // 1. ADD BOOK
        // ----------------------------------

        if (choice == 1) {

            sectionTitle("REGISTER A NEW BOOK");

            string isbn, title, author;
            int year, g;

            cout << "\n  Enter ISBN: ";
            cin >> isbn;

            cout << "  Enter book title: ";
            cin >> ws;
            getline(cin, title);

            cout << "  Enter author name: ";
            getline(cin, author);

            cout << "  Enter copyright year: ";
            cin >> year;

            sectionTitle("SELECT BOOK GENRE");

            cout << "\n  0. Fiction\n";
            cout << "  1. Nonfiction\n";
            cout << "  2. Periodical\n";
            cout << "  3. Biography\n";
            cout << "  4. Children\n";

            cout << "\n  Select genre: ";
            cin >> g;

            if (g < 0 || g > 4) {

                errorMessage("Invalid genre selection.");
            }
            else if (year < 0 || year > 9999) {

                errorMessage("Invalid copyright year.");
            }
            else {

                Book b(isbn, title, author, year, (Genre)g);

                library.addBook(b);
            }
        }

        // ----------------------------------
        // 2. DISPLAY BOOKS
        // ----------------------------------

        else if (choice == 2) {

            library.displayBooks();
        }

        // ----------------------------------
        // 3. SEARCH BOOK
        // ----------------------------------

        else if (choice == 3) {

            string title;

            sectionTitle("SEARCH LIBRARY COLLECTION");

            cout << "\n  Enter book title or keyword: ";
            cin >> ws;
            getline(cin, title);

            library.searchBook(title);
        }

        // ----------------------------------
        // 4. REGISTER PATRON
        // ----------------------------------

        else if (choice == 4) {

            string username, card;
            int fees;

            sectionTitle("REGISTER NEW MEMBER");

            cout << "\n  Enter member name: ";
            cin >> ws;
            getline(cin, username);

            cout << "  Enter card number: ";
            cin >> card;

            cout << "  Enter owed fees: ";
            cin >> fees;

            if (fees < 0) {

                errorMessage("Fees cannot be negative.");
            }
            else {

                Patron p(username, card, fees);

                library.addPatron(p);
            }
        }

        // ----------------------------------
        // 5. DISPLAY PATRONS
        // ----------------------------------

        else if (choice == 5) {

            library.displayPatrons();
        }

        // ----------------------------------
        // 6. UPDATE FEES
        // ----------------------------------

        else if (choice == 6) {

            string card;
            int fees;

            sectionTitle("UPDATE MEMBER FEES");

            cout << "\n  Enter member card number: ";
            cin >> card;

            cout << "  Enter new fees: ";
            cin >> fees;

            if (fees < 0) {

                errorMessage("Fees cannot be negative.");
            }
            else {

                library.updateFees(card, fees);
            }
        }

        // ----------------------------------
        // 7. MEMBERS WITH FEES
        // ----------------------------------

        else if (choice == 7) {

            library.displayPatronsWithFees();
        }

        // ----------------------------------
        // 8. BORROW BOOK
        // ----------------------------------

        else if (choice == 8) {

            string isbn, card, date;

            sectionTitle("BOOK BORROWING");

            cout << "\n  Enter book ISBN: ";
            cin >> isbn;

            cout << "  Enter member card number: ";
            cin >> card;

            cout << "  Enter date (DD/MM/YYYY): ";
            cin >> date;

            library.borrowBook(isbn, card, date);
        }

        // ----------------------------------
        // 9. RETURN BOOK
        // ----------------------------------

        else if (choice == 9) {

            string isbn, card, date;

            sectionTitle("BOOK RETURN");

            cout << "\n  Enter book ISBN: ";
            cin >> isbn;

            cout << "  Enter member card number: ";
            cin >> card;

            cout << "  Enter date (DD/MM/YYYY): ";
            cin >> date;

            library.returnBook(isbn, card, date);
        }

        // ----------------------------------
        // 10. TRANSACTIONS
        // ----------------------------------

        else if (choice == 10) {

            library.displayTransactions();
        }

        // ----------------------------------
        // EXIT
        // ----------------------------------

        else if (choice == 0) {

            clearScreen();

            header();

            color(10);

            cout << "\n\n";
            cout << "          THANK YOU FOR USING OUR LIBRARY!\n";
            cout << "                 SEE YOU AGAIN!\n";

            color(14);

            cout << "\n          FINAL LIBRARY STATISTICS\n";

            cout << "\n          Total Books: "
                 << library.availableBooks() + library.borrowedBooks();

            cout << "\n          Available Books: "
                 << library.availableBooks();

            cout << "\n          Borrowed Books: "
                 << library.borrowedBooks();

            cout << "\n          Registered Members: "
                 << "\n";

            color(7);
        }

        else {

            errorMessage("Invalid menu option. Please try again.");
        }

        if (choice != 0) {
            pauseScreen();
        }

    } while (choice != 0);

    return 0;
}
