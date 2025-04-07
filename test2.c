#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define STRINGLIMIT 30

typedef struct Pet *nd;
struct Pet {
    int petID;
    char type[STRINGLIMIT];
    char breed[STRINGLIMIT];
    char ageGroup[STRINGLIMIT];
    float price;
    int amount;
    struct Pet *next;
}PET;

void menu();
void option(int choice, struct Pet** head);
void errorMessage(int errorNum);
void input(char* prompt, char* buffer, int limit);
void clearSystem();
void keyContinue();

void addPet(struct Pet** head); 
void displayType(struct Pet* head);
void displayBreed(struct Pet* head);
void displayAll(struct Pet* head);
void searchAndDeleteRecord(struct Pet** head);
void searchAndEditRecord(struct Pet* head);
void search(struct Pet* head);

int validNumber(int number);
void clearList(struct Pet* head);

int main(void) {
    struct Pet* head = NULL;
    int choice;

    do {
        menu();
        printf("Enter your choice: ");
        scanf("%d", &choice);
        option(choice, &head);
    } while (choice != 8);

    clearList(head);
    return 0;
}

void menu() {
    printf("\n------------- Sillimanian Pet Shop -------------\n");
    printf("1. Add a Pet\n");
    printf("2. Search and Edit a Record\n");
    printf("3. Search and Delete a Record\n");
    printf("4. Display Records by Pet Type\n");
    printf("5. Display Records by Pet Breed\n");
    printf("6. Display All Records\n");
    printf("7. Search by price range and age\n");
    printf("8. Exit\n");
    printf("------------------------------------------------\n");
}

void option(int choice, struct Pet** head) { 
    switch (choice) {
        case 1:
            addPet(head);
            break;
        case 2:
            searchAndEditRecord(*head);
            break;
        case 3:
            searchAndDeleteRecord(head);
            break;
        case 4:
            displayType(*head);
            break;
        case 5:
            displayBreed(*head);
            break;
        case 6:
            displayAll(*head);
            break;
        case 7:
            search(*head);
            break;
        case 8:
            printf("Exiting the program.\n");
            break;
        default:
            errorMessage(1);
    }
    clearSystem();
}

void errorMessage(int errorNum) {
    switch (errorNum) {
        case 1:
            printf("Invalid choice. Please try again.\n");
            break;
        case 2:
            printf("Error. Maximum pet records reached.\n");
            break;
        case 3:
            printf("Error. Pet ID must be a 5-digit number.\n");
            break;
        case 4:
            printf("Error. Pet ID already exists.\n");
            break;
        case 5:
            printf("Error. Invalid selling price.\n");
            break;
        case 6:
            printf("No data found matching the criteria.\n");
            break;
    }
}

void keyContinue() {
    printf("Press any key to continue...\n");
    getchar();
}

void clearSystem() {
    // system("cls"); // For Windows
    system("clear"); // For Linux and Mac
}

void input(char* prompt, char* buffer, int limit) {
    printf("%s", prompt);
    fgets(buffer, limit, stdin);
    buffer[strcspn(buffer, "\n")] = 0;
}

void addPet(struct Pet** head) {
    clearSystem();
    int petID, validInput, duplicate = 0;

    struct Pet* newPet = (struct Pet*)malloc(sizeof(struct Pet));
    if (!newPet) {
        printf("Memory allocation failed.\n");
        return;
    }

    do {
        printf("Enter 5-digit number for Pet ID: ");
        validInput = scanf("%d", &petID);
        while (getchar() != '\n');

        if (validInput != 1 || !validNumber(petID)) {
            errorMessage(3);
            continue;
        }

        struct Pet* current = *head;
        while (current != NULL) {
            if (current->petID == petID) {
                errorMessage(4);
                duplicate = 1;
                break;
            }
            current = current->next;
        }

        if (!duplicate) {
            newPet->petID = petID;
            break;
        }

    } while (1);

    input("Enter Pet Type: ", newPet->type, STRINGLIMIT);
    input("Enter Pet Breed: ", newPet->breed, STRINGLIMIT);
    input("Enter Age Group: ", newPet->ageGroup, STRINGLIMIT);

    do {
        printf("Enter Selling Price: ");
        validInput = scanf("%f", &newPet->price);
        while (getchar() != '\n');
        if (validInput == 1 && newPet->price >= 1.00) {
            break;
        } else {
            errorMessage(5);
        }
    } while (validInput != 1 || newPet->price < 1.00);

    printf("Enter amount on hand: ");
    scanf("%d", &newPet->amount);
    while (getchar() != '\n');
    newPet->next = NULL;

    
    if (*head == NULL || strcmp(newPet->type, (*head)->type) < 0) {
        newPet->next = *head;
        *head = newPet;
    } else {
        struct Pet* current = *head;
        while (current->next != NULL && strcmp(newPet->type, current->next->type) > 0) {
            current = current->next;
        }
        newPet->next = current->next;
        current->next = newPet;
    }

    printf("Data has been successfully saved.\n");
}

