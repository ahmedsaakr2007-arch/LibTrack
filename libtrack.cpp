#error "gate proof: this line must stop the build"
// LibTrack - library loans in C++
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

struct Book {
    int id;
    string title;
    string author;
    bool borrowed = false;
    string borrower;
    int dueDay = 0;  // day of the month the book is due back
};

vector<Book> books;
int today = 10;  // set with: today <day>

void save() {
    ofstream out("libtrack.db");
    out << "today|" << today << '\n';
    for (auto& b : books)
        out << b.id << '|' << b.title << '|' << b.author << '|' << b.borrowed << '|'
            << b.borrower << '|' << b.dueDay << '\n';
}

void load() {
    ifstream in("libtrack.db");
    if (!in) return;
    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string id, title, author, borrowed, borrower, due;
        getline(ss, id, '|');
        getline(ss, title, '|');
        getline(ss, author, '|');
        getline(ss, borrowed, '|');
        getline(ss, borrower, '|');
        getline(ss, due, '|');
        if (id == "today") { today = stoi(title); continue; }
        if (id.empty() || title.empty()) continue;
        Book b;
        b.id = stoi(id);
        b.title = title;
        b.author = author;
        b.borrowed = (borrowed == "1");
        b.borrower = borrower;
        b.dueDay = due.empty() ? 0 : stoi(due);
        books.push_back(b);
    }
}

Book* findBook(int id) {
    for (auto& b : books)
        if (b.id == id) return &b;
    return nullptr;
}

void addBook(int id, const string& t, const string& a) {
    if (findBook(id)) { cout << "Refused: book id " << id << " already exists\n"; return; }
    books.push_back({id, t, a});
    cout << "Added [" << id << "] " << t << "\n";
}

void lend(int id, const string& member, int days) {
    Book* b = findBook(id);
    if (!b) { cout << "Refused: no book with id " << id << "\n"; return; }
    if (b->borrowed) {
        cout << "Refused: '" << b->title << "' is already out to " << b->borrower
             << ", due day " << b->dueDay << "\n";
        return;
    }
    b->borrowed = true;
    b->borrower = member;
    b->dueDay = today + days;
    cout << "Lent '" << b->title << "' to " << member << ", due day " << b->dueDay << "\n";
}

void giveBack(int id) {
    Book* b = findBook(id);
    if (!b) { cout << "Refused: no book with id " << id << "\n"; return; }
    if (!b->borrowed) { cout << "Refused: '" << b->title << "' is already on the shelf\n"; return; }
    string who = b->borrower;
    b->borrowed = false;
    b->borrower = "";
    b->dueDay = 0;
    cout << "Returned '" << b->title << "' from " << who << "\n";
}

void list() {
    if (books.empty()) { cout << "No books yet.\n"; return; }
    cout << left << setw(5) << "ID" << setw(30) << "Title" << setw(12) << "State" << "Due\n";
    cout << "------------------------------------------------------------------\n";
    for (auto& b : books) {
        cout << left << setw(5) << b.id << setw(30) << b.title;
        if (!b.borrowed) { cout << setw(12) << "shelf" << "-\n"; continue; }
        ostringstream state;
        state << "out: " << b.borrower;
        cout << setw(12) << state.str() << "day " << b.dueDay;
        if (b.dueDay < today) cout << "  OVERDUE by " << today - b.dueDay << " day(s)";
        cout << "\n";
    }
}

void overdueReport() {
    cout << "Overdue books (day " << today << "):\n";
    bool any = false;
    for (auto& b : books)
        if (b.borrowed && b.dueDay < today) {
            cout << "  '" << b.title << "' held by " << b.borrower << ", " << today - b.dueDay
                 << " day(s) late\n";
            any = true;
        }
    if (!any) cout << "  none\n";
}

void help() {
    cout << "LibTrack - library loans\n"
         << "Usage: ./libtrack <command> [arguments]\n\n"
         << "  add <id> <title> <author>       add a book\n"
         << "  lend <id> <member> <days>       lend it; refused if it is already out\n"
         << "  return <id>                     take it back\n"
         << "  list                            every book, who has it, and the due day\n"
         << "  overdue                         what is late today\n"
         << "  today <day>                     set the demo clock (day of the month)\n"
         << "  help                            this text\n\n"
         << "Data is kept in libtrack.db.\n";
}

int main(int argc, char** argv) {
    load();
    if (argc < 2) { help(); return 0; }
    string cmd = argv[1];
    if (cmd == "help") { help(); return 0; }
    if (cmd == "add") {
        if (argc < 5) { cout << "Usage: add <id> <title> <author>\n"; return 1; }
        addBook(stoi(argv[2]), argv[3], argv[4]);
    } else if (cmd == "lend") {
        if (argc < 5) { cout << "Usage: lend <id> <member> <days>\n"; return 1; }
        lend(stoi(argv[2]), argv[3], stoi(argv[4]));
    } else if (cmd == "return") {
        if (argc < 3) { cout << "Usage: return <id>\n"; return 1; }
        giveBack(stoi(argv[2]));
    } else if (cmd == "list") {
        list();
    } else if (cmd == "overdue") {
        overdueReport();
    } else if (cmd == "today") {
        if (argc < 3) { cout << "Usage: today <day>\n"; return 1; }
        today = stoi(argv[2]);
        cout << "Today is day " << today << "\n";
    } else {
        cout << "Unknown command: " << cmd << "\n";
        help();
        return 1;
    }
    save();
    return 0;
}
