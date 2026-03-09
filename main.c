/*
Name: Hari krishnan D
Starting date:15-09-2025
Ending date:  24-09-2025
Descripton :
        Address Book is an  console application written in C. It can work on all platforms which have a C compiler or cross-compiler.
    The application keeps track of contact names and telephone/mobile numbers and e-mail addresses. It is a console application
    which uses standard C I/O for adding names, phone numbers and e-mail addresses, searching names and associated numbers and
    email addresses, updating numbers and email addresses, and deleting contacts.
sample input: Address Book Menu:
1. Create contact
2. Search contact
3. Edit contact
4. Delete contact
5. List all contacts
6. Save contacts
7. Exit
Enter your choice: 1
output: Enter name: John Doe
Enter phone: 9876543210
Enter email: john@example.com
Contact added successfully.
sample input: Address Book Menu:
1. Create contact
2. Search contact
3. Edit contact
4. Delete contact
5. List all contacts
6. Save contacts
7. Exit
Enter your choice: 7
output : Exiting program...

*/
#include <stdio.h>
#include "contact.h"

int main()
{
    int choice, sortChoice;
    AddressBook addressBook;  // Create AddressBook instance
    initialize(&addressBook); // Load contacts from file (initialize)

    do
    {
        // Display menu options
        printf("\nAddress Book Menu:\n");
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n");
        printf("6. Save contacts\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice); // Read user choice

        // Perform operation based on choice
        switch (choice)
        {
        case 1:
            createContact(&addressBook); // Add new contact
            break;
        case 2:
            searchContact(&addressBook); // Search by name/phone/email
            break;
        case 3:
            editContact(&addressBook); // Edit existing contact
            break;
        case 4:
            deleteContact(&addressBook); // Delete contact
            break;
        case 5:
            // Sorting menu before listing contacts
            printf("Display sort menu:\n");
            printf("1. Sort by name\n");
            printf("2. Sort by number\n");
            printf("3. Sort by email\n");
            printf("4. Normal method\n");
            printf("Enter the option: ");
            scanf("%d", &sortChoice);

            if (sortChoice >= 1 && sortChoice <= 4)
            {
                listContacts(&addressBook, sortChoice); // Show contacts with sort
            }
            else
            {
                printf("Invalid option\n");
            }
            break;
        case 6:
            printf("Saving contacts...\n");
            saveContactsToFile(&addressBook); // Save contacts to file
            break;
        case 7:
            printf("Exiting program...\n"); // Exit message
            break;
        default:
            printf("Invalid choice. Please try again.\n"); // Invalid input
        }
    } while (choice != 7); // Repeat until user exits

    return 0; // Program ends
}
