/*
 * restaurant.c - Main logic of the Restaurant Management System:
 * file handling, menu management, table status, orders and reports.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "restaurant.h"
#include "utils.h"

const char *categoryNames[NUM_CATEGORIES] = {
    "Starters", "Main Course", "Drinks", "Desserts"
};

/* ------------------------------------------------------------------ */
/*                         FILE HANDLING                              */
/* ------------------------------------------------------------------ */

/* Creates the first menu when data/menu.txt does not exist yet. */
static int createDefaultMenu(MenuItem menu[])
{
    const MenuItem defaults[] = {
        { 1, "Chicken Soup",      "Starters",    350, 30, 0, 0 },
        { 2, "Spring Rolls",      "Starters",    400, 30, 0, 0 },
        { 3, "Chicken Biryani",   "Main Course", 450, 40, 0, 0 },
        { 4, "Beef Burger",       "Main Course", 600, 30, 0, 0 },
        { 5, "Zinger Burger",     "Main Course", 550, 30, 0, 0 },
        { 6, "Chicken Karahi",    "Main Course", 1200, 20, 0, 0 },
        { 7, "Pasta Alfredo",     "Main Course", 750, 25, 0, 0 },
        { 8, "Soft Drink",        "Drinks",      120, 80, 0, 0 },
        { 9, "Mint Margarita",    "Drinks",      250, 40, 0, 0 },
        { 10, "Tea",              "Drinks",      100, 60, 0, 0 },
        { 11, "Gulab Jamun",      "Desserts",    200, 30, 0, 0 },
        { 12, "Ice Cream",        "Desserts",    250, 30, 0, 0 },
        { 13, "Brownie",          "Desserts",    350, 20, 0, 0 }
    };
    int n = (int)(sizeof(defaults) / sizeof(defaults[0]));
    int i;

    for (i = 0; i < n; i++) {
        menu[i] = defaults[i];
    }
    saveMenu(menu, n);
    return n;
}

int loadMenu(MenuItem menu[])
{
    FILE *fp = fopen(MENU_FILE, "r");
    char line[200];
    int count = 0;

    if (fp == NULL) {
        printf("Menu file not found. Creating a new menu with sample items...\n");
        return createDefaultMenu(menu);
    }

    while (count < MAX_ITEMS && fgets(line, sizeof(line), fp) != NULL) {
        MenuItem item;
        /* Format: id|name|category|price|stock|sold|revenue */
        if (sscanf(line, "%d|%24[^|]|%19[^|]|%f|%d|%d|%f",
                   &item.id, item.name, item.category, &item.price,
                   &item.stock, &item.sold, &item.revenue) == 7) {
            menu[count] = item;
            count++;
        }
    }
    fclose(fp);
    return count;
}

void saveMenu(const MenuItem menu[], int count)
{
    FILE *fp = fopen(MENU_FILE, "w");
    int i;

    if (fp == NULL) {
        printf("Error: could not save the menu file (%s).\n", MENU_FILE);
        return;
    }
    for (i = 0; i < count; i++) {
        fprintf(fp, "%d|%s|%s|%.2f|%d|%d|%.2f\n", menu[i].id, menu[i].name,
                menu[i].category, menu[i].price, menu[i].stock,
                menu[i].sold, menu[i].revenue);
    }
    fclose(fp);
    saveToBrowserStorage();
}

void loadTables(int tables[TABLE_ROWS][TABLE_COLS])
{
    FILE *fp = fopen(TABLES_FILE, "r");
    int r, c;

    /* Start with every table free. */
    for (r = 0; r < TABLE_ROWS; r++) {
        for (c = 0; c < TABLE_COLS; c++) {
            tables[r][c] = 0;
        }
    }
    if (fp == NULL) {
        return;   /* first run: no file yet, all tables free */
    }
    for (r = 0; r < TABLE_ROWS; r++) {
        for (c = 0; c < TABLE_COLS; c++) {
            if (fscanf(fp, "%d", &tables[r][c]) != 1) {
                tables[r][c] = 0;
            }
        }
    }
    fclose(fp);
}

void saveTables(int tables[TABLE_ROWS][TABLE_COLS])
{
    FILE *fp = fopen(TABLES_FILE, "w");
    int r, c;

    if (fp == NULL) {
        printf("Error: could not save the tables file.\n");
        return;
    }
    for (r = 0; r < TABLE_ROWS; r++) {
        for (c = 0; c < TABLE_COLS; c++) {
            fprintf(fp, "%d ", tables[r][c]);
        }
        fprintf(fp, "\n");
    }
    fclose(fp);
    saveToBrowserStorage();
}

