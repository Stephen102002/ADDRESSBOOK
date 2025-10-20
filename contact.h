#ifndef CONTACT_H
#define CONTACT_H

#define MAX_CONTACTS 100

typedef struct {     // Structure to hold contact details
    char name[50];
    char phone[20];
    char email[50];
} Contact;           

typedef struct {         // Structure to hold address book details
    Contact contacts[100]; // Array to store contacts
    int contactCount;  // Variable to store the number of contacts
} AddressBook; 

void createContact(AddressBook *addressBook);    // Function to create and add a new contact
int searchContact(AddressBook *addressBook);      // Function to search for a contact
void editContact(AddressBook *addressBook);       // Function to edit an existing contact
void deleteContact(AddressBook *addressBook);     // Function to delete a contact
void listContacts(AddressBook *addressBook, int sortCriteria); // Function to list all contacts with sorting options
void initialize(AddressBook *addressBook);  // Function to initialize the address book
void saveContactsToFile(AddressBook *AddressBook); // Function to save contacts to a file
int validate_name(char*name);                      // Function to validate name
int validate_phone(char*phone,AddressBook *addressBook); // Function to validate phone number
int validate_email(char*email,AddressBook *addressBook);  // Function to validate email
#endif
