#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <locale.h>
#define MAX_TABLES 10


typedef struct {
    int id;
    char name[50];
    float price;
} MenuItem;


typedef struct OrderNode {
    int itemId;
    int quantity;
    double totalPrice;
    struct OrderNode *next;
    time_t timestamp;
    char paymentMethod[20];
} OrderNode;


typedef struct DueCustomer {
    char name[50];
    char phone[20];
    double amount;
    struct DueCustomer *next;
} DueCustomer;


typedef struct {
    int tableNo;
    OrderNode *orderList;
    OrderNode *orderHistory;
    int isOccupied;
} Table;



typedef struct DayHistory {
    char date[20];
    double totalPaid;
    int mostSoldItemId;
    int duesAdded;
    int duesCleared;
    struct DayHistory *next;
} DayHistory;

DayHistory *history = NULL;
void getCurrentDate(char *buffer) {
    time_t t = time(NULL);
    struct tm tm = *localtime(&t);
    sprintf(buffer, "%02d/%02d/%d", tm.tm_mday, tm.tm_mon + 1, tm.tm_year + 1900);
}

void waitForEnter() {
    //printf("Press Enter to exit...\n");

    // Wait for the Enter key
    while (getchar() != '\n') {
        // Do nothing, just wait for Enter
    }

}









MenuItem menu[] = {
    {1, "Naan                    Tk", 15.0 }, {2, "Tandoori Roti            Tk", 15.0}, {3, "Thin Naan               Tk", 30.0},
    {4, "Butter Naan             Tk", 40.0}, {5, "Dal (Lentil Soup)       Tk", 20.0}, {6, "Vegetables              Tk", 20.0},
    {7, "Egg Curry/Fry           Tk", 25.0}, {8, "Bhuna Khichuri (Chicken) Tk", 180.0},
    {9, "Bhuna Khichuri (Beef)   Tk", 200.0}, {10, "Chicken Soup            Tk", 100.0},
    {11, "Chicken Liver Fry       Tk", 80.0}, {12, "Mutton Paya (Mutton Trotters) Tk", 100.0},
    {13, "Mutton Liver            Tk", 110.0}, {14, "Pabda Fish              Tk", 100.0},
    {15, "Hilsa Fish              Tk", 250.0}, {16, "Rupchanda Fry           Tk", 150.0},
    {17, "Rui Fish                Tk", 180.0}, {18, "Shrimp/Prawn Curry      Tk", 30.0},
    {19, "Other Vegetables        Tk", 30.0}, {20, "Bitter Gourd Fry        Tk", 30.0},
    {21, "Other Fish              Tk", 0.0}, {22, "Plain Rice (for 1 person) Tk", 80.0},
    {23, "Kacchi Biriyani        Tk", 260.0}, {24, "Chicken Pulao           Tk", 160.0},
    {25, "Tehari                  Tk", 80.0}, {26, "Bhuna Khichuri (Chicken) Tk", 150.0},
    {27, "Bhuna Khichuri (Beef)   Tk", 180.0}, {28, "Chicken Single Roast    Tk", 120.0},
    {29, "Chicken Chili Fry       Tk", 150.0}, {30, "Mutton Rezala/Aloo Gosht Tk", 190.0},
    {31, "Beef Black Bhuna        Tk", 180.0}, {32, "Beef Rezala             Tk", 170.0},
    {33, "Mutton Liver            Tk", 130.0}, {34, "Naan                    Tk", 15.0}, {35, "Moglai Paratha          Tk", 100.0},
    {36, "Murgi Grill             Tk", 150.0}, {37, "Murgi Chap              Tk", 150.0},
    {38, "Halim                   Tk", 120.0}, {39, "Tandoori Roti           Tk", 15.0},
    {40, "Thin Naan               Tk", 30.0}, {41, "Butter Naan             Tk", 80.0},
    {42, "Egg-Moglai              Tk", 60.0}, {43, "!!~ Drinks ~!!          Tk", 0.0},
    {44, "Borhani (Glass)        Tk", 50.0}, {45, "Tea                     Tk", 25.0},
    {46, "Coffee                  Tk", 80.0}, {47, "Lemonade                Tk", 20.0},
    {48, "Malta Juice             Tk", 150.0}, {49, "Papaya Juice            Tk", 150.0},
    {50, "Mango Juice             Tk", 150.0}, {51, "Apple Juice             Tk", 150.0},
    {52, "Watermelon Juice        Tk", 150.0}, {53, "Lassi (Sweet/Salty)     Tk", 120.0}
};




