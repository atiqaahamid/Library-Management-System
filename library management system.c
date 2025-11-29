#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure for Book Node
struct Book {
    int id;
    char title[100];
    char author[100];
    struct Book *next;
};

struct Book *head = NULL;

// Function Prototypes
void addBook();
void displayBooks();
void searchBook();
void deleteBook();
void bubbleSortByID();
void selectionSortByTitle();
void sortMenu();

// Add Book
void addBook() {
    struct Book *newBook = (struct Book*) malloc(sizeof(struct Book));

    printf("\nEnter Book ID: ");
    scanf("%d", &newBook->id);

    printf("Enter Book Title: ");
    getchar();
    gets(newBook->title);

    printf("Enter Book Author: ");
    gets(newBook->author);

    newBook->next = head;
    head = newBook;

    printf("\nBook Added Successfully!\n");
}

// Display All Books
void displayBooks() {
    struct Book *temp = head;

    if (temp == NULL) {
        printf("\nNo books available.\n");
        return;
    }

    printf("\n--- Book List ---\n");
    while (temp != NULL) {
        printf("\nID: %d\nTitle: %s\nAuthor: %s\n", temp->id, temp->title, temp->author);
        temp = temp->next;
    }
}

// Search Book
void searchBook() {
    int id;
    printf("\nEnter Book ID to search: ");
    scanf("%d", &id);

    struct Book *temp = head;

    while (temp != NULL) {
        if (temp->id == id) {
            printf("\nBook Found!\n");
            printf("ID: %d\nTitle: %s\nAuthor: %s\n", temp->id, temp->title, temp->author);
            return;
        }
        temp = temp->next;
    }

    printf("\nBook Not Found.\n");
}

// Delete Book
void deleteBook() {
    int id;
    printf("\nEnter Book ID to delete: ");
    scanf("%d", &id);

    struct Book *temp = head, *prev = NULL;

    if (temp != NULL && temp->id == id) {
        head = temp->next;
        free(temp);
        printf("\nBook Deleted Successfully!\n");
        return;
    }

    while (temp != NULL && temp->id != id) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("\nBook Not Found.\n");
        return;
    }

    prev->next = temp->next;
    free(temp);
    printf("\nBook Deleted Successfully!\n");
}

// Bubble Sort by ID
void bubbleSortByID() {
    int swapped;
    struct Book *ptr, *last = NULL;

    if (head == NULL) return;

    do {
        swapped = 0;
        ptr = head;

        while (ptr->next != last) {
            if (ptr->id > ptr->next->id) {
                int tempID = ptr->id;
                char tempTitle[100], tempAuthor[100];

                strcpy(tempTitle, ptr->title);
                strcpy(tempAuthor, ptr->author);

                ptr->id = ptr->next->id;
                strcpy(ptr->title, ptr->next->title);
                strcpy(ptr->author, ptr->next->author);

                ptr->next->id = tempID;
                strcpy(ptr->next->title, tempTitle);
                strcpy(ptr->next->author, tempAuthor);

                swapped = 1;
            }
            ptr = ptr->next;
        }
        last = ptr;
    } while (swapped);

    printf("\nBooks Sorted by ID using Bubble Sort.\n");
}

// Selection Sort by Title
void selectionSortByTitle() {
    struct Book *i, *j, *min;

    for (i = head; i != NULL; i = i->next) {
        min = i;
        for (j = i->next; j != NULL; j = j->next) {
            if (strcmp(j->title, min->title) < 0) {
                min = j;
            }
        }

        if (min != i) {
            int tempID = i->id;
            char tempTitle[100], tempAuthor[100];

            strcpy(tempTitle, i->title);
            strcpy(tempAuthor, i->author);

            i->id = min->id;
            strcpy(i->title, min->title);
            strcpy(i->author, min->author);

            min->id = tempID;
            strcpy(min->title, tempTitle);
            strcpy(min->author, tempAuthor);
        }
    }

    printf("\nBooks Sorted by Title using Selection Sort.\n");
}

// Sorting Menu
void sortMenu() {
    int choice;
    printf("\n--- Sorting Menu ---\n");
    printf("1. Bubble Sort by Book ID\n");
    printf("2. Selection Sort by Book Title\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    switch(choice) {
        case 1: bubbleSortByID(); break;
        case 2: selectionSortByTitle(); break;
        default: printf("\nInvalid Choice.\n");
    }
}

// Main Menu
int main() {
    int choice;
    
    while (1) {
        printf("\n\n=== Library Book Management System ===\n");
        printf("1. Add New Book\n");
        printf("2. Delete a Book\n");
        printf("3. Search a Book\n");
       printf("4. Display All Books\n");
        printf("5. Sort Books\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: addBook(); break;
            case 2: deleteBook(); break;
            case 3: searchBook(); break;
            case 4: displayBooks(); break;
            case 5: sortMenu(); break;
            case 6: exit(0);
            default: printf("\nInvalid Choice! Try again.\n");
        }
    }

    return 0;
}

