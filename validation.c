#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "main.h"

void validation(int argc, char *argv[], file_t **head)
{
    for (int i = 1; i < argc; i++)
    {
        char *ext = strrchr(argv[i], '.');
        if (!ext || strcmp(ext, ".txt") != 0)
        {
            printf("%s: Not a .txt file. Skipping.\n", argv[i]);
            continue;
        }

        FILE *fptr = fopen(argv[i], "r");
        if (!fptr)
        {
            printf("%s: File does not exist. Skipping.\n", argv[i]);
            continue;
        }

        fseek(fptr, 0, SEEK_END);
        if (ftell(fptr) == 0)
        {
            printf("%s: File is empty. Skipping.\n", argv[i]);
            fclose(fptr);
            continue;
        }
        fseek(fptr, 0, SEEK_SET);
        fclose(fptr);

        /* Check duplicates */
        file_t *temp = *head;
        int duplicate = 0;
        while (temp != NULL)
        {
            if (strcmp(temp->file_name, argv[i]) == 0)
            {
                duplicate = 1;
                break;
            }
            temp = temp->link;
        }

        if (duplicate)
        {
            printf("%s: Duplicate file. Skipping.\n", argv[i]);
            continue;
        }

        /* Add valid file to linked list */
        file_t *new_file = (file_t*)malloc(sizeof(file_t));
        strcpy(new_file->file_name, argv[i]);
        new_file->link = NULL;

        if (*head == NULL)
            *head = new_file;
        else
        {
            temp = *head;
            while (temp->link != NULL)
                temp = temp->link;
            temp->link = new_file;
        }
        printf("Successful: %s added to the list\n", argv[i]);  
    }
}