int menuSize = sizeof(menu) / sizeof(menu[0]);
Table tables[MAX_TABLES];
DueCustomer *dueCustomers = NULL;


void printMenu();
void addOrderToTable(int tableNo, int itemId, int quantity);
void displayMiniBill(int tableNo);
void displayFinalReceipt(int tableNo, char *paymentMethod);
void processPaymentAndClearTable(int tableNo);
void addDueCustomer(char *name, char *phone, double amount);
void displayBakirKhata();

//void saveOrderHistory(int tableNo, char *paymentMethod);
void displayOrderHistory();
void updateHistory(double totalPaid, int mostSoldItemId, int duesAdded, int duesCleared);

void clearTableOrder(int tableNo);
void freeTable(int tableNo);


int main() {
    setlocale(LC_ALL, "");
    int choice, tableNo, itemId, quantity;
    int moreOrder;


    for (int i = 0; i < MAX_TABLES; i++) {
        tables[i].tableNo = i + 1;
        tables[i].orderList = NULL;
        tables[i].orderHistory = NULL;
        tables[i].isOccupied = 0;
    }

    while (1) {
//system("cls");

      printf("\n\t\t\t\t\t -------------------------------------------------------");
        printf("\n\t\t\t\t\t\t \033[1;36m Welcome to RESTAURANT BILLING SYSTEM SOFTWARE  \033[0m\n\n");
        printf("\t\t\t\t\t\t\t  1. Place an Order  \t\t\t\t\t\n");
        printf("\t\t\t\t\t\t\t  2. Display Bill  \t\t\t\t\n");
        printf("\t\t\t\t\t\t\t  3. View Order History  \t\t\t\t\n");
        printf("\t\t\t\t\t\t\t  4. View Bakir Khata  \t\t\t\t\n");
        printf("\t\t\t\t\t\t\t  5. Exit  \t\t\t\t\n");
      printf("\n \t\t\t\t\t --------------------------------------------------------");


        printf("\nSelect an option: ");
        if (scanf("%d", &choice) != 1) {
    printf("Invalid input.\n");
    while (getchar() != '\n'); // Clear buffer
    continue;
}


        switch (choice) {
            case 1:
                system("cls");
    printf("Enter Table Number (1-10): ");
    if (scanf("%d", &tableNo) != 1) {
        printf("Invalid input.\n");
        while (getchar() != '\n'); // Clear buffer
        break;
    }

    if (tableNo < 1 || tableNo > MAX_TABLES) {
        printf("Invalid table number.\n");
        break;
    }
    if (tables[tableNo - 1].isOccupied) {
        printf("Table %d is currently occupied.\n", tableNo);
        printf("Enter To EXit........");
        waitForEnter();
             waitForEnter();
             #ifdef _WIN32
                system("cls");  // Windows
            #else
                system("clear");  // Unix-based (Linux/macOS)
            #endif
        break;
    }
    tables[tableNo - 1].isOccupied = 1;  // Mark the table as occupied
    do {
        printf("\n--------------------------||-----------------------------");
        printMenu();
        printf("\n--------------------------||-----------------------------\n");
        printf("Enter Item ID: ");

        if (scanf("%d", &itemId) != 1) {
            printf("Invalid input.\n");
            while (getchar() != '\n'); // Clear buffer
            tables[tableNo - 1].isOccupied = 0;  // Reset table status if input is invalid
            break;  // Exit the loop and reset the table
        }

        printf("Enter Quantity: ");
        if (scanf("%d", &quantity) != 1) {
            printf("Invalid input.\n");
            while (getchar() != '\n'); // Clear buffer
            tables[tableNo - 1].isOccupied = 0;  // Reset table status if input is invalid
            break;  // Exit the loop and reset the table
        }

        addOrderToTable(tableNo, itemId, quantity);

        // Ask if user wants to add more items
        printf("Do you want to add more items?\n 1. YES\n 2. NO: ");
        if (scanf("%d", &moreOrder) != 1 || (moreOrder != 1 && moreOrder != 2)) {
            printf("Invalid input. Exiting order process ..press Enter.\n");
            while (getchar() != '\n'); // Clear buffer
            tables[tableNo - 1].isOccupied = 0;  // Reset table status if input is invalid
            break;  // Exit the loop and reset the table
        }

    } while (moreOrder == 1); // Continue if user selects 1 (YES)
    waitForEnter();

             #ifdef _WIN32
                system("cls");  // Windows
            #else
                system("clear");  // Unix-based (Linux/macOS)
            #endif
    break;


            case 2:
                system("cls");
                printf("Enter Table Number to display bill: ");
                scanf("%d", &tableNo);
                if (tableNo < 1 || tableNo > MAX_TABLES) {
                    printf("Invalid table number.\n");

                    break;
                }
                displayMiniBill(tableNo);
                printf("\n1. Process Payment and Clear Table\n2. Back to Menu\nSelect an option: ");
                int postBillChoice;
                 if (scanf("%d", &postBillChoice) != 1) {
            printf("Invalid input.\n");
            while (getchar() != '\n');
                 }
                if (postBillChoice == 1) {
                    processPaymentAndClearTable(tableNo);
                }

                break;
            case 3:
                system("cls");
                displayOrderHistory();

                break;
            case 4:
                system("cls");
                displayBakirKhata();
                break;
            case 5:
                system("cls");
                printf("\t\t\t\033[1;34mThank you! \033[0m\n");
                exit(0);
            default:
                printf("\033[1;31mInvalid choice. Please try again.\033[0m\n");
        }
    }
    return 0;
}


