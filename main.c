#include <stdio.h>
#include "contact.h"

int main() {
    int choice;                // Variable to store menu choice
    AddressBook addressBook;   // Declare an AddressBook variable
    initialize(&addressBook);   
     // Initialize the address book

    do {
        printf("\nAddress Book Menu:\n");  // Display menu header
        printf("1. Create contact\n");
        printf("2. Search contact\n");
        printf("3. Edit contact\n");
        printf("4. Delete contact\n");
        printf("5. List all contacts\n"); 
    	printf("6. Save contacts\n");		
        printf("7. Exit\n");
        printf("Enter your choice: ");     // Prompt for user input
        scanf("%d", &choice);  
        getchar();                         // Read user's choice
        int sortChoice;                    // Variable for sorting option
        switch (choice)                    // Switch-case to handle menu options
        {
            case 1:     
                createContact(&addressBook);      // Call function to create new contact
                break;
            case 2:
                searchContact(&addressBook);      // Call function to search for a contact
                break;
            case 3:
                editContact(&addressBook);        // Call function to edit an existing contact  
                break;
            case 4:
                deleteContact(&addressBook);      // Call function to delete a contact
                break;
            case 5:   
                   printf("Select options to sort:\n"); // Prompt for sorting criteria
                   printf("1. Sort by Name\n");          // Display sorting options
                   printf("2. Sort by Phone\n");
                   printf("3.Sort by Email\n"); 
                   scanf("%d",&sortChoice);             // Read sorting choice
                listContacts(&addressBook,sortChoice); // Call function to list all contacts with sorting
                break;
            case 6:
                printf("Saving and Exiting...\n");    // Notify user of saving action
                saveContactsToFile(&addressBook);     // Call function to save contacts to file
                break;
            default:
                printf("Invalid choice. Please try again.\n"); // Show error message
            }
    } while (choice != 7);                       // Repeat menu until user chooses 7 (Exit)
    
       return 0;
}
