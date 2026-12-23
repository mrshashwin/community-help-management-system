
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define FILE_NAME "help_requests.txt"

typedef struct {
    int id;
    char name[50];
    char category[30];
    char location[60];
    char description[150];
    char contact[20];
} HelpRequest;

// Read text safely
void readText(char text[], int size) {
    fgets(text, size, stdin);
    text[strcspn(text, "\n")] = '\0';

    // Prevent breaking the file format
    for (int i = 0; text[i] != '\0'; i++) {
        if (text[i] == '|')
            text[i] = '-';
    }
}

// Generate next request ID
int getNextID() {
    FILE *fp = fopen(FILE_NAME, "r");
    int id, lastID = 0;
    char line[400];

    if (fp == NULL)
        return 1;

    while (fgets(line, sizeof(line), fp)) {
        if (sscanf(line, "%d|", &id) == 1) {
            if (id > lastID)
                lastID = id;
        }
    }

    fclose(fp);
    return lastID + 1;
}

// Register a new help request
void registerRequest() {
    HelpRequest r;

    r.id = getNextID();

    printf("\n--- REGISTER HELP REQUEST ---\n");

    printf("Enter name: ");
    readText(r.name, sizeof(r.name));

    printf("Category (Food/Clothes/Education/Medical): ");
    readText(r.category, sizeof(r.category));

    printf("Enter location: ");
    readText(r.location, sizeof(r.location));

    printf("Describe the help needed: ");
    readText(r.description, sizeof(r.description));

    printf("Contact number (optional): ");
    readText(r.contact, sizeof(r.contact));

    FILE *fp = fopen(FILE_NAME, "a");

    if (fp == NULL) {
        printf("Error saving request!\n");
        return;
    }

    fprintf(fp, "%d|%s|%s|%s|%s|%s\n",
            r.id, r.name, r.category,
            r.location, r.description, r.contact);

    fclose(fp);

    printf("\nRequest registered successfully!\n");
    printf("Your Request ID: %d\n", r.id);
}

// Display all requests
void viewRequests() {
    FILE *fp = fopen(FILE_NAME, "r");
    HelpRequest r;
    int count = 0;

    if (fp == NULL) {
        printf("\nNo requests available yet.\n");
        return;
    }

    printf("\n--- ALL HELP REQUESTS ---\n");

    while (fscanf(fp, "%d|%49[^|]|%29[^|]|%59[^|]|%149[^|]|%19[^\n]\n",
                  &r.id, r.name, r.category,
                  r.location, r.description, r.contact) == 6) {

        printf("\nRequest ID: %d\n", r.id);
        printf("Name: %s\n", r.name);
        printf("Category: %s\n", r.category);
        printf("Location: %s\n", r.location);
        printf("Help needed: %s\n", r.description);
        printf("Contact: %s\n", r.contact);

        count++;
    }

    if (count == 0)
        printf("No valid requests found.\n");

    fclose(fp);
}

// Search requests by category
void searchRequests() {
    FILE *fp = fopen(FILE_NAME, "r");
    HelpRequest r;
    char category[30];
    int found = 0;

    if (fp == NULL) {
        printf("\nNo requests available.\n");
        return;
    }

    printf("\nEnter category to search: ");
    readText(category, sizeof(category));

    printf("\n--- SEARCH RESULTS ---\n");

    while (fscanf(fp, "%d|%49[^|]|%29[^|]|%59[^|]|%149[^|]|%19[^\n]\n",
                  &r.id, r.name, r.category,
                  r.location, r.description, r.contact) == 6) {

        if (strcasecmp(r.category, category) == 0) {
            printf("\nRequest ID: %d\n", r.id);
            printf("Name: %s\n", r.name);
            printf("Category: %s\n", r.category);
            printf("Location: %s\n", r.location);
            printf("Help needed: %s\n", r.description);
            printf("Contact: %s\n", r.contact);
            found = 1;
        }
    }

    if (!found)
        printf("No matching requests found.\n");

    fclose(fp);
}

int main() {
    int choice;
    char input[20];

    printf("====================================\n");
    printf("   COMMUNITY HELP MANAGEMENT SYSTEM\n");
    printf("====================================\n");

    while (1) {
        printf("\n1. Register Help Request");
        printf("\n2. View All Requests");
        printf("\n3. Search by Category");
        printf("\n4. Exit");
        printf("\n\nEnter your choice: ");

        if (fgets(input, sizeof(input), stdin) == NULL)
            break;

        choice = atoi(input);

        switch (choice) {
            case 1:
                registerRequest();
                break;

            case 2:
                viewRequests();
                break;

            case 3:
                searchRequests();
                break;

            case 4:
                printf("\nThank you for helping the community!\n");
                return 0;

            default:
                printf("\nInvalid choice! Try again.\n");
        }
    }

    return 0;
}