void printMenu() {
    printf("\n\033[1;33m--- MENU ---\033[0m\n");
    for (int i = 0; i < menuSize; i++) {
        printf("%d. %s - %.2f\n", menu[i].id, menu[i].name, menu[i].price);
    }
}

// Function to Add Order to a Specific Table's Linked List
void addOrderToTable(int tableNo, int itemId, int quantity) {
    // Validate itemId and quantity
    if (itemId < 1 || itemId > menuSize) {
        printf("\033[1;31mInvalid item ID. Please select a valid item from the menu.\033[0m\n");
        return;
    }
    if (itemId == 43 ) {
        printf("\033[1;31mInvalid item . Please select a valid item from the menu.\033[0m\n");
       tables[tableNo - 1].isOccupied = 0;
        return;
    }




    if (quantity <= 0) {
        printf("\033[1;31mInvalid quantity. Please enter a positive number.\033[0m\n");
        return;
    }

    // Allocate memory for the new order
    OrderNode *newOrder = (OrderNode *)malloc(sizeof(OrderNode));
    if (!newOrder) {
        printf("\033[1;31mMemory allocation failed.\033[0m\n");
        return;
    }

    newOrder->itemId = itemId;
    newOrder->quantity = quantity;
    newOrder->totalPrice = menu[itemId - 1].price * quantity;
    newOrder->next = NULL;
    newOrder->timestamp = time(NULL);
    strcpy(newOrder->paymentMethod, "Not Paid");

    // Add the order to the table's order list
    if (tables[tableNo - 1].orderList == NULL) {
        tables[tableNo - 1].orderList = newOrder;
    } else {
        OrderNode *temp = tables[tableNo - 1].orderList;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newOrder;
    }

    printf("\033[1;32mItem added to table %d's order successfully.\033[0m\n", tableNo);
}



void displayMiniBill(int tableNo) {
    if (tables[tableNo - 1].orderList == NULL) {
        printf("No orders found for table %d.\n", tableNo);
        return;
    }

    printf("\n\033[1;33m--- Mini Bill for Table %d ---\033[0m\n", tableNo);
    OrderNode *temp = tables[tableNo - 1].orderList;
    while (temp != NULL) {
        MenuItem item = menu[temp->itemId - 1];
        printf("%s x %d - %.2lf\n", item.name, temp->quantity, temp->totalPrice);
        temp = temp->next;
    }
}
void processPaymentAndClearTable(int tableNo) {
    int paymentOption = 0;
    while (!paymentOption) {
        printf("---------------O--------------\n");
        printf("Select Payment Method: \n");
        printf("1. Cash\n");
        printf("2. Card\n");
        printf("3. Due\n");
        printf("---------------O--------------\n");

        if (scanf("%d", &paymentOption) != 1 || paymentOption < 1 || paymentOption > 3) {
            printf("\033[1;31mInvalid payment method. Please select a valid option.\033[0m\n");
            while (getchar() != '\n'); // Clear invalid input
            paymentOption = 0;
        }
    }

    if (paymentOption == 3) {
        char customerName[50], phone[11];
        int validPhone = 0;

        printf("Enter Customer Name: ");
        scanf("%49s", customerName);

        while (!validPhone) {
            printf("Enter Customer Phone (11 digits): ");
            scanf("%11s", phone);
            if (strlen(phone) == 11) {
                validPhone = 1;
            } else {
                printf("Phone number must be exactly 11 digits. Try again.\n");
            }
        }

        double totalDueAmount = 0.0;
        OrderNode *temp = tables[tableNo - 1].orderList;
        while (temp != NULL) {
            totalDueAmount += temp->totalPrice;
            temp = temp->next;
        }

        addDueCustomer(customerName, phone, totalDueAmount);
        printf("\033[1;32mAdded to Bakir Khata.\033[0m\n");
    }
system("cls");
    displayFinalReceipt(tableNo, paymentOption == 1 ? "Cash" : paymentOption == 2 ? "Card" : "Due");
    saveOrderHistory(tableNo, paymentOption == 1 ? "Cash" : paymentOption == 2 ? "Card" : "Due");

    clearTableOrder(tableNo);

    freeTable(tableNo);
printf("\nPress Enter To Exit..........\n");
 waitForEnter();
 #ifdef _WIN32
                system("cls");  // Windows
            #else
                system("clear");  // Unix-based (Linux/macOS)
            #endif

}

