// LibTrack - library management system in C++
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct Book {
    int id;
    string title;
    string author;
    bool borrowed = false;
    string borrower;
    int dueDay = 0; // day number of return
};

vector<Book> books;
int today = 10; // demo clock: day 10 of the month

void addBook(int id, const string& t, const string& a) { books.push_back({id, t, a}); }

Book* findBook(int id) {
    for (auto& b : books)
        if (b.id == id) return &b;
    return nullptr;
}

bool borrow(int id, const string& member, int days) {
    Book* b = findBook(id);
    if (!b || b->borrowed) return false;
    b->borrowed = true;
    b->borrower = member;
    b->dueDay = today + days;
    return true;
}

bool giveBack(int id) {
    Book* b = findBook(id);
    if (!b || !b->borrowed) return false;
    b->borrowed = false;
    b->borrower = "";
    return true;
}

void overdueReport() {
    cout << "Overdue books (day " << today << "):\n";
    bool any = false;
    for (auto& b : books)
        if (b.borrowed && b.dueDay < today) {
            cout << "  '" << b.title << "' held by " << b.borrower
                 << ", " << today - b.dueDay << " day(s) late\n";
            any = true;
        }
    if (!any) cout << "  none\n";
}

int main() {
    addBook(1, "Clean Code", "Robert C. Martin");
    addBook(2, "The Pragmatic Programmer", "Hunt & Thomas");
    addBook(3, "Introduction to Algorithms", "Cormen et al.");
    borrow(1, "Ahmed", 7);   // due day 17 -> fine
    borrow(2, "Mona", 3);    // due day 13 -> fine
    Book* b3 = findBook(3);
    borrow(3, "Omar", 14);
    b3->dueDay = 6;          // simulate an old loan still out
    giveBack(2);
    cout << "Catalog:\n";
    for (auto& b : books)
        cout << "  [" << b.id << "] " << b.title << (b.borrowed ? " (out)" : " (shelf)") << "\n";
    overdueReport();
    ofstream out("libtrack.db");
    for (auto& b : books) out << b.id << '|' << b.title << '|' << b.borrowed << '\n';
    cout << "Saved to libtrack.db\n";
    return 0;
}