/* Checks that the data folder can be used. Returns 1 if everything is fine. */
int dataFolderReady(void)
{
    FILE *fp = fopen(TABLES_FILE, "a");

    if (fp == NULL) {
        printf("Error: the 'data' folder was not found.\n");
        printf("Please run the program from the project folder\n");
        printf("(the folder that contains 'src' and 'data').\n");
        return 0;
    }
    fclose(fp);
    return 1;
}

/* Asks for username and password (3 tries). Returns 1 on success and
   writes the role ("admin" or "staff") into the memory pointed by role. */
int login(char *role)
{
    int attempt;

    for (attempt = 1; attempt <= 3; attempt++) {
        char user[20], pass[20];
        char line[100];
        char fUser[20], fPass[20], fRole[10];
        FILE *fp;

        readLine("Username: ", user, sizeof(user));
        readLine("Password: ", pass, sizeof(pass));

        fp = fopen(USERS_FILE, "r");
        if (fp == NULL) {
            /* Missing file: create the default accounts. */
            fp = fopen(USERS_FILE, "w");
            if (fp != NULL) {
                fprintf(fp, "admin|admin123|admin\nstaff|staff123|staff\n");
                fclose(fp);
                saveToBrowserStorage();
            }
            fp = fopen(USERS_FILE, "r");
            if (fp == NULL) {
                printf("Error: users file could not be created.\n");
                return 0;
            }
        }
        while (fgets(line, sizeof(line), fp) != NULL) {
            if (sscanf(line, "%19[^|]|%19[^|]|%9s", fUser, fPass, fRole) == 3
                && strcmp(user, fUser) == 0 && strcmp(pass, fPass) == 0) {
                strcpy(role, fRole);
                fclose(fp);
                return 1;
            }
        }
        fclose(fp);
        printf("Wrong username or password. Attempts left: %d\n\n", 3 - attempt);
    }
    return 0;
}

/* ------------------------------------------------------------------ */
/*                        MENU MANAGEMENT                             */
/* ------------------------------------------------------------------ */

int findItemIndex(const MenuItem menu[], int count, int id)
{
    int i;
    for (i = 0; i < count; i++) {
        if (menu[i].id == id) {
            return i;
        }
    }
    return -1;
}

/* Lets the user choose one of the categories; copies its name to out. */
static void chooseCategory(char *out)
{
    int i, choice;

    printf("Categories:\n");
    for (i = 0; i < NUM_CATEGORIES; i++) {
        printf("  %d. %s\n", i + 1, categoryNames[i]);
    }
    choice = readInt("Choose category: ", 1, NUM_CATEGORIES);
    strcpy(out, categoryNames[choice - 1]);
}

/* Reads an item name that is not empty and has no '|' character. */
static void readItemName(char *name)
{
    while (1) {
        readLine("Item name (max 24 characters): ", name, NAME_LEN);
        if (name[0] == '\0') {
            printf("  Name cannot be empty.\n");
        } else if (strchr(name, '|') != NULL) {
            printf("  The character '|' is not allowed.\n");
        } else {
            return;
        }
    }
}

void addMenuItem(MenuItem menu[], int *count)
{
    MenuItem item;
    int i, maxId = 0;

    if (*count >= MAX_ITEMS) {
        printf("The menu is full (%d items).\n", MAX_ITEMS);
        return;
    }
    readItemName(item.name);
    for (i = 0; i < *count; i++) {
        if (equalsIgnoreCase(menu[i].name, item.name)) {
            printf("This item already exists on the menu.\n");
            return;
        }
        if (menu[i].id > maxId) {
            maxId = menu[i].id;
        }
    }
    chooseCategory(item.category);
    item.price = readFloat("Price (Rs): ", 1, 100000);
    item.stock = readInt("Stock quantity: ", 0, 10000);
    item.id = maxId + 1;
    item.sold = 0;
    item.revenue = 0;

    menu[*count] = item;
    (*count)++;
    saveMenu(menu, *count);
    printf("Item added with ID %d.\n", item.id);
}

void viewMenu(const MenuItem menu[], int count)
{
    int i;

    if (count == 0) {
        printf("The menu is empty.\n");
        return;
    }
    printf("\n%-4s %-25s %-12s %9s %6s %6s\n", "ID", "Name", "Category",
           "Price", "Stock", "Sold");
    printLine('-', 68);
    for (i = 0; i < count; i++) {
        printf("%-4d %-25s %-12s %9.2f %6d %6d%s\n", menu[i].id, menu[i].name,
               menu[i].category, menu[i].price, menu[i].stock, menu[i].sold,
               menu[i].stock <= LOW_STOCK ? "  <- low stock" : "");
    }
    printLine('-', 68);
}

