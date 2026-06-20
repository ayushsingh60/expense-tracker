#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FILE_NAME "expenses.txt"

void add_expense() {
    char name[50];
    float amount;
    
    FILE *fp = fopen(FILE_NAME, "a");
    if (fp == NULL) {
        printf("Error opening file!\n");
        return;
    }
    
    printf("\nEnter expense name: ");
    scanf("%s", name);
    printf("Enter amount (Rs): ");
    scanf("%f", &amount);
    
    fprintf(fp, "%s %.2f\n", name, amount);
    fclose(fp);
    
    printf("✅ Expense added successfully!\n");
}

void view_expenses() {
    char name[50];
    float amount;
    float total = 0;
    int count = 1;
    
    FILE *fp = fopen(FILE_NAME, "r");
    if (fp == NULL) {
        printf("\nNo expenses found!\n");
        return;
    }
    
    printf("\n===== YOUR EXPENSES =====\n");
    while (fscanf(fp, "%s %f", name, &amount) != EOF) {
        printf("%d. %s - Rs %.2f\n", count++, name, amount);
        total += amount;
    }
    printf("-------------------------\n");
    printf("TOTAL: Rs %.2f\n", total);
    printf("=========================\n");
    
    fclose(fp);
}

void clear_expenses() {
    FILE *fp = fopen(FILE_NAME, "w");
    fclose(fp);
    printf("\n🗑️  All expenses cleared!\n");
}

int main() {
    int choice;
    
    printf("\n💰 EXPENSE TRACKER - by Ayush Singh\n");
    
    while (1) {
        printf("\n1. Add Expense\n");
        printf("2. View Expenses\n");
        printf("3. Clear All\n");
        printf("4. Exit\n");
        printf("Choose: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1: add_expense(); break;
            case 2: view_expenses(); break;
            case 3: clear_expenses(); break;
            case 4: 
                printf("\nGoodbye! 👋\n");
                exit(0);
            default: 
                printf("Invalid choice!\n");
        }
    }
    return 0;
}