void clearBakirKhata() {
    DueCustomer *temp;
    while (dueCustomers != NULL) {
        temp = dueCustomers;
        dueCustomers = dueCustomers->next;
        free(temp); // Free memory for each node
    }
    printf("\033[1;32mBakir Khata cleared successfully!\033[0m\n");
}




void updateDueCustomerDetails() {
    int choice;

    // Check if there are any customers in Bakir Khata
    if (dueCustomers == NULL) {
        printf("\033[1;31mNo customers with due payments.\033[0m\n");
        return;
    }

    while (1) {
        // Display due customer list
        printf("\n\033[1;33m--- Bakir Khata (Due List) ---\033[0m\n\n");
        DueCustomer *temp = dueCustomers;
        int index = 1;

        while (temp != NULL) {
            printf("%d. Customer: %s, Phone: %s, Amount: %.2lf\n", index++, temp->name, temp->phone, temp->amount);
            temp = temp->next;
        }

        // Ask which customer they want to update
        printf("\n\nSelect customer number to update details (or 0 to exit): ");
        if (scanf("%d", &choice) != 1) {
            printf("\033[1;31mInvalid input. Please enter a number.\033[0m\n");
            while (getchar() != '\n'); // Clear input buffer
            continue;
        }

        if (choice == 0) {
            printf("\033[1;34mReturning to main menu.\033[0m\n");
            return;  // Exit if user chooses 0
        }

        // Find the selected customer
        DueCustomer *selectedCustomer = dueCustomers;
        int i = 1;
        while (selectedCustomer != NULL && i < choice) {
            selectedCustomer = selectedCustomer->next;
            i++;
        }

        if (selectedCustomer == NULL) {
            printf("\033[1;31mInvalid choice. Please try again.\033[0m\n");
            continue;  // Prompt again
        }

        // Provide option to update name and phone number
        char newName[100], newPhone[12];
        printf("\n\033[1;36mUpdating details for %s (Phone: %s)\033[0m\n", selectedCustomer->name, selectedCustomer->phone);

        // Update name
        while (1) {
            printf("\nEnter new name (minimum 3 characters, or press Enter to skip): ");
            getchar();  // Consume leftover newline character
            fgets(newName, sizeof(newName), stdin);
            newName[strcspn(newName, "\n")] = '\0';  // Remove newline character

            if (strlen(newName) == 0) {
                break;  // Skip updating name
            }

            if (strlen(newName) >= 3) {
                strcpy(selectedCustomer->name, newName);
                break;
            } else {
                printf("\033[1;31mName must be at least 3 characters long.\033[0m\n");
            }
        }
        // Update phone number
                // Update phone number
        while (1) {
            printf("\nEnter new phone number (exactly 11 digits, or press Enter to skip): ");
            fgets(newPhone, sizeof(newPhone), stdin);
            newPhone[strcspn(newPhone, "\n")] = '\0';  // Remove newline character if present

            // Check if input is empty (skip updating phone)
            if (strlen(newPhone) == 0) {
                break;
            }

            // Clear extra characters from buffer if input exceeds allowed size
            if (strlen(newPhone) >= sizeof(newPhone) - 1) {
                int c;
                while ((c = getchar()) != '\n' && c != EOF);  // Flush remaining characters
            }

            // Check if the length is exactly 11
            if (strlen(newPhone) == 11) {
                // Ensure the input is numeric
                int isNumeric = 1;
                for (int i = 0; i < 11; i++) {
                    if (newPhone[i] < '0' || newPhone[i] > '9') {
                        isNumeric = 0;
                        break;
                    }
                }

                if (!isNumeric) {
                    printf("\n\033[1;31mInvalid phone number. Only numeric digits are allowed.\033[0m\n");
                    continue;  // Ask for input again
                }

                // Check if the number is the same as the old number
                if (strcmp(newPhone, selectedCustomer->phone) == 0) {
                    printf("\033[1;33mNew phone number is the same as the current phone number. No changes made.\033[0m\n");
                    break;
                }

                // Update the phone number
                strcpy(selectedCustomer->phone, newPhone);
                printf("\n\033[1;32mPhone number updated successfully.\033[0m\n");
                break;
            } else {
                printf("\n\033[1;31mInvalid phone number. It must be exactly 11 digits.\033[0m\n");
            }
        }



        printf("\n\n\033[1;32mCustomer details updated successfully.\033[0m\n\n");

        // Ask if they want to update another customer
        int continueChoice;
        printf("\nDo you want to update another customer? (1. Yes / 2. No): ");
        if (scanf("%d", &continueChoice) != 1 || (continueChoice != 1 && continueChoice != 2)) {
            printf("\033[1;31mInvalid input. Returning to main menu.\033[0m\n");
            while (getchar() != '\n');  // Clear input buffer
            continue;
        }

        if (continueChoice == 2) {
            printf("\033[1;34mClearing screen and returning  press ENTER...\033[0m\n");

            //system("cls");  // Clear screen


            //return;
        }

        printf("\n");
    }
    waitForEnter();
             waitForEnter();
             #ifdef _WIN32
                system("cls");  // Windows
            #else
                system("clear");  // Unix-based (Linux/macOS)
            #endif
}

