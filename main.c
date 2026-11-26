#include <stdio.h>
#include <string.h>

#define MAX_BOOKS 100
#define NAME_SIZE 50

struct Book {
    int id;
    char title[NAME_SIZE];
    char author[NAME_SIZE];
    int available;   /* 1 = available, 0 = issued */
};

struct Book library[MAX_BOOKS];
int totalBooks = 0;

void addBook() {
    if (totalBooks >= MAX_BOOKS) {
        printf("Library is full. Cannot add more books.\n");
        return;
    }

    struct Book newBook;

    printf("Enter Book ID: ");
    scanf("%d", &newBook.id);

    /* Check whether the ID already exists */
    for (int i = 0; i < totalBooks; i++) {
        if (library[i].id == newBook.id) {
            printf("A book with this ID already exists.\n");
            return;
        }
    }

    printf("Enter Book Title: ");
    scanf(" %[^\n]", newBook.title);

    printf("Enter Author Name: ");
    scanf(" %[^\n]", newBook.author);

    newBook.available = 1;

    library[totalBooks] = newBook;
    totalBooks++;

    printf("Book added successfully.\n");
}

void searchBook() {
    int id, found = 0;

    printf("Enter Book ID to search: ");
    scanf("%d", &id);

    for (int i = 0; i < totalBooks; i++) {
        if (library[i].id == id) {
            printf("\nBook Found:\n");
            printf("ID: %d\n", library[i].id);
            printf("Title: %s\n", library[i].title);
            printf("Author: %s\n", library[i].author);

            if (library[i].available == 1) {
                printf("Status: Available\n");
            } else {
                printf("Status: Issued\n");
            }

            found = 1;
            break;
        }
    }

    if (found == 0) {
        printf("Book with ID %d not found.\n", id);
    }
}

void issueBook() {
    int id, found = 0;

    printf("Enter Book ID to issue: ");
    scanf("%d", &id);

    for (int i = 0; i < totalBooks; i++) {
        if (library[i].id == id) {
            found = 1;

            if (library[i].available == 1) {
                library[i].available = 0;
                printf("Book issued successfully.\n");
            } else {
                printf("Book is already issued.\n");
            }

            break;
        }
    }

    if (found == 0) {
        printf("Book with ID %d not found.\n", id);
    }
}

void returnBook() {
    int id, found = 0;

    printf("Enter Book ID to return: ");
    scanf("%d", &id);

    for (int i = 0; i < totalBooks; i++) {
        if (library[i].id == id) {
            found = 1;

            if (library[i].available == 0) {
                library[i].available = 1;
                printf("Book returned successfully.\n");
            } else {
                printf("This book was not issued.\n");
            }

            break;
        }
    }

    if (found == 0) {
        printf("Book with ID %d not found.\n", id);
    }
}

void displayAvailableBooks() {
    int count = 0;

    printf("\nAvailable Books:\n");

    for (int i = 0; i < totalBooks; i++) {
        if (library[i].available == 1) {
            printf("ID: %d | Title: %s | Author: %s\n",
                   library[i].id,
                   library[i].title,
                   library[i].author);
            count++;
        }
    }

    if (count == 0) {
        printf("No books are currently available.\n");
    }
}

int main() {
    int choice;

    while (1) {
        printf("\n===== Digital Library Management System =====\n");
        printf("1. Add Book\n");
        printf("2. Search Book by ID\n");
        printf("3. Issue Book\n");
        printf("4. Return Book\n");
        printf("5. Display Available Books\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            addBook();
        } else if (choice == 2) {
            searchBook();
        } else if (choice == 3) {
            issueBook();
        } else if (choice == 4) {
            returnBook();
        } else if (choice == 5) {
            displayAvailableBooks();
        } else if (choice == 6) {
            printf("Exiting program. Goodbye!\n");
            break;
        } else {
            printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}