void searchMenu(const MenuItem menu[], int count)
{
    char word[NAME_LEN];
    int i, found = 0;

    readLine("Enter name (or part of name) to search: ", word, sizeof(word));
    if (word[0] == '\0') {
        printf("Nothing entered.\n");
        return;
    }
    printf("\n%-4s %-25s %-12s %9s %6s\n", "ID", "Name", "Category", "Price", "Stock");
    printLine('-', 60);
    for (i = 0; i < count; i++) {
        if (containsIgnoreCase(menu[i].name, word)) {
            printf("%-4d %-25s %-12s %9.2f %6d\n", menu[i].id, menu[i].name,
                   menu[i].category, menu[i].price, menu[i].stock);
            found++;
        }
    }
    if (found == 0) {
        printf("No item found for \"%s\".\n", word);
    }
}

void updateMenuItem(MenuItem menu[], int count)
{
    int id, idx, choice;

    viewMenu(menu, count);
    if (count == 0) {
        return;
    }
    id = readInt("Enter ID of the item to update (0 to cancel): ", 0, 100000);
    if (id == 0) {
        return;
    }
    idx = findItemIndex(menu, count, id);
    if (idx < 0) {
        printf("No item with ID %d.\n", id);
        return;
    }
    printf("Updating: %s\n", menu[idx].name);
    printf("  1. Name\n  2. Price\n  3. Stock\n  4. Category\n");
    choice = readInt("What do you want to change? ", 1, 4);

    switch (choice) {
    case 1:
        readItemName(menu[idx].name);
        break;
    case 2:
        menu[idx].price = readFloat("New price (Rs): ", 1, 100000);
        break;
    case 3:
        menu[idx].stock = readInt("New stock quantity: ", 0, 10000);
        break;
    case 4:
        chooseCategory(menu[idx].category);
        break;
    }
    saveMenu(menu, count);
    printf("Item updated.\n");
}

void deleteMenuItem(MenuItem menu[], int *count)
{
    int id, idx, i;

    viewMenu(menu, *count);
    if (*count == 0) {
        return;
    }
    id = readInt("Enter ID of the item to delete (0 to cancel): ", 0, 100000);
    if (id == 0) {
        return;
    }
    idx = findItemIndex(menu, *count, id);
    if (idx < 0) {
        printf("No item with ID %d.\n", id);
        return;
    }
    printf("Delete \"%s\"?\n", menu[idx].name);
    if (readInt("1 = Yes, 0 = No: ", 0, 1) == 0) {
        printf("Cancelled.\n");
        return;
    }
    for (i = idx; i < *count - 1; i++) {
        menu[i] = menu[i + 1];     /* shift the next items one place up */
    }
    (*count)--;
    saveMenu(menu, *count);
    printf("Item deleted.\n");
}

/* Swaps two menu items using pointers. */
static void swapItems(MenuItem *a, MenuItem *b)
{
    MenuItem temp = *a;
    *a = *b;
    *b = temp;
}

/* Shows the menu sorted by price, name or popularity (bubble sort on a copy,
   so the real menu order is not changed). */
void sortedMenu(const MenuItem menu[], int count)
{
    MenuItem copy[MAX_ITEMS];
    int i, j, choice, swap;

    if (count == 0) {
        printf("The menu is empty.\n");
        return;
    }
    printf("  1. Price (low to high)\n  2. Name (A to Z)\n  3. Most sold first\n");
    choice = readInt("Sort by: ", 1, 3);

    for (i = 0; i < count; i++) {
        copy[i] = menu[i];
    }
    for (i = 0; i < count - 1; i++) {
        for (j = 0; j < count - 1 - i; j++) {
            if (choice == 1) {
                swap = copy[j].price > copy[j + 1].price;
            } else if (choice == 2) {
                swap = strcmp(copy[j].name, copy[j + 1].name) > 0;
            } else {
                swap = copy[j].sold < copy[j + 1].sold;
            }
            if (swap) {
                swapItems(&copy[j], &copy[j + 1]);
            }
        }
    }
    viewMenu(copy, count);
}

/* ------------------------------------------------------------------ */
/*                       TABLES AND ORDERS                            */
/* ------------------------------------------------------------------ */

void showTables(int tables[TABLE_ROWS][TABLE_COLS])
{
    int r, c;

    printf("\n--- Table Status ---\n");
    for (r = 0; r < TABLE_ROWS; r++) {
        for (c = 0; c < TABLE_COLS; c++) {
            printf("[Table %2d: %-4s]  ", r * TABLE_COLS + c + 1,
                   tables[r][c] ? "BUSY" : "FREE");
        }
        printf("\n");
    }
}

