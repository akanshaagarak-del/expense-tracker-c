#include <stdio.h>
#include <string.h>

#define MAX_EXPENSES 1000
#define NUM_CATEGORIES 6
#define FILE_NAME "expenses.txt"

const char *categories[NUM_CATEGORIES] = {
    "Food", "Transport", "Shopping", "Bills", "Entertainment", "Other"
};

struct Expense {
    int day, month, year;
    int category;
    float amount;
    char description[50];
};

struct Expense expenses[MAX_EXPENSES];
int count = 0;

/* ---------- Saving and loading ---------- */

void saveExpense(struct Expense *e) {
    FILE *fp = fopen(FILE_NAME, "a");
    if (fp == NULL) {
        printf("Could not save to file.\n");
        return;
    }
    fprintf(fp, "%d %d %d %d %.2f %s\n",
            e->day, e->month, e->year, e->category, e->amount, e->description);
    fclose(fp);
}

void loadExpenses() {
    FILE *fp = fopen(FILE_NAME, "r");
    if (fp == NULL) return;  /* no file yet, first run */

    struct Expense e;
    while (count < MAX_EXPENSES &&
           fscanf(fp, "%d %d %d %d %f ", &e.day, &e.month, &e.year,
                  &e.category, &e.amount) == 5) {
        fgets(e.description, sizeof(e.description), fp);
        e.description[strcspn(e.description, "\n")] = '\0';
        expenses[count++] = e;
    }
    fclose(fp);
}

/* ---------- Input helpers ---------- */

void readMonthYear(int *month, int *year) {
    char buf[100];
    printf("Enter month and year (MM YYYY): ");
    fgets(buf, sizeof(buf), stdin);
    if (sscanf(buf, "%d %d", month, year) != 2 || *month < 1 || *month > 12) {
        *month = 0;
        printf("Invalid month/year.\n");
    }
}

/* ---------- Features ---------- */

void addExpense() {
    if (count >= MAX_EXPENSES) {
        printf("Storage full!\n");
        return;
    }

    struct Expense e;
    char buf[100];

    printf("Enter date (DD MM YYYY): ");
    fgets(buf, sizeof(buf), stdin);
    if (sscanf(buf, "%d %d %d", &e.day, &e.month, &e.year) != 3 ||
        e.day < 1 || e.day > 31 || e.month < 1 || e.month > 12) {
        printf("Invalid date.\n");
        return;
    }

    printf("\nCategories:\n");
    for (int i = 0; i < NUM_CATEGORIES; i++) {
        printf("  %d. %s\n", i + 1, categories[i]);
    }
    printf("Choose category (1-%d): ", NUM_CATEGORIES);
    fgets(buf, sizeof(buf), stdin);
    int choice;
    if (sscanf(buf, "%d", &choice) != 1 || choice < 1 || choice > NUM_CATEGORIES) {
        printf("Invalid category.\n");
        return;
    }
    e.category = choice - 1;

    printf("Enter amount: ");
    fgets(buf, sizeof(buf), stdin);
    if (sscanf(buf, "%f", &e.amount) != 1 || e.amount <= 0) {
        printf("Invalid amount.\n");
        return;
    }

    printf("Enter description: ");
    fgets(e.description, sizeof(e.description), stdin);
    e.description[strcspn(e.description, "\n")] = '\0';
    if (strlen(e.description) == 0) strcpy(e.description, "-");

    expenses[count++] = e;
    saveExpense(&e);
    printf("Expense added!\n");
}

void viewExpenses() {
    if (count == 0) {
        printf("No expenses recorded yet.\n");
        return;
    }
    printf("\n%-12s %-15s %-10s %s\n", "Date", "Category", "Amount", "Description");
    printf("-----------------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%02d/%02d/%-6d %-15s %-10.2f %s\n",
               expenses[i].day, expenses[i].month, expenses[i].year,
               categories[expenses[i].category],
               expenses[i].amount, expenses[i].description);
    }
}

void monthlyTotal() {
    int month, year;
    readMonthYear(&month, &year);
    if (month == 0) return;

    float total = 0;
    for (int i = 0; i < count; i++) {
        if (expenses[i].month == month && expenses[i].year == year) {
            total += expenses[i].amount;
        }
    }
    printf("Total expenses for %02d/%d: %.2f\n", month, year, total);
}

void highestCategory() {
    int month, year;
    readMonthYear(&month, &year);
    if (month == 0) return;

    float totals[NUM_CATEGORIES] = {0};
    for (int i = 0; i < count; i++) {
        if (expenses[i].month == month && expenses[i].year == year) {
            totals[expenses[i].category] += expenses[i].amount;
        }
    }

    int highest = 0;
    for (int i = 1; i < NUM_CATEGORIES; i++) {
        if (totals[i] > totals[highest]) highest = i;
    }

    if (totals[highest] == 0) {
        printf("No expenses found for %02d/%d.\n", month, year);
        return;
    }

    printf("\nSpending by category for %02d/%d:\n", month, year);
    for (int i = 0; i < NUM_CATEGORIES; i++) {
        printf("  %-15s %.2f\n", categories[i], totals[i]);
    }
    printf("\nHighest spending category: %s (%.2f)\n",
           categories[highest], totals[highest]);
}

/* ---------- Main menu ---------- */

int main() {
    char buf[100];
    int choice = 0;

    loadExpenses();

    while (choice != 5) {
        printf("\n===== EXPENSE TRACKER =====\n");
        printf("1. Add expense\n");
        printf("2. View all expenses\n");
        printf("3. Monthly total\n");
        printf("4. Highest spending category\n");
        printf("5. Exit\n");
        printf("Choose an option: ");

        fgets(buf, sizeof(buf), stdin);
        if (sscanf(buf, "%d", &choice) != 1) choice = 0;

        switch (choice) {
            case 1: addExpense(); break;
            case 2: viewExpenses(); break;
            case 3: monthlyTotal(); break;
            case 4: highestCategory(); break;
            case 5: printf("Goodbye!\n"); break;
            default: printf("Invalid option, try again.\n");
        }
    }
    return 0;
}
