# Restaurant Management System

A console application written in C (Programming Fundamentals final project) for managing a restaurant menu, tables, orders, bills and sales reports.

The same C source code can run in two ways:

- **On a computer:** compile with GCC and run in a terminal.
- **In the browser:** compiled to WebAssembly and hosted for free on GitHub Pages (see `HOSTING.md`).

## Run on a computer

```
gcc src/main.c src/restaurant.c src/utils.c -o restaurant
./restaurant
```

Run it from the project folder. A `data/` folder is created with a sample menu on the first run.

Sample logins (fictional): `admin` / `admin123` and `staff` / `staff123`.

## Features

- Login with admin and staff roles
- Menu management: add, view, search, update, delete, sort
- Table status map (12 tables)
- Orders with stock check, 5% service tax and a 10% discount on bills of Rs 3000 or more
- Sales report with category summary, best seller and low-stock list
- Data saved in text files (in the browser version: saved in the browser storage)

## Project structure

```
src/        C source and header files
web/        index.html (browser terminal for the WebAssembly version)
.github/    workflow that builds and publishes the web version
```
