#include "contact.h"
#include<string.h>
#include<stdio.h>

int validate_name(char*name)
{
    for (int i = 0; name[i] != '\0'; i++) 
    {
        char c = name[i];
        // checking if the charcter is not uppercase (A–Z), lowercase (a–z), and space
        if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||c==' '))
         {
            return 0; // invalid
         }
    }
    return 1; // valid
}
int validate_phone(char*phone,AddressBook *addressBook)
{
 int len=strlen(phone);
    if(len!=10)                  //phone number should be of 10 digits
    {
        return 0; //invalid
    }
    for(int i=0;i<len;i++)
    {
        if(phone[i]<48 || phone[i]>57) //checking if all charcters are digits 
        {
            return 0; //invalid
        }
    }
    for(int i=0;i<addressBook->contactCount;i++)
    {
        if(strcmp(addressBook->contacts[i].phone,phone)==0) //checking for duplicate phone number
        {
            return 0;  //invalid if duplictae found
        }
    }
    return 1; //valid
}
int validate_email(char*email,AddressBook *addressBook)
{
        char*p1=strchr(email,'@');   //checking for presemce of @ and storing it's address
        char*p2=strchr(email,'.');   //checking for presence of . and storing it's address
        if(p1==NULL || p2==NULL || p1>p2 || email[0]=='@'|| email[0]=='.') //checking email contains @ and .and @ comes before. also checking @ and . are not at starting
        {
            return 0; //invalid
        }
    for(int i=0;i<addressBook->contactCount;i++)
     {
        if(strcmp(addressBook->contacts[i].email,email)==0) //checking for duplicate email
        {
            printf("Email already is exists\n");
            return 0;
        }
     }
    for(int i=0;email[i]!='\0';i++)
    {    
        if(email[i]!='@' && email[i]!='.')     //checking characters other than @ and .
        {
           if(!(email[i]>='a'&& email[i]<='z') && (!(email[i]>='0' && email[i]<='9'))) //checking if characters are not lowercase letters or digits
           {
            return 0; //if not invalid
           }
        }
    
        if(email[i]==' ')   //checking for space
        {
            return 0;
        }
        if(email[i]=='@'&& email[i+1]!='.') //checking charcters after @ and before.
        {
            if(email[i+1]==0) //if @ is at the end
            {
                return 0;    //invalid
            }
            int j=i+1;
            for(;(email[j]!='.') && (email[j]!=0);j++) //Looping through charcters between @ and .
            {
            if(!(email[j]>='a' && email[j]<='z') && (!(email[j]>='0' && email[j]<='9'))) //checking if characters are not lowercase letters or digits
            {
               return 0; //invalid
            }
           }
        }
        if(email[i]=='@'&& email[i+1]=='.') //checking if. is immediately after @
        {
            return 0; //invalid
        }
        if(email[i]=='.') //checking charcters after.
        {
            if(email[i+1]==0) // if . is at the end
            {
                return 0; // invalid
            }
            for(int k=i+1;email[k]!=0;k++)
            {
                if(!(email[k]>='a' && email[k]<='z')) //checking if charcter after . is not lowercase letter
                {
                    return 0; // invalid
                }
            }
        }
    }
    return 1; //valid
}
