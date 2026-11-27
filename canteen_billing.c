// Smart Canteen Billing System - 1st Sem C Lab Mini Project
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Structure to store each canteen menu item "Used ai to write this part"
struct Item {
    int id;
    char name[30];
    float price;
    int qty;
};

// Function prototypes (1 per team member)
void showMenu(struct Item menu[], int n);     // Member 1
void takeOrder(struct Item menu[], int n);    // Member 2
void generateBill(struct Item menu[], int n); // Member 3

int main() {
    struct Item menu[6] = {
        {1, "Masala Chai", 15.0, 0},
        {2, "Samosa", 20.0, 0},
        {3, "Cold Coffee", 45.0, 0},
        {4, "Veg Sandwich", 50.0, 0},
        {5, "Masala Dosa", 60.0, 0},
        {6, "Paneer Roll", 80.0, 0}
    };
    int choice, i, empty;
    float cartTotal;

    srand(time(NULL)); // Seed for random 4-digit token

    do {
        printf("\n=== SMART CANTEEN BILLING SYSTEM ===\n");
        printf("1. View Menu\n2. Order Items\n3. View Cart\n");
        printf("4. Generate Bill & Receipt\n0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice < 0 || choice > 4) {
            printf("Invalid choice! Please enter 0 to 4.\n");
            continue;
        }

        switch (choice) {
            case 1:
                showMenu(menu, 6);
                break;
            case 2:
                takeOrder(menu, 6);
                break;
            case 3:
                empty = 1;
                cartTotal = 0;
                printf("\n--- YOUR CART ---\n");
                for (i = 0; i < 6; i++) {
                    if (menu[i].qty > 0) {
                        printf("%-15s x %d = Rs. %.2f\n",
                               menu[i].name, menu[i].qty, menu[i].price * menu[i].qty);
                        cartTotal += menu[i].price * menu[i].qty;
                        empty = 0;
                    }
                }
                if (empty) {
                    printf("Your cart is empty!\n");
                } else {
                    printf("Current Total: Rs. %.2f\n", cartTotal);
                }
                break;
            case 4:
                generateBill(menu, 6);
                break;
            case 0:
                printf("Thank you for visiting! Goodbye.\n");
                break;
        }
    } while (choice != 0);

    return 0;
}

// Member 1: Display all canteen menu items
void showMenu(struct Item menu[], int n) {
    int i;
    printf("\n--- CANTEEN MENU ---\n");
    printf("ID  Item Name         Price\n");
    printf("------------------------------\n");
    for (i = 0; i < n; i++) {
        printf("%-3d %-17s Rs. %.2f\n", menu[i].id, menu[i].name, menu[i].price);
    }
}

// Member 2: Take item orders from the user with basic checks
void takeOrder(struct Item menu[], int n) {
    int id, qty;
    showMenu(menu, n);

    while (1) {
        printf("\nEnter Item ID (1-6, or 0 to go back): ");
        scanf("%d", &id);
        if (id == 0) {
            break;
        } else if (id < 1 || id > n) {
            printf("Invalid Item ID! Please choose between 1 and 6.\n");
        } else {
            printf("Enter quantity for %s: ", menu[id - 1].name);
            scanf("%d", &qty);
            if (qty <= 0) {
                printf("Quantity must be greater than 0!\n");
            } else {
                menu[id - 1].qty += qty;
                printf("Added %d x %s to cart.\n", qty, menu[id - 1].name);
            }
        }
    }
}

// Member 3: Calculate discount & GST, print receipt with token, and reset cart
void generateBill(struct Item menu[], int n) {
    int i, hasItems = 0, token;
    float total = 0, discount = 0, gst, finalAmount;

    for (i = 0; i < n; i++) {
        if (menu[i].qty > 0) {
            hasItems = 1;
            total += menu[i].price * menu[i].qty;
        }
    }

    if (!hasItems) {
        printf("\nCart is empty! Please order items first.\n");
        return;
    }

    // Apply 10% student discount if total is above Rs. 150
    if (total > 150) {
        discount = total * 0.10f;
    }
    gst = (total - discount) * 0.05f;
    finalAmount = (total - discount) + gst;
    token = (rand() % 9000) + 1000; // Random 4-digit token

    printf("\n================ RECEIPT ================\n");
    printf("Token No: #%d\n", token);
    printf("Item            Qty   Price   Subtotal\n");
    printf("-----------------------------------------\n");
    for (i = 0; i < n; i++) {
        if (menu[i].qty > 0) {
            printf("%-15s %-5d %-7.2f %.2f\n",
                   menu[i].name, menu[i].qty, menu[i].price, menu[i].price * menu[i].qty);
            menu[i].qty = 0; // Reset cart after billing
        }
    }
    printf("-----------------------------------------\n");
    printf("Gross Total      : Rs. %.2f\n", total);
    printf("Discount (10%%)   : Rs. %.2f\n", discount);
    printf("GST (5%%)         : Rs. %.2f\n", gst);
    printf("Final Payable    : Rs. %.2f\n", finalAmount);
    printf("=========================================\n");
}