void processBakiPaymentAndClearTable(int tableNo) {
    int choice;

    // Check if there are any customers in Bakir Khata
    if (dueCustomers == NULL) {
        printf("No customers with due payments.\n");
        return;
    }

    // Show list of due customers
    printf("\n\033[1;33m--- Bakir Khata (Due List) ---\033[0m\n");
    DueCustomer *temp = dueCustomers;
    int index = 1;
    while (temp != NULL) {
        printf("%d. Customer: %s, Phone: %s, Amount: %.2lf\n", index++, temp->name, temp->phone, temp->amount);
        temp = temp->next;
    }




    while (1) {
        // Ask which customer they want to process the payment for
        printf("\nSelect customer number to make payment or 0 to exit): ");

        if (scanf("%d", &choice) != 1) {
    printf("Invalid input.\n");
    while (getchar() != '\n'); // Clear buffer
    continue;
}


        if (choice == 0) {
            return;  // Exit the function if user chooses 0
        }

        // Find the selected customer
        DueCustomer *selectedCustomer = dueCustomers;
        int i = 1;
        while (selectedCustomer != NULL && i < choice) {
            selectedCustomer = selectedCustomer->next;
            i++;
        }

        if (selectedCustomer == NULL) {
            printf("Invalid choice, please try again.\n");
            continue;  // If invalid, ask again
        }

        // Process payment for the selected customer
        int paymentMethod;
        printf("\nSelect Payment Method for %s (Amount: %.2lf):\n", selectedCustomer->name, selectedCustomer->amount);
        printf("1. Cash\n");
        printf("2. Card\n");
        printf("3. Back to List\n");

        printf("Select option: ");
        scanf("%d", &paymentMethod);


        if (paymentMethod == 3) {
            continue;  // Go back to the customer list if 3 is selected
        }


        if (paymentMethod == 1 || paymentMethod == 2) {
            printf("Payment completed for %s using %s.\n", selectedCustomer->name, paymentMethod == 1 ? "Cash" : "Card");

            // Remove the customer from the due list after payment
            DueCustomer *temp = dueCustomers;
            if (temp == selectedCustomer) {
                dueCustomers = temp->next;
                free(temp);  // Free memory of the paid customer
            } else {
                while (temp != NULL) {
                    if (temp->next == selectedCustomer) {
                        temp->next = selectedCustomer->next;
                        free(selectedCustomer);  // Free memory of the paid customer
                        break;
                    }
                    temp = temp->next;
                }
            }
            printf("Due cleared \n");
        } else {
            printf("Invalid payment method. Please try again.\n");
        }
    }
}



