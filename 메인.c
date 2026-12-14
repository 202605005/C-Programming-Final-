#include <stdio.h>
#include <string.h>

#define MAX_BOOKS 100
#define TITLE_LEN 50
#define AUTHOR_LEN 30

char titles[MAX_BOOKS][TITLE_LEN];
char authors[MAX_BOOKS][AUTHOR_LEN];
int rented[MAX_BOOKS]; // 0: Available, 1: Rented
int bookCount = 0;

void clearBuffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

// 1. Register a book
void registerBook(void) {
    if (bookCount >= MAX_BOOKS) {
        printf("Cannot register more books. (Max: %d)\n", MAX_BOOKS);
        return;
    }

    clearBuffer();
    printf("Enter book title: ");
    if (scanf_s("%49[^\n]", titles[bookCount], (unsigned)sizeof(titles[bookCount])) != 1) {
        clearBuffer();
        printf("Invalid title input.\n");
        return;
    }

    clearBuffer();
    printf("Enter author name: ");
    if (scanf_s("%29[^\n]", authors[bookCount], (unsigned)sizeof(authors[bookCount])) != 1) {
        clearBuffer();
        printf("Invalid author input.\n");
        return;
    }

    rented[bookCount] = 0;
    printf("'%s' has been registered. (Book ID: %d)\n", titles[bookCount], bookCount + 1);
    bookCount++;
}

// 2. Search for a book
void searchBook(void) {
    char keyword[TITLE_LEN];
    int found = 0;

    if (bookCount == 0) {
        printf("No books registered.\n");
        return;
    }

    clearBuffer();
    printf("Enter title keyword to search: ");
    if (scanf_s("%49[^\n]", keyword, (unsigned)sizeof(keyword)) != 1) {
        clearBuffer();
        printf("Invalid search keyword.\n");
        return;
    }

    printf("\n--- Search Results ---\n");
    for (int i = 0; i < bookCount; i++) {
        if (strstr(titles[i], keyword) != NULL) {
            if (rented[i] == 0) {
                printf("ID: %d | Title: %s | Author: %s | Status: Available\n",
                    i + 1, titles[i], authors[i]);
            }
            else {
                printf("ID: %d | Title: %s | Author: %s | Status: Rented\n",
                    i + 1, titles[i], authors[i]);
            }
            found++;
        }
    }

    if (found == 0) {
        printf("No matching books found.\n");
    }
}

// 3. Rent a book
void rentBook(void) {
    int num;

    if (bookCount == 0) {
        printf("No books registered.\n");
        return;
    }

    printf("Enter Book ID to rent (1 ~ %d): ", bookCount);
    if (scanf_s("%d", &num) != 1) {
        clearBuffer();
        printf("Please enter a valid number.\n");
        return;
    }

    if (num < 1 || num > bookCount) {
        printf("Book ID does not exist.\n");
        return;
    }

    if (rented[num - 1] == 1) {
        printf("'%s' is already rented.\n", titles[num - 1]);
    }
    else {
        rented[num - 1] = 1;
        printf("'%s' has been rented successfully.\n", titles[num - 1]);
    }
}

int main(void) {
    int menu;

    while (1) {
        printf("\n===== Library Management System =====\n");
        printf("1. Register Book\n");
        printf("2. Search Book\n");
        printf("3. Rent Book\n");
        printf("0. Exit\n");
        printf("Select menu: ");

        if (scanf_s("%d", &menu) != 1) {
            clearBuffer();
            printf("Please enter a number.\n");
            continue;
        }

        switch (menu) {
        case 1:
            registerBook();
            break;
        case 2:
            searchBook();
            break;
        case 3:
            rentBook();
            break;
        case 0:
            printf("Exiting program.\n");
            return 0;
        default:
            printf("Invalid menu selection. Enter 0-3.\n");
            break;
        }
    }
}