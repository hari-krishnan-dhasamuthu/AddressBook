#include <stdio.h>
#include <stdlib.h>
#include "file.h"

// Save all contacts from AddressBook to "contacts.csv"
void saveContactsToFile(AddressBook *addressBook)
{
    FILE *p = fopen("contacts.csv", "w"); // Open file in write mode

    if (addressBook == NULL) // if AddressBook pointer is NULL
    {
        fprintf(stderr, "AddressBook is NULL\n");
        return;
    }

    if (p == NULL) // Check  file failed to open
    {
        fprintf(stderr, "Cannot open the file\n");
        return;
    }

    fprintf(p, "%d\n", addressBook->contactCount); // Write total number of contacts
    printf("File opened successfully.\n");

    // Write each contact as "name,phone,email"
    for (int i = 0; i < addressBook->contactCount; i++)
    {
        fprintf(p, "%s,%s,%s\n",
                addressBook->contacts[i].name,
                addressBook->contacts[i].phone,
                addressBook->contacts[i].email);
    }
    fclose(p); // Close file after writing
}

// Load all contacts from "contacts.csv" into AddressBook
void loadContactsFromFile(AddressBook *addressBook)
{
    FILE *p = fopen("contacts.csv", "r"); // Open file in read mode
    int ch = 0;

    fseek(p, 0, SEEK_END); // Move to end of file
    long size = ftell(p);  // Get file size
    if (size == 0)         // If file is empty, return
    {
        fclose(p);
        return;
    }
    rewind(p); // Move back to beginning of file

    fscanf(p, "%d\n", &addressBook->contactCount); // Read total contact count

    // Read each line as "name,phone,email"
    while (ch < addressBook->contactCount)
    {
        fscanf(p, "%[^,],%[^,],%[^\n]\n",
               addressBook->contacts[ch].name,
               addressBook->contacts[ch].phone,
               addressBook->contacts[ch].email);
        ch++;
    }
    fclose(p); // Close file after reading
}
