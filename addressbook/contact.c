#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdio_ext.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

int count;
int arr[100];

void listContacts(AddressBook *addressBook) //int sortCriteria) 
{
    // Sort contacts based on the chosen criteria
    printf("%-20s %-15s %-20s\n","NAME","MOBILE NUMBER","MAIL ID");
    for(int i=0;i<addressBook->contactCount;i++)
    {
        printf("%-20s ",addressBook->contacts[i].name);
        printf("%-15s ",addressBook->contacts[i].phone);
        printf("%-20s\n",addressBook->contacts[i].email);
    } 
}
void initialize(AddressBook *addressBook) {
    addressBook->contactCount = 0;
    // populateAddressBook(addressBook);
    
    // Load contacts from file during initialization (After files)
    loadContactsFromFile(addressBook);
}
void saveAndExit(AddressBook *addressBook) {
    saveContactsToFile(addressBook); // Save contacts to file
    exit(EXIT_SUCCESS); // Exit the program
}

void createContact(AddressBook *addressBook)
{
    int i=0,count=0;
    char name[100], phone[15], email[100]; 
    is_valid_name(addressBook,name);
    strcpy(addressBook->contacts[addressBook->contactCount].name,name);
    is_valid_phone(addressBook,phone);
    strcpy(addressBook->contacts[addressBook->contactCount].phone,phone);
    is_valid_email(addressBook,email);
    strcpy(addressBook->contacts[addressBook->contactCount].email,email);
    addressBook->contactCount++;
    printf("Contact Successfully created. ");
}


void searchContact(AddressBook *addressBook)
{
    int ch=0;
    char enteredname[100],enteredphone[15],enteredemail[100]; 
    printf("Search Main Menu\n");
    printf("1. Serach By name\n");
    printf("2. Search by Phone\n");
    printf("3. Search by Email_id\n");
    printf("Enter your choice to search contact: ");
    scanf("%d",&ch);
    switch(ch)
    {
        case 1:
            char enteredname[50];
            search_by_name( addressBook,enteredname);
            break;
        case 2:
            char enteredphone[20];
            search_by_phone( addressBook,enteredphone);
            break;
        case 3:
            char enteredemail[100];
            search_by_email(addressBook,enteredemail);
            break;
        default:
            printf("Invalid choice,Please try again!"); 
            count=0;      
        }   
}

void editContact(AddressBook *addressBook)
{
	/* Define the logic for Editcontact */ 
    if (addressBook->contactCount==0)
    {
        printf("No contacts are created\n");
        return;
    }
    searchContact(addressBook);
    if(count==0)
    return;
    int sno=1;
    if(count!=1)
    {
        printf("With same name Duplicate contacts are there\nEnter serial number\n");
        scanf("%d",&sno);
    }
    int ch=0;
    char enteredname[100],enteredphone[15],enteredemail[100]; 
    printf("Edit Main Menu\n");
    printf("1. Edit By name\n");
    printf("2. Edit by Phone\n");
    printf("3. Edit by Email_id\n");
    printf("Enter your choice to edit contact: ");
    scanf("%d",&ch);
    switch(ch)
    {
        case 1:
            char newname[50];
            is_valid_name(addressBook,newname);
            strcpy(addressBook->contacts[arr[sno-1]].name, newname);
           
            break;
        case 2:
            char newphone[20];
            is_valid_phone(addressBook,newphone);
            strcpy(addressBook->contacts[arr[sno-1]].phone, newphone);
            break;
        case 3:
            char newemail[100];
            is_valid_email(addressBook,newemail);
            strcpy(addressBook->contacts[arr[sno-1]].email,newemail);
            break;
        default:
            printf("Invalid choice,Please try again!");       
        }   
}

void deleteContact(AddressBook *addressBook)
{
    if (addressBook->contactCount==0)
    {
        printf("No contacts are created\n");
        return;
    }
    searchContact(addressBook);
    if(count==0)
    return;
    int sno=1;
    if(count!=1)
    {
        printf("With same name Duplicate contacts are there\nEnter serial number\n");
        scanf("%d",&sno);
    }
    for(int i =arr[sno-1];i<addressBook->contactCount-1;i++)
    { 
        strcpy(addressBook->contacts[i].name, addressBook->contacts[i+1].name);
        strcpy(addressBook->contacts[i].phone, addressBook->contacts[i+1].phone);
        strcpy(addressBook->contacts[i].email, addressBook->contacts[i+1].email);
    }
    addressBook->contactCount--; 
    printf("Contact Deleted Sucessfully\n");
}