int validNumber(int number) {
    return (number >= 10000 && number <= 99999);
}

void searchAndEditRecord(struct Pet* head) {
    clearSystem();
    char type[STRINGLIMIT];
    struct Pet* current = head;

    printf("Enter Pet Type to edit: ");
    scanf("%s", type);
    while (getchar() != '\n'); // Clear input buffer

    while (current != NULL) {
        if (strcasecmp(current->type, type) == 0) {
            printf("Pet record found:\n");
            printf("----------------------------------------------------\n");
            printf("Pet ID          | %5d\n", current->petID);
            printf("Pet Type        | %5s\n", current->type);
            printf("Pet Breed       | %5s\n", current->breed);
            printf("Age Group       | %5s\n", current->ageGroup);
            printf("Selling Price   | P%5.2f\n", current->price);
            printf("Amount          | %5d\n", current->amount);
            printf("----------------------------------------------------\n");

            int newPetID;
            printf("Enter new Pet ID: ");
            scanf("%d", &newPetID);
            while (getchar() != '\n'); // Clear input buffer

            if (validNumber(newPetID)) {
                current->petID = newPetID;
            } else {
                errorMessage(3);
                return;
            }

            printf("Enter new Pet Type: ");
            scanf("%s", current->type);
            printf("Enter new Pet Breed: ");
            scanf("%s", current->breed);
            printf("Enter new Age Group: ");
            scanf("%s", current->ageGroup);

            do {
                printf("Enter new Selling Price: ");
            } while (scanf("%f", &current->price) != 1 || current->price < 1.00);
            while (getchar() != '\n'); // Clear input buffer

            printf("Enter amount on hand: ");
            scanf("%d", &current->amount);

            printf("Record updated successfully.\n");
            return;
        }
        current = current->next;
    }
    errorMessage(6);
}

void searchAndDeleteRecord(struct Pet** head) {
    clearSystem();
    char type[STRINGLIMIT];
    struct Pet* current = *head;
    struct Pet* previous = NULL;

    printf("Enter Pet Type to delete: ");
    scanf("%s", type);
    while (getchar() != '\n'); // Clear input buffer

    while (current != NULL) {
        if (strcasecmp(current->type, type) == 0) {
            printf("Pet record found:\n");
            printf("----------------------------------------------------\n");
            printf("Pet ID          | %5d\n", current->petID);
            printf("Pet Type        | %5s\n", current->type);
            printf("Pet Breed       | %5s\n", current->breed);
            printf("Age Group       | %5s\n", current->ageGroup);
            printf("Selling Price   | P%5.2f\n", current->price);
            printf("Amount          | %5d\n", current->amount);
            printf("----------------------------------------------------\n");

            char option;
            printf("You are about to delete this record. Do you want to continue (Y/N)? ");
            scanf(" %c", &option);
            while (getchar() != '\n'); // Clear input buffer

            if (option == 'Y' || option == 'y') {
                if (previous == NULL) {
                    *head = current->next; // Deleting the head
                } else {
                    previous->next = current->next; // Bypass the current node
                }
                free(current); // Free the memory
                printf("Record deleted successfully.\n");
            }
            return; // Exit after deletion
        }
        previous = current; // Move to the next node
        current = current->next;
    }
    errorMessage(6); // No record found
}

