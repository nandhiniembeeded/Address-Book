#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdio_ext.h>
#include <ctype.h>
#include "contact.h"
#include "file.h"
#include "populate.h"

extern int count;
extern int arr[100];


void is_valid_name(AddressBook *addressBook,char *str)
{
    int i,flag;
    do
    {
        printf("Enter the name:");
        __fpurge(stdin);
        flag=0;
        scanf("%[^\n]", str);
        for(int i=0;str[i] != '\0';i++)
        {
            if(!(str[i] >= 'a' && str[i] <= 'z' || str[i] == ' ' || str[i] =='.' || str[i] >= 'A' && str[i] <= 'Z'))
            {
                flag=1;
                printf("Name should not Contain special Characters.\n");
                break;
            }
        }
    } while (flag!=0); 
}

void is_valid_phone(AddressBook *addressBook,char *str)
{
    int i,flag;
    do
    {
        printf("Enter the Phone number: ");
        flag=0;
        __fpurge(stdin);
        scanf("%s", str);
        if(strlen(str) < 10)
        {
            printf("The given number has less than 10 digits.\n");
            flag=1;
            continue;
        }
        if(strlen(str) > 10)
        {
            printf("The given number has more than 10 digits.\n");
            flag=1;
            continue;
        }
        for(int i=0;str[i] != '\0';i++)
        {
            if(str[i] >= '0' && str[i] <= '9')
            {
                flag=0;
            }
            else
            {
                flag=1;
                printf("Mobile Number must Be Digits.\n");
                break;
            }
        }
        if(flag==1)
        continue;

        for(int j=0;j<addressBook->contactCount;j++)//if the number is correct then compare previous number whether it is already present are not
        {
            if (strcmp(addressBook->contacts[j].phone, str) == 0)
            {
                printf("....This mobile number already exists....\n");
                flag=1;
                break;
            }
        }
    } while (flag!=0);
}

void is_valid_email(AddressBook *addressBook,char *str ) 
{
    int i,flag;
    do
    {
        printf("Enter the email: ");
        __fpurge(stdin);
        scanf("%s",str);
        flag=0;
        int len=strlen(str);
        if (len < 5) 
        {
            flag=1;
            continue;
        }
        if (str[0] == '@' || (str[0] >= '0' && str[0] <= '9'))
        {
            flag=1;
            continue;
        }
        for (int i = 0; i < len; i++) 
        {
            char c = str[i];
            if (!((c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') || c == '@' || c == '.' || c == '_' || c == '-')) 
            {
                flag=1;
                printf("Mail should not contain that special characters or uppercase letters.\n");
                break;
            }
        }
        if(flag==1)
        continue;
        if(!strchr(str,'@'))
        {
            printf("@ is mandatory.\n");
            flag=1;
            continue;
        }
        char *ptr=strstr(str,".com");
        if (!ptr)
        {
            printf(".com should be mandatory\n");
            flag=1;
            continue;
        }
        if(!isalnum(*(--ptr)))
        {
            printf("Before .com there should be alphabet or digit\n");
            flag=1;
            continue;
        }
        if (strcasecmp(&str[len - 4], ".com") != 0)
        {
            printf(".com should be at the end\n");
            flag=1;
            continue;
        }

        for(int j=0;j<addressBook->contactCount;j++)//if the number is correct then compare previous number whether it is already present are not
        {
            if (strcmp(addressBook->contacts[j].email, str) == 0)
            {
                printf("....This email already exists....\n");
                flag=1;
                break;
            }
        }
    } while (flag!=0);
}

void search_by_name(AddressBook *addressBook,char *str) 
{
    int found = 0;
    printf("Enter the name:");
    __fpurge(stdin);
    count=0;
    scanf("%[^\n]",str);
    for (int i = 0; i < addressBook->contactCount; i++) {
        if (strcmp(addressBook->contacts[i].name, str) == 0) {
            printf("%-3d| %s | %s | %s\n",count+1,
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email);
            found = 1;
            arr[count++]=i;
        }
    }

    if (!found)
        printf("No contact found with that email.\n");
}


void search_by_phone( AddressBook *addressBook, char *str) 
{
    int found =0;
    printf("Enter the number:");
    __fpurge(stdin);
    count=0;
    scanf("%s",str);
    for (int i = 0; i < addressBook->contactCount; i++) {//comapring the present string with previous strings that are present are not
        if (strcmp(addressBook->contacts[i].phone, str) == 0) {
            printf("%-3d| %s | %s | %s\n",count+1,
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email);
            found =1;
            arr[count++]=i;
            break;
        }
    }
    if(!found)
    printf("No contact found with that phone number.\n");
}

void search_by_email(AddressBook *addressBook,char *str) 
{
    int found = 0;
    printf("Enter the mail:");
    __fpurge(stdin);
    count=0;
    scanf("%s",str);
    for (int i = 0; i < addressBook->contactCount; i++) {
        if (strcasecmp(addressBook->contacts[i].email, str) == 0) {
            printf("%-3d| %s | %s | %s\n",count+1,
                   addressBook->contacts[i].name,
                   addressBook->contacts[i].phone,
                   addressBook->contacts[i].email);
            found = 1;
            arr[count++]=i;
            break;
        }
    }
    if (!found)
        printf("No contact found with that email.\n");
}

