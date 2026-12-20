/*
 * restaurant.h - Data structures and function prototypes
 * for the Restaurant Management System.
 */
#ifndef RESTAURANT_H
#define RESTAURANT_H

#define MAX_ITEMS       100     /* maximum menu items               */
#define NAME_LEN        25      /* item name length (with '\0')     */
#define NUM_CATEGORIES  4       /* number of menu categories        */
#define TABLE_ROWS      3       /* restaurant floor: 3 rows ...     */
#define TABLE_COLS      4       /* ... of 4 tables = 12 tables      */
#define LOW_STOCK       5       /* warn when stock is this low      */
#define TAX_RATE        0.05f   /* 5% service tax                   */
#define DISCOUNT_LIMIT  3000.0f /* bills from this amount get ...   */
#define DISCOUNT_RATE   0.10f   /* ... a 10% discount               */

#define MENU_FILE   "data/menu.txt"
#define SALES_FILE  "data/sales.txt"
#define TABLES_FILE "data/tables.txt"
#define USERS_FILE  "data/users.txt"

/* One item on the menu. */
typedef struct {
    int   id;
    char  name[NAME_LEN];
    char  category[20];
    float price;
    int   stock;
    int   sold;      /* total quantity sold so far       */
    float revenue;   /* total money earned from the item */
} MenuItem;

/* One line of an order (kept in a dynamic array while ordering). */
typedef struct {
    int itemId;
    int qty;
} OrderLine;

extern const char *categoryNames[NUM_CATEGORIES];

/* ---- File handling ---- */
int  loadMenu(MenuItem menu[]);
void saveMenu(const MenuItem menu[], int count);
void loadTables(int tables[TABLE_ROWS][TABLE_COLS]);
void saveTables(int tables[TABLE_ROWS][TABLE_COLS]);
int  login(char *role);
int  dataFolderReady(void);

/* ---- Menu management ---- */
void addMenuItem(MenuItem menu[], int *count);
void viewMenu(const MenuItem menu[], int count);
void searchMenu(const MenuItem menu[], int count);
void updateMenuItem(MenuItem menu[], int count);
void deleteMenuItem(MenuItem menu[], int *count);
void sortedMenu(const MenuItem menu[], int count);
int  findItemIndex(const MenuItem menu[], int count, int id);

/* ---- Tables and orders ---- */
void showTables(int tables[TABLE_ROWS][TABLE_COLS]);
void freeTable(int tables[TABLE_ROWS][TABLE_COLS]);
void takeOrder(MenuItem menu[], int count, int tables[TABLE_ROWS][TABLE_COLS]);
void calculateBill(float subtotal, float *tax, float *discount, float *total);

/* ---- Reports ---- */
void salesReport(const MenuItem menu[], int count);

#endif
