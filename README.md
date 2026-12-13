# LibTrack

Library loans for a small library run by one person: catalog a book, lend it with a due day, take it back, and see what is late. Written as a small C++17 exercise in records, state and reports.

## Build and run

```
g++ -std=c++17 -O2 -o libtrack libtrack.cpp
./libtrack help
```

Single source file, no dependencies.

## Commands

| Command | Arguments | What it does |
|---|---|---|
| `add` | `<id> <title> <author>` | Adds a book |
| `lend` | `<id> <member> <days>` | Lends it and sets the due day. Refused when the book is already out, and the refusal names who has it and when it is due. A book that comes back can be lent again the same day |
| `return` | `<id>` | Takes it back and says who returned it |
| `list` | - | Every book with its state, who has it and the due day; anything late is marked `OVERDUE` with the number of days |
| `overdue` | - | Only the late books, with the holder and the days late |
| `today` | `<day>` | Sets the demo clock, a day number of the month |
| `help` | - | The command list |

## Worked example

Real output of the build above, run in an empty folder. The clock is set to day 10, two books are lent, then the clock moves to day 18 so the overdue state is real. The last two commands take a book back and lend it out again:

```
$ ./libtrack add 1 "Clean Code" "Robert C. Martin"
Added [1] Clean Code
$ ./libtrack add 2 "The Pragmatic Programmer" "Hunt and Thomas"
Added [2] The Pragmatic Programmer
$ ./libtrack today 10
Today is day 10
$ ./libtrack lend 1 Ahmed 7
Lent 'Clean Code' to Ahmed, due day 17
$ ./libtrack lend 1 Mona 3
Refused: 'Clean Code' is already out to Ahmed, due day 17
$ ./libtrack lend 2 Mona 4
Lent 'The Pragmatic Programmer' to Mona, due day 14
$ ./libtrack today 18
Today is day 18
$ ./libtrack list
ID   Title                         State       Due
------------------------------------------------------------------
1    Clean Code                    out: Ahmed  day 17  OVERDUE by 1 day(s)
2    The Pragmatic Programmer      out: Mona   day 14  OVERDUE by 4 day(s)
$ ./libtrack overdue
Overdue books (day 18):
  'Clean Code' held by Ahmed, 1 day(s) late
  'The Pragmatic Programmer' held by Mona, 4 day(s) late
$ ./libtrack return 1
Returned 'Clean Code' from Ahmed
$ ./libtrack lend 1 Mona 5
Lent 'Clean Code' to Mona, due day 23
$ ./libtrack list
ID   Title                         State       Due
------------------------------------------------------------------
1    Clean Code                    out: Mona   day 23
2    The Pragmatic Programmer      out: Mona   day 14  OVERDUE by 4 day(s)
```

## Data

Saved to `libtrack.db` next to the program, together with the demo clock, so a later command sees the same day. Delete the file to start clean.

## What it does not do

No member records, no fines, no reservations, and the clock is a day number of the month rather than a real date.

## Licence

MIT, in [LICENSE](LICENSE).

## Author

Ahmed Sakr - [GitHub](https://github.com/ahmedsaakr2007-arch) - [LinkedIn](https://www.linkedin.com/in/ahmed-sakr-b8b1473a2)