void freeTable(int tables[TABLE_ROWS][TABLE_COLS])
{
    int no, r, c;

    showTables(tables);
    no = readInt("Enter table number to free (0 to cancel): ", 0,
                 TABLE_ROWS * TABLE_COLS);
    if (no == 0) {
        return;
    }
    r = (no - 1) / TABLE_COLS;
    c = (no - 1) % TABLE_COLS;
    if (tables[r][c] == 0) {
        printf("Table %d is already free.\n", no);
        return;
    }
    tables[r][c] = 0;
    saveTables(tables);
    printf("Table %d is now free.\n", no);
}

/* Calculates tax and discount. The results are returned through pointers. */
void calculateBill(float subtotal, float *tax, float *discount, float *total)
{
    *tax = subtotal * TAX_RATE;
    if (subtotal >= DISCOUNT_LIMIT) {
        *discount = subtotal * DISCOUNT_RATE;
    } else {
        *discount = 0;
    }
    *total = subtotal + *tax - *discount;
}

/* Returns the next order number (1001 + number of saved orders). */
static int nextOrderNo(void)
{
    FILE *fp = fopen(SALES_FILE, "r");
    char line[200];
    int n = 0;

    if (fp == NULL) {
        return 1001;
    }
    while (fgets(line, sizeof(line), fp) != NULL) {
        n++;
    }
    fclose(fp);
    return 1001 + n;
}

/* Appends one finished order to data/sales.txt. */
static void saveSale(int orderNo, int tableNo, float subtotal, float tax,
                     float discount, float total)
{
    FILE *fp = fopen(SALES_FILE, "a");
    char when[20];
    time_t now = time(NULL);

    if (fp == NULL) {
        printf("Error: could not save the sale.\n");
        return;
    }
    strftime(when, sizeof(when), "%Y-%m-%d %H:%M", localtime(&now));
    fprintf(fp, "%d|%s|%d|%.2f|%.2f|%.2f|%.2f\n", orderNo, when, tableNo,
            subtotal, tax, discount, total);
    fclose(fp);
    saveToBrowserStorage();
}

void takeOrder(MenuItem menu[], int count, int tables[TABLE_ROWS][TABLE_COLS])
{
    OrderLine *cart;
    int lines = 0, tableNo, r, c, i, j;
    float subtotal = 0, tax, discount, total;

    if (count == 0) {
        printf("The menu is empty. Add items first.\n");
        return;
    }
    showTables(tables);
    tableNo = readInt("Enter table number for this order (0 to cancel): ", 0,
                      TABLE_ROWS * TABLE_COLS);
    if (tableNo == 0) {
        return;
    }
    r = (tableNo - 1) / TABLE_COLS;
    c = (tableNo - 1) % TABLE_COLS;
    if (tables[r][c] == 1) {
        printf("Table %d is busy. Choose a free table.\n", tableNo);
        return;
    }

    /* Dynamic memory: the order (cart) is created while taking the order. */
    cart = (OrderLine *)malloc(MAX_ITEMS * sizeof(OrderLine));
    if (cart == NULL) {
        printf("Error: not enough memory.\n");
        return;
    }

    viewMenu(menu, count);
    while (1) {
        int id, idx, inCart = 0, available, qty;

        id = readInt("Enter item ID to add (0 = finish order): ", 0, 100000);
        if (id == 0) {
            break;
        }
        idx = findItemIndex(menu, count, id);
        if (idx < 0) {
            printf("  No item with ID %d.\n", id);
            continue;
        }
        for (i = 0; i < lines; i++) {
            if (cart[i].itemId == id) {
                inCart = cart[i].qty;
            }
        }
        available = menu[idx].stock - inCart;
        if (available <= 0) {
            printf("  Sorry, %s is out of stock.\n", menu[idx].name);
            continue;
        }
        qty = readInt("  Quantity: ", 1, available);
        if (inCart > 0) {
            for (i = 0; i < lines; i++) {
                if (cart[i].itemId == id) {
                    cart[i].qty += qty;
                }
            }
        } else {
            cart[lines].itemId = id;
            cart[lines].qty = qty;
            lines++;
        }
        subtotal += menu[idx].price * qty;
        printf("  Added %d x %s. Current subtotal: %.2f\n", qty, menu[idx].name,
               subtotal);
    }

    if (lines == 0) {
        printf("No items selected. Order cancelled.\n");
        free(cart);
        return;
    }

    /* Print the bill. */
    calculateBill(subtotal, &tax, &discount, &total);
    printf("\n========== BILL (Table %d) ==========\n", tableNo);
    for (i = 0; i < lines; i++) {
        j = findItemIndex(menu, count, cart[i].itemId);
        printf("%-22s %2d x %8.2f = %9.2f\n", menu[j].name, cart[i].qty,
               menu[j].price, menu[j].price * cart[i].qty);
    }
    printLine('-', 41);
    printf("%-30s %10.2f\n", "Subtotal", subtotal);
    printf("%-30s %10.2f\n", "Service tax (5%)", tax);
    if (discount > 0) {
        printf("%-30s %10.2f\n", "Discount (10%)", -discount);
    }
    printf("%-30s %10.2f\n", "TOTAL (Rs)", total);
    printLine('=', 41);

    if (readInt("Confirm order? (1 = Yes, 0 = Cancel): ", 0, 1) == 0) {
        printf("Order cancelled.\n");
        free(cart);
        return;
    }

    /* Update stock, sold quantity and revenue of every ordered item. */
    for (i = 0; i < lines; i++) {
        j = findItemIndex(menu, count, cart[i].itemId);
        menu[j].stock -= cart[i].qty;
        menu[j].sold += cart[i].qty;
        menu[j].revenue += menu[j].price * cart[i].qty;
    }
    saveMenu(menu, count);
    tables[r][c] = 1;
    saveTables(tables);
    {
        int orderNo = nextOrderNo();
        saveSale(orderNo, tableNo, subtotal, tax, discount, total);
        printf("Order #%d placed for table %d. Thank you!\n", orderNo, tableNo);
    }
    free(cart);
}

