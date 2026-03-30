#include <stdio.h>
#include <stdlib.h>
#include "main.h"


int main(int argc, char *argv[])
{
    int option;
    file_t *head = NULL;
    hash_t arr[27];

    for (int i = 0; i < 27; i++)
    {
        arr[i].index = i;
        arr[i].link = NULL;
    }

    if (argc == 1)
    {
        printf("Error: pass some text file arguments.\n");
        return 1;
    }

    /* Call validation function*/
    validation(argc, argv, &head);

    //Menu loop
    char cont = 'y';

    while (cont == 'y' || cont == 'Y')
    {
        printf("\n---- Menu ----\n");
        printf("1. Create Database\n");
        printf("2. Display Database\n");
        printf("3. Search Database\n");
        printf("4. Save Database\n");
        printf("5. Update Database\n");
        printf("6. Exit\n");
        printf("Enter option: ");
        scanf("%d", &option);

        switch (option)
        {
            case 1: create_database(arr, head); break;
            case 2: display_database(arr); break;
            case 3: search_database(arr); break;
            case 4: save_database(arr); break;
            case 5: update_database(arr, &head); break;
            case 6: exit(0);
            default: printf("Invalid option.\n"); break;
        }

        printf("\nDo you want to continue (y/Y)? ");
        scanf(" %c", &cont);  
    }

    return 0;
}
