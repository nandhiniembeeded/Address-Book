#include <stdio.h>
#include "file.h"

void saveContactsToFile(AddressBook *addressBook) {
    FILE *fptr = fopen("save.csv","w");
    if(fptr == NULL)
    {
        printf("File opening failed.");
        return;
    }
    fprintf(fptr,"%d\n",addressBook->contactCount);
    for(int i=0;i<addressBook->contactCount;i++)
    {
        fprintf(fptr,"%s,%s,%s\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }
    fclose(fptr);
}

void loadContactsFromFile(AddressBook *addressBook) 
{
    FILE *fptr1 = fopen("save.csv","r");
    if(fptr1 == NULL)
    {
        printf("Failed to open fail");
        return;
    }
    fscanf(fptr1,"%d\n",&addressBook->contactCount);
    for(int i =0;i<addressBook->contactCount;i++)
    {
        fscanf(fptr1,"%[^,],%[^,],%[^\n]\n",addressBook->contacts[i].name,addressBook->contacts[i].phone,addressBook->contacts[i].email);
    }
    fclose(fptr1);
    
}
