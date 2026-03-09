
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "contact.h"
#include "file.h"
#include <stdbool.h>
#include "populate.h"
#include <ctype.h>

// Check if a character  (A-Z or a-z)
int charcheck(char a)
{
    return ((a >= 'A' && a <= 'Z') || (a >= 'a' && a <= 'z'));
}

// Check if string is a valid number
int char_num(char *num)
{
    int i = 0;
    while (num[i])
    {
        if (!(num[i] >= '0' && num[i] <= '9')) // checking 0 to 9
        {
            return 0;
        }
        i++;
    }
    return 1;
}

// Check if string contains only alphabets and spaces
int valid_name(char *c)
{
    int i = 0;
    if (strlen(c) == 0)
    {
        printf("Array is empty:\n"); // array is empty
        return 0;
    }
    while (c[i])
    {
        if (!(c[i] >= 'a' && c[i] <= 'z' || c[i] >= 'A' && c[i] <= 'Z')) // name only contains character
        {
            if (c[i] != ' ')
            {
                return 0; // return 0
            }
        }
        i++;
    }
    return 1;
}

// Check if phone number
int valid_number(char *num)
{
    if ((strlen(num)) == 10) // definitely 10 number otherwise false
    {
        return 1;
    }
    return 0;
}

// Check if given string (number) is unique
int valid_unique(char *c, AddressBook *addressBook)
{
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        if ((strcmp(c, addressBook->contacts[i].phone) == 0)) // compare two string
        {
            return 0;
        }
    }
    return 1;
}

// Validate phone number
int validnum(char *num, AddressBook *addressBook)
{
    if ((valid_number(num)))
    {
        if ((char_num(num)))
        {
            if ((valid_unique(num, addressBook))) // its checking unique
            {
                return 1; // its return 1
            }
        }
    }
    return 0;
}

// Validate emails format and uniqueness in address book
int emailValidate(char *emailid, AddressBook *addressBook)
{
    for (int i = 0; emailid[i] != '\0'; i++)
    {
        if (!(islower(emailid[i]) || isdigit(emailid[i]) || emailid[i] == '@' || emailid[i] == '.')) // not lower return false
        {
            return 0;
        }
    }

    char *atli = strchr(emailid, '@');  // First occurrence is '@'
    char *dotli = strchr(emailid, '.'); // First occurrence is '.'

    //  proper structure: one '@', one '.', no spaces, valid sequence
    if ((atli != NULL) && (dotli != NULL) && (atli < dotli) && (strchr(emailid, ' ') == NULL))
    {
        if ((atli != emailid) && (*(atli + 1) != '\0') && (strchr(atli + 1, '@') == NULL))
        {
            if ((dotli != emailid) && ((atli + 1) != dotli) && (*(dotli + 1) != '.'))
            {
                if (*(dotli + 1) >= 'a' && *(dotli + 1) <= 'z')
                {
                    size_t j = 0;

                    // Check if email already exists
                    while (j < addressBook->contactCount)
                    {
                        if ((strcmp(emailid, addressBook->contacts[j].email)) != 0) // not equal
                        {
                            j++;
                        }
                        else
                        {
                            break; // equal break
                        }
                    }

                    if (j == addressBook->contactCount) // not there
                    {
                        return 1;
                    }
                }
            }
        }
    }

    return 0;
}

void listContacts(AddressBook *addressBook, int sortCriteria)
{

    // Bubble sort in c
    for (int i = 0; i < addressBook->contactCount - 1; i++)
    {
        for (int j = 0; j < addressBook->contactCount - i - 1; j++)
        {
            int cmp = 0;
            switch (sortCriteria)
            {
            case 1: // Sort by name
                cmp = strcmp(addressBook->contacts[j].name,
                             addressBook->contacts[j + 1].name);
                break;
            case 2: // Sort by phone
                cmp = strcmp(addressBook->contacts[j].phone,
                             addressBook->contacts[j + 1].phone);
                break;
            case 3: // Sort by email
                cmp = strcmp(addressBook->contacts[j].email,
                             addressBook->contacts[j + 1].email);
                break;
            }

            if (cmp > 0) // swap
            {
                Contact temp = addressBook->contacts[j];
                addressBook->contacts[j] = addressBook->contacts[j + 1];
                addressBook->contacts[j + 1] = temp;
            }
        }
    }

    // Print contacts
    printf("\nThere are %d contacts :\n", addressBook->contactCount);
    printf("| %-3s | %-15s | %-12s | %-20s |\n", "No", "NAME", "NUMBER", "EMAIL");
    printf("+-----+-----------------+--------------+----------------------+\n");
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        printf("| %-3d | %-15s | %-12s | %-20s |\n",
               i,
               addressBook->contacts[i].name,
               addressBook->contacts[i].phone,
               addressBook->contacts[i].email);
    }
    printf("+-----+-----------------+--------------+----------------------+\n");
}

// Initialize address book (load contacts from file)
void initialize(AddressBook *addressBook)
{
    addressBook->contactCount = 0;
    loadContactsFromFile(addressBook);
}

// Save contacts and exit program
void saveAndExit(AddressBook *addressBook)
{
    saveContactsToFile(addressBook);
    exit(EXIT_SUCCESS);
}