void displayType(struct Pet* head) {
    clearSystem();
    int found = 0;
    char type[STRINGLIMIT];

    printf("Enter Pet Type to display: ");
    fgets(type, STRINGLIMIT, stdin);
    type[strcspn(type, "\n")] = 0;

    printf("Searching for Pet Type: %s\n", type);
    struct Pet* current = head;
    while (current != NULL) {
        if (strcasecmp(current->type, type) == 0) {
            found = 1;
            printf("----------------------------------------------------\n");
            printf("Pet ID          | %5d\n", current->petID);
            printf("Pet Type        | %5s\n", current->type);
            printf("Pet Breed       | %5s\n", current->breed);
            printf("Age Group       | %5s\n", current->ageGroup);
            printf("Selling Price   | P%5.2f\n", current->price);
            printf("Amount          | %5d\n", current->amount);
            printf("----------------------------------------------------\n");
        }
        current = current->next;
    }

    if (!found) {
        printf("No records found for Pet Type: %s\n", type);
        errorMessage(6);
    }
}

void displayBreed(struct Pet* head) {
    clearSystem();
    int found = 0;
    char breed[STRINGLIMIT];

    printf("Enter Pet Breed to display: ");
    fgets(breed, STRINGLIMIT, stdin);
    breed[strcspn(breed, "\n")] = 0;

    printf("Searching for Pet Breed: %s\n", breed);
    struct Pet* current = head;
    while (current != NULL) {
        if (strcasecmp(current->breed, breed) == 0) {
            found = 1;
            printf("----------------------------------------------------\n");
            printf("Pet ID          | %5d\n", current->petID);
            printf("Pet Type        | %5s\n", current->type);
            printf("Pet Breed       | %5s\n", current->breed);
            printf("Age Group       | %5s\n", current->ageGroup);
            printf("Selling Price   | P%5.2f\n", current->price);
            printf("Amount          | %5d\n", current->amount);
            printf("----------------------------------------------------\n");
        }
        current = current->next;
    }

    if (!found) {
        printf("No records found for Pet Breed: %s\n", breed);
        errorMessage(6);
    }
}

void displayAll(struct Pet* head) {
    clearSystem();
    if (head == NULL) {
        printf("No pet records available.\n");
    } else {
        struct Pet* current = head;
        while (current != NULL) {
            printf("----------------------------------------------------\n");
            printf("Pet ID          | %5d\n", current->petID);
            printf("Pet Type        | %5s\n", current->type);
            printf("Pet Breed       | %5s\n", current->breed);
            printf("Age Group       | %5s\n", current->ageGroup);
            printf("Selling Price   | P%5.2f\n", current->price);
            printf("Amount          | %5d\n", current->amount);
            printf("----------------------------------------------------\n");
            current = current->next;
        }

        printf("Press any key to continue...");
        getchar();
        while (getchar() != '\n'); // Wait for user input
        clearSystem();
    }
}

void search(struct Pet* head) {
    clearSystem();
    int found = 0;
    float minPrice, maxPrice;
    char ageGroup[STRINGLIMIT];
    
    do {
        printf("Enter minimum selling price: ");
    } while (scanf("%f", &minPrice) != 1 || minPrice < 1.00);
    while (getchar() != '\n'); // Clear input buffer
    
    do {
        printf("Enter maximum selling price: ");
    } while (scanf("%f", &maxPrice) != 1 || maxPrice < minPrice);
    while (getchar() != '\n'); // Clear input buffer
    
    printf("Enter age group to filter: ");
    fgets(ageGroup, STRINGLIMIT, stdin);
    ageGroup[strcspn(ageGroup, "\n")] = 0; // Remove newline character
    
    struct Pet* current = head;
    while (current != NULL) {
        if (current->price >= minPrice && current->price <= maxPrice && strcasecmp(current->ageGroup, ageGroup) == 0) {
            found = 1;
            printf("----------------------------------------------------\n");
            printf("Pet ID          | %5d\n", current->petID);
            printf("Pet Type        | %5s\n", current->type);
            printf("Pet Breed       | %5s\n", current->breed);
            printf("Age Group       | %5s\n", current->ageGroup);
            printf("Selling Price   | P%5.2f\n", current->price);
            printf("Amount          | %5d\n", current->amount);
            printf("----------------------------------------------------\n");
        }
        current = current->next;
    }
    
    if (!found) {
        errorMessage(6);
    }
}
    
void clearList(struct Pet* head) {
    struct Pet* current = head;
    struct Pet* next;
    while (current != NULL) {
        next = current->next;
        free(current);
        current = next;
    }
}
    
