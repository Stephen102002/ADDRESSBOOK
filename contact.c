#include <stdio.h>
#include <stdlib.h>  
#include <string.h>
#include "contact.h"
#include "file.h"
// Function to list all contacts with sorting options
void listContacts(AddressBook *addressBook, int sortCriteria)
{                                                                     // Sort contacts based on the chosen criteri
        if(sortCriteria == 1)
        {                                                                     //  Bubble sort contacts by name
          for (int i = 0; i < addressBook->contactCount - 1; i++) 
          {
            for (int j = 0; j < addressBook->contactCount - i - 1; j++)
             {
                if (strcmp(addressBook->contacts[j].name, addressBook->contacts[j + 1].name) > 0)
                 {                                                  
                    Contact temp = addressBook->contacts[j];     // Swap contacts[j] and contacts[j+1]
                    addressBook->contacts[j] = addressBook->contacts[j + 1];
                    addressBook->contacts[j + 1] = temp;
                }
            }
          }
        }
        else if(sortCriteria == 2)
        {
                                                                                  // Bubble sort conatct by phone
          for(int i = 0; i < addressBook->contactCount - 1; i++) 
          {
            for (int j = 0; j < addressBook->contactCount - i - 1; j++)
             {
                if (strcmp(addressBook->contacts[j].phone, addressBook->contacts[j + 1].phone) > 0)
                 {
                                                                                 // Swap contacts[j] and contacts[j+1]
                    Contact temp = addressBook->contacts[j];
                    addressBook->contacts[j] = addressBook->contacts[j + 1];
                    addressBook->contacts[j + 1] = temp;
                }
            }
          }
        }
        else if(sortCriteria == 3)
        {
                                                                                  // Bubble sort conatct by email id
          for(int i = 0; i < addressBook->contactCount - 1; i++) 
          {
            for (int j = 0; j < addressBook->contactCount - i - 1; j++)
             {
                if (strcmp(addressBook->contacts[j].email, addressBook->contacts[j + 1].email) > 0)
                 {
                                                                                 // Swap contacts[j] and contacts[j+1]
                    Contact temp = addressBook->contacts[j];
                    addressBook->contacts[j] = addressBook->contacts[j + 1];
                    addressBook->contacts[j + 1] = temp;
                }
            }
          }
        } 
        else
        {
            printf("Invalid option. No sorting applied.\n");
        }
        printf("%30s %30s %30s\n", "Name", "Phone", "Email");          // Print contacts in formatted columns
        for(int i = 0; i < addressBook->contactCount; i++)
          {
            printf("%30s %30s %30s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
          }
}
  

void initialize(AddressBook *addressBook)
 {
    addressBook->contactCount = 0;
    //populateAddressBook(addressBook);                                        
    loadContactsFromFile(addressBook);          // Load contacts from file during initialization (After files)
 }

void saveAndExit(AddressBook *addressBook) 
{
    saveContactsToFile(addressBook);           // Save contacts to file
    exit(EXIT_SUCCESS);                       // Exit the program
}


void createContact(AddressBook *addressBook)        // Function to create and validate a new contact
{
	/* Define the logic to create a Contacts */
    Contact tempContact;
    skip:printf("Enter name: ");                   //Input and validate name
    scanf("%[^\n]",tempContact.name);
    getchar();
    if((validate_name(tempContact.name))==0)
    {
        printf("INVALID NAME \n Enter a valid name\n");
        goto skip;                                      // Retry if invalid 
    }
    else
    {
       printf("Valid name\n");
    }

    skip1:printf("Enter phone: ");                         // Input and validate phone                  
    scanf("%s", tempContact.phone);
    getchar();
    if((validate_phone(tempContact.phone,addressBook))==0)
    {
        printf("INVALID PHONE NUMBER \n Enter a valid phone number\n");
        goto skip1;                                       // Retry if invalid
    }
    else
    {
       printf("Valid phone number\n");
    }
    
    skip6:printf("Enter email: ");                       // Input and validate email
    scanf("%[^\n]", tempContact.email);
    getchar();
    if((validate_email(tempContact.email,addressBook))==0)
    {
        printf("INVALID EMAIL\n");                   // Retry if invalid
        goto skip6;
    }
    else
    {
        printf("Valid email\n");
    }
    // Copy local variable to address book at the next index  Save valid contact into address book
    strcpy(addressBook->contacts[addressBook->contactCount].name, tempContact.name);
    strcpy(addressBook->contacts[addressBook->contactCount].phone, tempContact.phone);
    strcpy(addressBook->contacts[addressBook->contactCount].email, tempContact.email);

    addressBook->contactCount++;
}
                                                 // Function to search contact by name, phone, or email
int searchContact(AddressBook *addressBook) 
{
 // Search for a contact by name, phone, or email
/* Define the logic for search */
    int options;
    printf("Searching Contact\n");
    printf("1. Search by Name\n");  
    printf("2. Search by Phone\n");
    printf("3. Search by Email\n");
    scanf("%d",&options); 
    getchar();
    char search[50];
    int i=0,ret=0;
    if(options == 1)                     //Take search input based on option
    {
        printf("Enter name to search: ");
        scanf("%[^\n]",search);
        getchar();
    }
    else if(options == 2)
    {
        printf("Enter phone to search: ");
        scanf("%[^\n]",search);
        getchar();    
    }
    else if(options == 3)
    {
        printf("Enter email to search: ");
        scanf("%[^\n]",search);
        getchar();
    }
    else
     {
        printf("Invalid option.\n");
        return 0;
     }
     
    for(i=0;i<addressBook->contactCount;i++)
    { 
        int match=0; 
        if(options == 1 && strcmp(search, addressBook->contacts[i].name) == 0) //Loop through contacts to find match based on option
        {
            match = 1;
        }
        else if(options == 2 && strcmp(search, addressBook->contacts[i].phone) ==0)
        {
            match = 1;
        }
        else if(options == 3 &&(strcmp(search,addressBook->contacts[i].email) == 0))
        {
            match = 1;
        }
        if(match==1)                               // If match found, print contact details                           
        {
             ret=1;
             printf("Contact Found at index %d\n",i);
             printf("Name: %s\n",addressBook->contacts[i].name);
             printf("Phone: %s\n",addressBook->contacts[i].phone);
             printf("Email: %s\n",addressBook->contacts[i].email);
        }
    }
    if(ret== 0) 
    {
        printf("No contact found.\n");
    }
    return ret;    
}
void editContact(AddressBook *addressBook)               // Function to edit existing contact details
{
	/* Define the logic for Editcontact */
   int ret=searchContact(addressBook);                   // Search before editing
    if(ret!=0)
    {
        int index,subOption;
        char edit[50];
        printf("Enter the index of the contact to edit: ");  
        scanf("%d",&index);
        getchar();
        printf("Editing Contact at index %d\n",index);
        printf("Select what you want to edit:\n");
        printf(" 1.Name\n 2.phone number\n 3.Email\n");
        scanf("%d",&subOption);
        getchar();
        if(subOption==1)                                     // Edit name                         
        {
           skip3: printf("Enter new name: ");
            scanf("%[^\n]",edit);
            getchar();
            if((validate_name(edit))==0)                     //validate new name and retry if invalid
            {
              printf("INVALID NAME \n Enter a valid name\n");
              goto skip3; 
            }
            else
            {
            strcpy(addressBook->contacts[index].name,edit); // if valid update name
            }
        }
        else if(subOption==2)                                 // Edit phone number
        {
            skip4: printf("Enter new phone: ");
            scanf("%[^\n]",edit);
            getchar();
            if((validate_phone(edit,addressBook))==0)        //validate new phone number and retry if invalid
            {
              printf("INVALID PHONE NUMBER \n Enter a valid phone number\n");
              goto skip4;
            }
            else
            {
            strcpy(addressBook->contacts[index].phone,edit);  // if valid update phone number
            }
        }
        else if(subOption==3)
        {
           skip5:printf("Enter new email: ");               //Edit email
            scanf("%[^\n]",edit);
            getchar();
             if((validate_email(edit,addressBook))==0)
             {
              printf("INVALID Email \n Enter a valid email\n");  //validate new email and retry if invalid
              goto skip5;
             }
            else
            {
            strcpy(addressBook->contacts[index].email,edit);     // if valid update email
            }
        }
        else
        {
            printf("Invalid option.\n");                       // Handle invalid edit option 
        }
    }
    else
    {
        printf("Cannot edit. Contact not found.\n");           //if search failed contact cannot edit
        return;
    }

}

void deleteContact(AddressBook *addressBook)           // Function to delete a contact by index
{
	/* Define the logic for deletecontact */
    int r=searchContact(addressBook); 
    if(r!=0)
    {
    int index;
    printf("Enter the index of the contact to delete: ");
    scanf("%d",&index);
    for(int i=index;i<addressBook->contactCount-1;i++)
    {
        addressBook->contacts[i]=addressBook->contacts[i+1];   //Shift contacts to overwrite the delected contact 
    }
    addressBook->contactCount--;    //  Decrease total contacts
    }
    else
    {
        printf("Cannot delete,contact not found\n"); //print if search failed
        return;
    }   
}