void displayFinalReceipt(int tableNo, char *paymentMethod) {
    printf("\n|--------------------------O~O------------------------------|\n");

    printf("\n\t\t\033[1;33m--- Final Receipt ---\033[0m\n\n");


    OrderNode *temp = tables[tableNo - 1].orderList;
    double totalAmount = 0;
    while (temp != NULL) {
        MenuItem item = menu[temp->itemId - 1];

        printf("\t\t~~~~~%s x %d - %.2lf~~~~~\n\n", item.name, temp->quantity, temp->totalPrice);
        totalAmount += temp->totalPrice;
        temp = temp->next;
    }
    printf("\n\t\t~~~~~Total Amount: %.2lf~~~~~\n\n", totalAmount);

    printf("\t\t~~~~~Payment Method: %s~~~~~\n\n", paymentMethod);

    printf("\t\t\033[1;34mThank you! Come Again!\033[0m\n");




    printf("|--------------------------O^O-----------------------------|\n\n");
//return;
}

void addDueCustomer(char *name, char *phone, double amount) {
    DueCustomer *temp = dueCustomers;

    // Check for duplicate customer by name and phone
    while (temp != NULL) {
        if (strcmp(temp->name, name) == 0 && strcmp(temp->phone, phone) == 0) {
            int choice;
            printf("Customer with the same name and phone already exists.\n");
            printf("Do you want to add the new amount to their due?\n");
            printf("1. Yes\n2. No\n");
            if (scanf("%d", &choice) != 1) {
    printf("Invalid input.\n");
    while (getchar() != '\n'); // Clear buffer
    continue;
}

            if (choice == 1) {
                temp->amount += amount;  // Add the new amount to existing due
                printf("Amount added to existing customer due.\n");
                return;
            } else {
                // Add as a new customer even when "No" is chosen
                DueCustomer *newDueCustomer = (DueCustomer *)malloc(sizeof(DueCustomer));
                if (!newDueCustomer) {
                    printf("Memory allocation failed.\n");
                    return;
                }
                strcpy(newDueCustomer->name, name);
                strcpy(newDueCustomer->phone, phone);
                newDueCustomer->amount = amount;
                newDueCustomer->next = dueCustomers;
                dueCustomers = newDueCustomer;
                printf("New customer added to Bakir Khata.\n");
                return;
            }
        }
        temp = temp->next;
    }

    // If no duplicate, proceed to add the new due customer
    DueCustomer *newDueCustomer = (DueCustomer *)malloc(sizeof(DueCustomer));
    if (!newDueCustomer) {
        printf("Memory allocation failed.\n");
        return;
    }
    strcpy(newDueCustomer->name, name);
    strcpy(newDueCustomer->phone, phone);
    newDueCustomer->amount = amount;
    newDueCustomer->next = dueCustomers;
    dueCustomers = newDueCustomer;

    printf("Added to Bakir Khata.\n");
    system ("cls");
}




void displayBakirKhata(int tableNo) {
    int choose;
    if (dueCustomers == NULL) {
        printf("\033[1;31mNo customers with due payments.\033[0m\n");
        return;
    }

    printf("\n\033[1;33m--- Bakir Khata (Due List) ---\033[0m\n");
    DueCustomer *temp = dueCustomers;
    while (temp != NULL) {
        printf("Customer: %s, Phone: %s, Amount: %.2lf\n", temp->name, temp->phone, temp->amount);
        temp = temp->next;
    }
    printf("What do you want : \n 1.Update Info\n 2.payment \n");
    scanf("%d",&choose);
system ("cls");
    if(choose == 1){
updateDueCustomerDetails(dueCustomers);
    }
     else if( choose == 2){

    processBakiPaymentAndClearTable(tableNo);
     }
     else{
        printf("Error Selection .Select 1 Or 2");
        return;
     }
}



