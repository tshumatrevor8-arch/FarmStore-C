
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TOOLS 100
#define FILE_NAME "farm_inventory.dat"

typedef struct {
    int id;
    char name[50];
    int quantity;
    char category[30];
} Tool;

Tool tools[MAX_TOOLS];
int count = 0;

// Function declarations
void loadInventory();
void saveInventory();
void addTool();
void displayTools();
void searchTool();
void updateQuantity();
void issueTool();
void returnTool();
void deleteTool();

int findTool(int id);

// Load inventory from file
void loadInventory() {
    FILE *fp = fopen(FILE_NAME, "rb");

    if (fp == NULL)
        return;

    count = fread(tools, sizeof(Tool), MAX_TOOLS, fp);
    fclose(fp);
}

// Save inventory to file
void saveInventory() {
    FILE *fp = fopen(FILE_NAME, "wb");

    if (fp == NULL) {
        printf("Error saving inventory!\n");
        return;
    }

    fwrite(tools, sizeof(Tool), count, fp);
    fclose(fp);
}

// Find tool using ID
int findTool(int id) {
    for (int i = 0; i < count; i++) {
        if (tools[i].id == id)
            return i;
    }
    return -1;
}

// Add a new tool
void addTool() {
    if (count >= MAX_TOOLS) {
        printf("Storage capacity reached!\n");
        return;
    }

    Tool newTool;

    printf("\nEnter Tool ID: ");
    scanf("%d", &newTool.id);

    if (findTool(newTool.id) != -1) {
        printf("Tool ID already exists!\n");
        return;
    }

    printf("Enter Tool Name: ");
    scanf(" %49[^\n]", newTool.name);

    printf("Enter Category: ");
    scanf(" %29[^\n]", newTool.category);

    printf("Enter Quantity: ");
    scanf("%d", &newTool.quantity);

    if (newTool.quantity < 0) {
        printf("Invalid quantity!\n");
        return;
    }

    tools[count++] = newTool;
    saveInventory();

    printf("\nTool added successfully!\n");
}

// Display all tools
void displayTools() {
    if (count == 0) {
        printf("\nInventory is empty!\n");
        return;
    }

    printf("\n========== FARM INVENTORY ==========\n");

    printf("%-8s %-25s %-20s %-10s\n",
           "ID", "Tool Name", "Category", "Quantity");

    for (int i = 0; i < count; i++) {
        printf("%-8d %-25s %-20s %-10d\n",
               tools[i].id,
               tools[i].name,
               tools[i].category,
               tools[i].quantity);
    }
}

// Search for a tool
void searchTool() {
    int id;

    printf("\nEnter Tool ID to search: ");
    scanf("%d", &id);

    int index = findTool(id);

    if (index == -1) {
        printf("Tool not found!\n");
        return;
    }

    printf("\nTool Found!\n");
    printf("ID: %d\n", tools[index].id);
    printf("Name: %s\n", tools[index].name);
    printf("Category: %s\n", tools[index].category);
    printf("Quantity: %d\n", tools[index].quantity);
}

// Update quantity
void updateQuantity() {
    int id, quantity;

    printf("\nEnter Tool ID: ");
    scanf("%d", &id);

    int index = findTool(id);

    if (index == -1) {
        printf("Tool not found!\n");
        return;
    }

    printf("Enter new quantity: ");
    scanf("%d", &quantity);

    if (quantity < 0) {
        printf("Invalid quantity!\n");
        return;
    }

    tools[index].quantity = quantity;
    saveInventory();

    printf("Quantity updated successfully!\n");
}

// Issue tools from storage
void issueTool() {
    int id, quantity;

    printf("\nEnter Tool ID: ");
    scanf("%d", &id);

    int index = findTool(id);

    if (index == -1) {
        printf("Tool not found!\n");
        return;
    }

    printf("Enter quantity to issue: ");
    scanf("%d", &quantity);

    if (quantity <= 0 || quantity > tools[index].quantity) {
        printf("Insufficient stock or invalid quantity!\n");
        return;
    }

    tools[index].quantity -= quantity;
    saveInventory();

    printf("Tools issued successfully!\n");
    printf("Remaining stock: %d\n", tools[index].quantity);
}

// Return tools to storage
void returnTool() {
    int id, quantity;

    printf("\nEnter Tool ID: ");
    scanf("%d", &id);

    int index = findTool(id);

    if (index == -1) {
        printf("Tool not found!\n");
        return;
    }

    printf("Enter quantity to return: ");
    scanf("%d", &quantity);

    if (quantity <= 0) {
        printf("Invalid quantity!\n");
        return;
    }

    tools[index].quantity += quantity;
    saveInventory();

    printf("Tools returned successfully!\n");
}

// Delete a tool
void deleteTool() {
    int id;

    printf("\nEnter Tool ID to delete: ");
    scanf("%d", &id);

    int index = findTool(id);

    if (index == -1) {
        printf("Tool not found!\n");
        return;
    }

    for (int i = index; i < count - 1; i++) {
        tools[i] = tools[i + 1];
    }

    count--;
    saveInventory();

    printf("Tool deleted successfully!\n");
}

// Main function
int main() {
    int choice;

    loadInventory();

    do {
        printf("\n====================================\n");
        printf("       FARMSTORE MANAGEMENT\n");
        printf("====================================\n");

        printf("1. Add New Tool\n");
        printf("2. Display All Tools\n");
        printf("3. Search Tool\n");
        printf("4. Update Quantity\n");
        printf("5. Issue Tool\n");
        printf("6. Return Tool\n");
        printf("7. Delete Tool\n");
        printf("0. Exit\n");

        printf("------------------------------------\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                addTool();
                break;

            case 2:
                displayTools();
                break;

            case 3:
                searchTool();
                break;

            case 4:
                updateQuantity();
                break;

            case 5:
                issueTool();
                break;

            case 6:
                returnTool();
                break;

            case 7:
                deleteTool();
                break;

            case 0:
                printf("\nExiting FarmStore...\n");
                break;

            default:
                printf("\nInvalid choice! Try again.\n");
        }

    } while (choice != 0);

    return 0;
}