/* ------------------------------------------------------------------ */
/*                             REPORTS                                */
/* ------------------------------------------------------------------ */

void salesReport(const MenuItem menu[], int count)
{
    FILE *fp = fopen(SALES_FILE, "r");
    char line[200], today[11];
    time_t now = time(NULL);
    int orders = 0, todayOrders = 0, i, k, best = -1;
    float totalSales = 0, todaySales = 0, biggest = 0;
    float catReport[NUM_CATEGORIES][2] = {{0}};   /* [category][0]=qty, [1]=money */

    strftime(today, sizeof(today), "%Y-%m-%d", localtime(&now));

    printf("\n========== SALES REPORT ==========\n");
    if (fp == NULL) {
        printf("No sales recorded yet.\n");
    } else {
        while (fgets(line, sizeof(line), fp) != NULL) {
            int no, table;
            char date[20];
            float sub, tax, disc, total;
            if (sscanf(line, "%d|%19[^|]|%d|%f|%f|%f|%f", &no, date, &table,
                       &sub, &tax, &disc, &total) == 7) {
                orders++;
                totalSales += total;
                if (total > biggest) {
                    biggest = total;
                }
                if (strncmp(date, today, 10) == 0) {
                    todayOrders++;
                    todaySales += total;
                }
            }
        }
        fclose(fp);
        printf("Total orders       : %d\n", orders);
        printf("Total sales        : Rs %.2f\n", totalSales);
        if (orders > 0) {
            printf("Average order      : Rs %.2f\n", totalSales / orders);
            printf("Biggest order      : Rs %.2f\n", biggest);
        }
        printf("Today's orders     : %d (Rs %.2f)\n", todayOrders, todaySales);
    }

    /* Category-wise summary using a 2D array. */
    for (i = 0; i < count; i++) {
        for (k = 0; k < NUM_CATEGORIES; k++) {
            if (strcmp(menu[i].category, categoryNames[k]) == 0) {
                catReport[k][0] += (float)menu[i].sold;
                catReport[k][1] += menu[i].revenue;
            }
        }
        if (best < 0 || menu[i].sold > menu[best].sold) {
            best = i;
        }
    }
    printf("\n%-14s %10s %14s\n", "Category", "Qty sold", "Revenue (Rs)");
    printLine('-', 40);
    for (k = 0; k < NUM_CATEGORIES; k++) {
        printf("%-14s %10.0f %14.2f\n", categoryNames[k], catReport[k][0],
               catReport[k][1]);
    }
    if (best >= 0 && menu[best].sold > 0) {
        printf("\nBest seller: %s (%d sold)\n", menu[best].name, menu[best].sold);
    }

    printf("\nLow stock items (%d or less):\n", LOW_STOCK);
    k = 0;
    for (i = 0; i < count; i++) {
        if (menu[i].stock <= LOW_STOCK) {
            printf("  - %s (%d left)\n", menu[i].name, menu[i].stock);
            k++;
        }
    }
    if (k == 0) {
        printf("  None.\n");
    }
}