// Create new contact
void createContact(AddressBook *addressBook)
{
    printf("Enter the details:\n");

    char name[50], num[20], em[50];
    printf("Enter the name: ");
    getchar();
    scanf("%[^\n]", name);
    if (!(valid_name(name))) // validation name
    {
        printf("Invalid name");
        return;
    }

    printf("Enter the number: ");
    scanf("%s", num);

    if (!(validnum(num, addressBook))) // validation number
    {
        printf("Invalid phonenumber");
        return;
    }

    printf("Enter the email: ");
    scanf("%s", em);
    if (!(emailValidate(em, addressBook))) // validate email
    {
        printf("Invalid email");
        return;
    }

    printf("Valid email\n");

    //  data into contact structure
    strcpy(addressBook->contacts[addressBook->contactCount].name, name);
    strcpy(addressBook->contacts[addressBook->contactCount].phone, num);
    strcpy(addressBook->contacts[addressBook->contactCount].email, em);

    addressBook->contactCount++;
    printf("Contact added successfully.");
}

//  Search contact by name, phone, or email
int searchContact(AddressBook *addressBook)
{
    printf("search by name 1:\n");
    printf("search by phone 2:\n");
    printf("search by email 3:\n");
    int choice;
    printf("Enter the choice:\n");
    scanf("%d", &choice);
    char nam[50];
    char ph[20];
    char em[50];

    switch (choice)
    {
    case 1: // Search by name
        printf("enter name: ");
        scanf(" %[^\n]", nam);
        break;

    case 2: // Search by phone
        printf("enter phone number: ");
        scanf("%s", ph);
        break;

    case 3: // Search by email
        printf("enter email number: ");
        scanf("%s", em);
        break;

    default:
        printf("invalid operation\n"); // invalid
        break;
    }

    int i;
    int j = 0;
    // Iterate contacts to find match
    printf("| %-3s | %-15s | %-12s | %-20s |\n", "No", "NAME", "NUMBER", "EMAIL");
    printf("+-----+-----------------+--------------+----------------------+\n");
    for (i = 0; i < addressBook->contactCount; i++)
    {
        switch (choice)
        {
        case 1:
            if (strcasecmp(addressBook->contacts[i].name, nam) == 0)
            {
                j = 1;
                printf("| %-3d | %-15s | %-12s | %-20s |\n",
                       i,
                       addressBook->contacts[i].name,
                       addressBook->contacts[i].phone,
                       addressBook->contacts[i].email);
            }

            break;

        case 2:
            if (strcasecmp(addressBook->contacts[i].phone, ph) == 0)
            {
                j = 1;
                printf("| %-3d | %-15s | %-12s | %-20s |\n",
                       i,
                       addressBook->contacts[i].name,
                       addressBook->contacts[i].phone,
                       addressBook->contacts[i].email);
            }
            break;

        case 3:
            if (strcasecmp(addressBook->contacts[i].email, em) == 0)
            {
                j = 1;
                printf("| %-3d | %-15s | %-12s | %-20s |\n",
                       i,
                       addressBook->contacts[i].name,
                       addressBook->contacts[i].phone,
                       addressBook->contacts[i].email); // printing
            }
            break;

        default:
            printf("Invalid choice\n");
            break;
        }
    }
    printf("+-----+-----------------+--------------+----------------------+\n");
    printf("\n");

    if (j != 1)
    {
        printf("data not found\n");
        return 0;
    }

    return 1;
}

// Edit an existing contact
void editContact(AddressBook *addressBook)
{
    int val = searchContact(addressBook);
    if (val == 0)
    {
        return;
    }
    int index;
    printf("Give index: ");
    scanf("%d", &index);
    printf("Enter option: \n");
    printf("Edit name press 1:\n");
    printf("Edit phone number press 2:\n");
    printf("Edit email press 3:\n");
    int option_for_edit;
    printf("Enter option: ");
    scanf("%d", &option_for_edit);

    switch (option_for_edit)
    {
    case 1: // Edit name
    {
        char name[50];
        printf("Enter name for edit: ");
        getchar();
        scanf("%[^\n]", name);
        if (!(valid_name(name))) // checking name
        {
            printf("Invalid name");
            return;
        }
        strcpy(addressBook->contacts[index].name, name); // copy the string
        break;
    }

    case 2: // Edit phone
    {
        char ar1[50];
        printf("Enter phone number for edit: ");
        getchar();
        scanf("%s", ar1);
        if (!(validnum(ar1, addressBook)))
        {
            printf("Invalid phonenumber");
            return;
        }
        strcpy(addressBook->contacts[index].phone, ar1);
        break;
    }

    case 3: // Edit email
    {
        char ar2[50];
        printf("Enter email for edit: ");
        getchar();
        scanf("%s", ar2);
        if (!(emailValidate(ar2, addressBook)))
        {
            printf("Invalid email");
            return;
        }
        strcpy(addressBook->contacts[index].email, ar2);
        break;
    }

    default:
        printf("Invalid option\n");
        break;
    }
    listContacts(addressBook, 4);
}

// Delete a contact by index
void deleteContact(AddressBook *addressBook)
{
    int val = searchContact(addressBook);
    if (val == 0)
    {
        return;
    }
    int index;
    printf("Give index: ");
    scanf("%d", &index);

    // Shift contacts left to remove one
    for (size_t i = index; i < addressBook->contactCount - 1; i++)
    {
        addressBook->contacts[i] = addressBook->contacts[i + 1];
    }
    addressBook->contactCount--;
    listContacts(addressBook, 4);
}
