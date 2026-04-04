#include "addressbook.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define CSV_FILE "database.csv"

int validate_phone(char *phone);
int validate_email(char *email);

struct AddressBook addressBook;

void save_to_csv(struct AddressBook *addressBookPtr)
{
    FILE *fp = fopen(CSV_FILE, "w");
    if (fp == NULL)
    {
        printf("Error: Could not open file for saving.\n");
        return;
    }

    for (int i = 0; i < addressBookPtr->contactCount; i++)
    {
        fprintf(fp, "%s,%s,%s\n",
                addressBookPtr->contacts[i].name,
                addressBookPtr->contacts[i].phone,
                addressBookPtr->contacts[i].email);
    }

    fclose(fp);
}

void load_from_csv(struct AddressBook *addressBookPtr)
{
    FILE *fp = fopen(CSV_FILE, "r");
    if (fp == NULL)
        return;

    addressBookPtr->contactCount = 0;
    addressBookPtr->ir_size = 0;

    char line[256];

    while (fgets(line, sizeof(line), fp) != NULL &&
           addressBookPtr->contactCount < 100)
    {
        line[strcspn(line, "\n")] = '\0';

        struct Contact c;
        char *token = strtok(line, ",");

        if (token == NULL) continue;
        strcpy(c.name, token);

        token = strtok(NULL, ",");
        if (token == NULL) continue;
        strcpy(c.phone, token);

        token = strtok(NULL, ",");
        if (token == NULL) continue;
        strcpy(c.email, token);

        addressBookPtr->contacts[addressBookPtr->contactCount] = c;
        addressBookPtr->index_record[addressBookPtr->ir_size] = addressBookPtr->contactCount;

        addressBookPtr->contactCount++;
        addressBookPtr->ir_size++;
    }

    fclose(fp);
}

void add_contact(struct AddressBook *addressBookPtr)
{
    struct Contact newContact;

    printf("Enter Name: ");
    scanf(" %[^\n]", newContact.name);

    while (1)
    {
        printf("Enter Mobile Number: ");
        scanf("%s", newContact.phone);

        if (validate_phone(newContact.phone))
            break;
        else
            printf("Invalid or duplicate phone number. Enter again.\n");
    }

    while (1)
    {
        printf("Enter Email: ");
        scanf("%s", newContact.email);

        if (validate_email(newContact.email))
            break;
        else
            printf("Invalid email. Enter again.\n");
    }

    addressBookPtr->index_record[addressBookPtr->ir_size] = addressBookPtr->contactCount;
    addressBookPtr->ir_size++;

    addressBookPtr->contacts[addressBookPtr->contactCount] = newContact;
    addressBookPtr->contactCount++;

    save_to_csv(addressBookPtr);
    printf("Contact added successfully\n");
}

void search_contact(struct AddressBook *addressBookPtr)
{
    int choice;
    char input[100];

    printf("Search by:\n");
    printf("1. Name\n");
    printf("2. Phone\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    printf("Enter value: ");
    scanf(" %[^\n]", input);

    for (int i = 0; i < addressBookPtr->contactCount; i++)
    {
        if ((choice == 1 && strcmp(addressBookPtr->contacts[i].name, input) == 0) ||
            (choice == 2 && strcmp(addressBookPtr->contacts[i].phone, input) == 0))
        {
            printf("\nContact Found:\n");
            printf("Name: %s\n", addressBookPtr->contacts[i].name);
            printf("Phone: %s\n", addressBookPtr->contacts[i].phone);
            printf("Email: %s\n", addressBookPtr->contacts[i].email);
            return;
        }
    }
    printf("Contact not found\n");
}

void list_contacts(struct AddressBook *addressBookPtr)
{
    if (addressBookPtr->contactCount == 0)
    {
        printf("No contacts available\n");
        return;
    }

    printf("\nContacts List:\n");

    for (int i = 0; i < addressBookPtr->contactCount; i++)
    {
        printf("%d. %s | %s | %s\n",
               i + 1,
               addressBookPtr->contacts[i].name,
               addressBookPtr->contacts[i].phone,
               addressBookPtr->contacts[i].email);
    }
}

void edit_contact(struct AddressBook *addressBookPtr)
{
    char name[50];
    int found = 0;

    printf("Enter name to edit: ");
    scanf(" %[^\n]", name);

    for (int i = 0; i < addressBookPtr->contactCount; i++)
    {
        if (strcmp(addressBookPtr->contacts[i].name, name) == 0)
        {
            found = 1;

            printf("Enter new name: ");
            scanf(" %[^\n]", addressBookPtr->contacts[i].name);

            while (1)
            {
                printf("Enter new phone: ");
                scanf("%s", addressBookPtr->contacts[i].phone);

                if (validate_phone(addressBookPtr->contacts[i].phone))
                    break;
                else
                    printf("Invalid or duplicate phone number. Enter again.\n");
            }

            while (1)
            {
                printf("Enter new email: ");
                scanf("%s", addressBookPtr->contacts[i].email);

                if (validate_email(addressBookPtr->contacts[i].email))
                    break;
                else
                    printf("Invalid email. Enter again.\n");
            }

            save_to_csv(addressBookPtr);
            printf("Contact updated successfully\n");
            return;
        }
    }

    if (!found)
        printf("Contact not found\n");
}

void delete_contact(struct AddressBook *addressBookPtr)
{
    char name[50];
    int found = 0;

    printf("Enter name to delete: ");
    scanf(" %[^\n]", name);

    for (int i = 0; i < addressBookPtr->contactCount; i++)
    {
        if (strcmp(addressBookPtr->contacts[i].name, name) == 0)
        {
            found = 1;

            for (int j = i; j < addressBookPtr->contactCount - 1; j++)
            {
                addressBookPtr->contacts[j] = addressBookPtr->contacts[j + 1];
                addressBookPtr->index_record[j] = addressBookPtr->index_record[j + 1];
            }

            addressBookPtr->contactCount--;
            addressBookPtr->ir_size--;

            save_to_csv(addressBookPtr);
            printf("Contact deleted successfully\n");
            return;
        }
    }

    if (!found)
        printf("Contact not found\n");
}

int validate_phone(char *phone)
{
    if (strlen(phone) != 10)
        return 0;

    if (phone[0] < '6' || phone[0] > '9')
        return 0;

    for (int i = 0; i < 10; i++)
    {
        if (!isdigit(phone[i]))
            return 0;
    }

    for (int i = 0; i < addressBook.contactCount; i++)
    {
        if (strcmp(addressBook.contacts[i].phone, phone) == 0)
            return 0;
    }

    return 1;
}

int validate_email(char *email)
{
    int at = 0, dot = 0;
    int len = strlen(email);

    for (int i = 0; i < len; i++)
    {
        if (email[i] == '@') at++;
        if (email[i] == '.') dot++;
    }

    if (at != 1)
        return 0;

    if (dot < 1)
        return 0;

    if (email[0] == '@' || email[len - 1] == '.')
        return 0;

    return 1;
}