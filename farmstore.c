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

/* ---------- Input helpers (safe for Dev-C++ console) ---------- */

// Reads a whole line and removes the trailing newline
void readLine(char *buf, int size) {
    if (fgets(buf, size, stdin) != NULL)
        buf[strcspn(buf, "\n")] = '\0';
    else
        buf[0] = '\0';
}

// Reads a whole line and extracts an integer. Returns 1 on success, 0 on failure.
int readInt(int *value) {
    char buf[64];
    if (fgets(buf, sizeof(buf), stdin) == NULL)
        return 0;
    return sscanf(buf, "%d", value) == 1;
}

/* ---------- File handling ---------- */

void loadInventory(void) {
    FILE *fp = fopen(FILE_NAME, "rb");
    if (fp == NULL)
        return;

    count = (int)fread(tools, sizeof(Tool), MAX_TOOLS, fp);
    fclose(fp);
}

void saveInventory(void) {
    FILE *fp = fopen(FILE_NAME, "wb");
    if (fp == NULL) {
        printf("Error saving inventory!\n");
        return;
    }

    fwrite(tools, sizeof(Tool), count, fp);
    fclose(fp);
}

/* ---------- Helpers ---------- */

int findTool(int id) {
    for (int i = 0; i < count; i++) {
        if (tools[i].id == id)
            return i;
    }
    return -1;
}

/* ---------- Features ---------- */

void addTool(void) {
    if (count >= MAX_TOOLS) {
        printf("Storage capacity reached!\n");
        return;
    }

    Tool newTool;

    printf("\nEnter Tool ID: ");
    if (!readInt(&newTool.id)) {
        printf("Invalid ID!\n");
        return;
    }

    if (findTool(newTool.id) != -1) {
        printf("Tool ID already exists!\n");
        return;
    }

    printf("Enter Tool Name: ");
    readLine(newTool.name, sizeof(newTool.name));
    if (newTool.name[0] == '\0') {
        printf("Name cannot be empty!\n");
        return;
    }

    printf("Enter Category: ");
    readLine(newTool.category, sizeof(newTool.category));

    printf("Enter Quantity: ");
    if (!readInt(&newTool.quantity) || newTool.quantity < 0) {
        printf("Invalid quantity!\n");
        return;
    }

    tools[count++] = newTool;
    saveInventory();

    printf("\nTool added successfully!\n");
}

void displayTools(void) {
    if (count == 0) {
        printf("\nInventory is empty!\n");
        return;
    }

    printf("\n========== FARM INVENTORY ==========\n");
    printf("%-8s %-25s %-20s %-10s\n", "ID", "Tool Name", "Category", "Quantity");

    for (int i = 0; i < count; i++) {
        printf("%-8d %-25s %-20s %-10d\n",
               tools[i].id,
               tools[i].name,
               tools[i].category,
               tools[i].quantity);
    }
}

void searchTool(void) {
    int id;

    printf("\nEnter Tool ID to search: ");
    if (!readInt(&id)) {
        printf("Invalid ID!\n");
        return;
    }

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

void updateQuantity(void) {
    int id, quantity;

    printf("\nEnter Tool ID: ");
    if (!readInt(&id)) {
        printf("Invalid ID!\n");
        return;
    }

    int index = findTool(id);
    if (index == -1) {
        printf("Tool not found!\n");
        return;
    }

    printf("Enter new quantity: ");
    if (!readInt(&quantity) || quantity < 0) {
        printf("Invalid quantity!\n");
        return;
    }

    tools[index].quantity = quantity;
    saveInventory();

    printf("Quantity updated successfully!\n");
}

void issueTool(void) {
    int id, quantity;

    printf("\nEnter Tool ID: ");
    if (!readInt(&id)) {
        printf("Invalid ID!\n");
        return;
    }

    int index = findTool(id);
    if (index == -1) {
        printf("Tool not found!\n");
        return;
    }

    printf("Enter quantity to issue: ");
    if (!readInt(&quantity) || quantity <= 0 || quantity > tools[index].quantity) {
        printf("Insufficient stock or invalid quantity!\n");
        return;
    }

    tools[index].quantity -= quantity;
    saveInventory();

    printf("Tools issued successfully!\n");
    printf("Remaining stock: %d\n", tools[index].quantity);
}

void returnTool(void) {
    int id, quantity;

    printf("\nEnter Tool ID: ");
    if (!readInt(&id)) {
        printf("Invalid ID!\n");
        return;
    }

    int index = findTool(id);
    if (index == -1) {
        printf("Tool not found!\n");
        return;
    }

    printf("Enter quantity to return: ");
    if (!readInt(&quantity) || quantity <= 0) {
        printf("Invalid quantity!\n");
        return;
    }

    tools[index].quantity += quantity;
    saveInventory();

    printf("Tools returned successfully!\n");
}

void deleteTool(void) {
    int id;

    printf("\nEnter Tool ID to delete: ");
    if (!readInt(&id)) {
        printf("Invalid ID!\n");
        return;
    }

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

/* ---------- Main ---------- */

int main(void) {
    int choice = -1;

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

        if (!readInt(&choice)) {
            if (feof(stdin))      /* input closed: leave the loop */
                break;
            printf("\nInvalid choice! Try again.\n");
            choice = -1;
            continue;
        }

        switch (choice) {
            case 1: addTool(); break;
            case 2: displayTools(); break;
            case 3: searchTool(); break;
            case 4: updateQuantity(); break;
            case 5: issueTool(); break;
            case 6: returnTool(); break;
            case 7: deleteTool(); break;
            case 0: printf("\nExiting FarmStore...\n"); break;
            default: printf("\nInvalid choice! Try again.\n");
        }

    } while (choice != 0);

    return 0;
}