void saveOrderHistory(int tableNo, char *paymentMethod) {
    OrderNode *temp = tables[tableNo - 1].orderList;
    char today[20];
    getCurrentDate(today);

    double totalPaid = 0;
    int mostSoldItemId = -1;
    int salesCount[menuSize];
    memset(salesCount, 0, sizeof(salesCount));

    while (temp != NULL) {
        totalPaid += temp->totalPrice;
        salesCount[temp->itemId - 1] += temp->quantity;
        temp = temp->next;
    }

    // Find the most sold item
    for (int i = 0; i < menuSize; i++) {
        if (mostSoldItemId == -1 || salesCount[i] > salesCount[mostSoldItemId]) {
            mostSoldItemId = i;
        }
    }

    // Update the day history
    int duesAdded = (strcmp(paymentMethod, "3") == 0) ? 1 : 0;
    int duesCleared = (strcmp(paymentMethod, "3") != 0) ? 1 : 0;

    updateHistory(totalPaid, mostSoldItemId + 1, duesAdded, duesCleared);
}



void updateHistory(double totalPaid, int mostSoldItemId, int duesAdded, int duesCleared) {
    // Create a new DayHistory node
    DayHistory *newHistory = (DayHistory *)malloc(sizeof(DayHistory));
    if (!newHistory) {
        printf("Memory allocation failed.\n");
        return;
    }

    // Fill the new history record with data
    getCurrentDate(newHistory->date);
    newHistory->totalPaid = totalPaid;
    newHistory->mostSoldItemId = mostSoldItemId;
    newHistory->duesAdded = duesAdded;
    newHistory->duesCleared = duesCleared;
    newHistory->next = NULL;

    // Check if the date already exists in the history
    DayHistory *current = history;
    while (current != NULL) {
        if (strcmp(current->date, newHistory->date) == 0) {
            // Update existing record instead of adding a new one
            current->totalPaid += totalPaid;
            current->duesAdded += duesAdded;
            current->duesCleared += duesCleared;
            // Update most sold item if necessary

            free(newHistory);
            return;
        }
        current = current->next;
    }

    // If the date is not found, add the new history record to the linked list
    if (history == NULL) {
        history = newHistory;
    } else {
        DayHistory *temp = history;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newHistory;
    }

    printf("\033[1;32mHistory updated successfully for %s.\033[0m\n", newHistory->date);
     waitForEnter();

}



void displayOrderHistory() {
    if (history == NULL) {
        printf("\033[1;31mNo order history available.\033[0m\n");
        return;
    }

    printf("\n\033[1;33m--- Available Dates for Order History ---\033[0m\n");
    DayHistory *current = history;
    int count = 0;

    // Display all available dates
    while (current != NULL) {
        printf("%d. %s\n", ++count, current->date);
        current = current->next;
    }

    // Let user select a date
int choice;
while (1) {
    printf("\nSelect a date by number to view the details (or 0 to cancel): ");

    if (scanf("%d", &choice) == 1) { // Successfully read an integer
        if (choice >= 0 && choice <= count) {
            break; // Valid choice, exit the loop
        } else {
            printf("\033[1;31mInvalid choice. Please enter a number between 0 and %d.\033[0m\n", count);
        }
    } else {
        printf("\033[1;31mInvalid input. Please enter a valid number.\033[0m\n");
        // Clear invalid input from buffer
        while (getchar() != '\n');
    }
}

if (choice == 0) {
    printf("Returning to the main menu.\n");
    return;
}

    // Find and display history for the selected date
    current = history;
    count = 1;
    while (current != NULL) {
        if (count == choice) {

            printf("\n\033[1;33m--- Order History for %s ---\033[0m\n", current->date);
            printf("Total Paid: %.2lf TK\n", current->totalPaid);
            printf("Most Sold Item: %s ..\n", menu[current->mostSoldItemId - 1].name);

            // Motivational message
             printf("\033[1;32mGREAT WORK EVERYONE!\033[0m\n");
             printf("\033[1;32mGREAT DAY FOR THE RESTAURANT!\033[0m\n");
printf("\nPress Enter To Exit...........\n");

 waitForEnter();
  waitForEnter();
  #ifdef _WIN32
                system("cls");  // Windows
            #else
                system("clear");  // Unix-based (Linux/macOS)
            #endif
        }
        current = current->next;
        count++;
    }
}




void clearTableOrder(int tableNo) {
    OrderNode *temp = tables[tableNo - 1].orderList;
    while (temp != NULL) {
        OrderNode *next = temp->next;
        free(temp);
        temp = next;
    }
    tables[tableNo - 1].orderList = NULL;
}

void freeTable(int tableNo) {
    tables[tableNo - 1].isOccupied = 0;
}
