/*
 * main.c - Restaurant Management System (Programming Fundamentals project)
 * Handles login and the menus. The real work is done in restaurant.c.
 */
#include <stdio.h>
#include <string.h>
#include "restaurant.h"
#include "utils.h"

/* Sub-menu: all menu (food list) operations for the admin. */
static void manageMenu(MenuItem menu[], int *count)
{
    int choice;

    do {
        printf("\n--- Manage Menu ---\n");
        printf("1. View menu\n2. Add item\n3. Search item\n4. Update item\n");
        printf("5. Delete item\n6. Sort menu\n0. Back\n");
        choice = readInt("Enter choice: ", 0, 6);

        switch (choice) {
        case 1: viewMenu(menu, *count);       break;
        case 2: addMenuItem(menu, count);     break;
        case 3: searchMenu(menu, *count);     break;
        case 4: updateMenuItem(menu, *count); break;
        case 5: deleteMenuItem(menu, count);  break;
        case 6: sortedMenu(menu, *count);     break;
        }
        if (choice != 0) {
            pauseScreen();
        }
    } while (choice != 0);
}

/* Main menu for the admin (full access). */
static void adminMenu(MenuItem menu[], int *count, int tables[TABLE_ROWS][TABLE_COLS])
{
    int choice;

    do {
        printf("\n===== ADMIN MENU =====\n");
        printf("1. Manage menu\n2. Take order\n3. Table status\n");
        printf("4. Free a table\n5. Sales report\n0. Logout\n");
        choice = readInt("Enter choice: ", 0, 5);

        switch (choice) {
        case 1: manageMenu(menu, count);                  break;
        case 2: takeOrder(menu, *count, tables);          break;
        case 3: showTables(tables);                       break;
        case 4: freeTable(tables);                        break;
        case 5: salesReport(menu, *count);                break;
        }
        if (choice >= 2) {
            pauseScreen();
        }
    } while (choice != 0);
}

/* Main menu for the staff (waiter): can serve customers but not edit the menu. */
static void staffMenu(MenuItem menu[], int count, int tables[TABLE_ROWS][TABLE_COLS])
{
    int choice;

    do {
        printf("\n===== STAFF MENU =====\n");
        printf("1. View menu\n2. Search item\n3. Take order\n");
        printf("4. Table status\n5. Free a table\n0. Logout\n");
        choice = readInt("Enter choice: ", 0, 5);

        switch (choice) {
        case 1: viewMenu(menu, count);           break;
        case 2: searchMenu(menu, count);         break;
        case 3: takeOrder(menu, count, tables);  break;
        case 4: showTables(tables);              break;
        case 5: freeTable(tables);               break;
        }
        if (choice != 0) {
            pauseScreen();
        }
    } while (choice != 0);
}

int main(void)
{
    MenuItem menu[MAX_ITEMS];
    int tables[TABLE_ROWS][TABLE_COLS];
    int count;
    char role[10];

    printf("====================================\n");
    printf("   RESTAURANT MANAGEMENT SYSTEM\n");
    printf("====================================\n");

    if (!dataFolderReady()) {
        return 1;
    }
    count = loadMenu(menu);
    loadTables(tables);

    if (!login(role)) {
        printf("Too many wrong attempts. Program closed.\n");
        return 0;
    }
    printf("\nLogin successful. Welcome, %s!\n", role);

    if (strcmp(role, "admin") == 0) {
        adminMenu(menu, &count, tables);
    } else {
        staffMenu(menu, count, tables);
    }

    printf("\nLogged out. Goodbye!\n");
    return 0;
}
