#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "main.h"


/*hash index based on first character */
int get_index(char *word)
{
    if (word[0] >= 'A' && word[0] <= 'Z')
        return word[0] % 65;
    else if (word[0] >= 'a' && word[0] <= 'z')
        return word[0] % 97;
    else
        return 26; // for integer
}

/* Find word in main_node list */
main_node* find_word(main_node *head, char *word)
{
    main_node *temp = head;
    while (temp != NULL)
    {
        if (strcmp(temp->word, word) == 0)
            return temp;
        temp = temp->main_link;
    }
    return NULL;
}

/* Find filename in sub_node list */
sub_node* find_filename(sub_node *head, char *filename)
{
    sub_node *temp = head;
    while (temp != NULL)
    {
        if (strcmp(temp->filename, filename) == 0)
            return temp;
        temp = temp->link;
    }
    return NULL;
}

/*Create Database*/
void create_database(hash_t *arr, file_t *head)
{
    file_t *file_iter = head;

    while (file_iter != NULL)
    {
        FILE *fptr = fopen(file_iter->file_name, "r");
        if (!fptr)
        {
            printf("Error opening file: %s\n", file_iter->file_name);
            file_iter = file_iter->link;
            continue;
        }

        char word[50];
        while (fscanf(fptr, "%49s", word) != EOF)
        {
            int index = get_index(word);

            if (arr[index].link == NULL)
            {
                main_node *mnode = (main_node*)malloc(sizeof(main_node));
                strcpy(mnode->word, word);
                mnode->file_count = 1;
                mnode->main_link = NULL;

                sub_node *snode = (sub_node*)malloc(sizeof(sub_node));
                strcpy(snode->filename, file_iter->file_name);
                snode->word_count = 1;
                snode->link = NULL;

                mnode->sub_link = snode;
                arr[index].link = mnode;
            }
            else
            {
                main_node *mnode = find_word(arr[index].link, word);
                if (mnode != NULL)
                {
                    sub_node *snode = find_filename(mnode->sub_link, file_iter->file_name);
                    if (snode != NULL)
                        snode->word_count++;
                    else
                    {
                        sub_node *new_snode = (sub_node*)malloc(sizeof(sub_node));
                        strcpy(new_snode->filename, file_iter->file_name);
                        new_snode->word_count = 1;
                        new_snode->link = NULL;

                        sub_node *last = mnode->sub_link;
                        while (last->link != NULL)
                            last = last->link;
                        last->link = new_snode;

                        mnode->file_count++;
                    }
                }
                else
                {
                    main_node *new_mnode = (main_node*)malloc(sizeof(main_node));
                    strcpy(new_mnode->word, word);
                    new_mnode->file_count = 1;
                    new_mnode->main_link = NULL;

                    sub_node *new_snode = (sub_node*)malloc(sizeof(sub_node));
                    strcpy(new_snode->filename, file_iter->file_name);
                    new_snode->word_count = 1;
                    new_snode->link = NULL;

                    new_mnode->sub_link = new_snode;

                    main_node *last = arr[index].link;
                    while (last->main_link != NULL)
                        last = last->main_link;
                    last->main_link = new_mnode;
                }
            }
        }

        fclose(fptr);
        printf("Successful: Creation of database for file %s\n", file_iter->file_name); 
        file_iter = file_iter->link;
    }
}

/*Display Database*/
void display_database(hash_t *arr)
{
    for (int i = 0; i < 27; i++)
    {
        if (arr[i].link != NULL)
        {
            main_node *mlink = arr[i].link;
            while (mlink != NULL)
            {
                printf("Word: %s found in %d file(s)\n", mlink->word, mlink->file_count);

                sub_node *slink = mlink->sub_link;
                while (slink != NULL)
                {
                    printf("    Filename: %s, Count: %d\n", slink->filename, slink->word_count);
                    slink = slink->link;
                }

                mlink = mlink->main_link;
            }
        }
    }
}

/*Search Database*/
void search_database(hash_t *arr)
{
    char word[50];
    printf("Enter word to search: ");
    scanf("%49s", word);

    int index = get_index(word);
    main_node *mlink = arr[index].link;
    int found = 0;

    while (mlink != NULL)
    {
        if (strcmp(mlink->word, word) == 0)
        {
            printf("Word '%s' found in %d file(s):\n", word, mlink->file_count);
            sub_node *slink = mlink->sub_link;
            while (slink != NULL)
            {
                printf("    Filename: %s, Count: %d\n", slink->filename, slink->word_count);
                slink = slink->link;
            }
            found = 1;
            break;
        }
        mlink = mlink->main_link;
    }

    if (!found)
        printf("Word '%s' not found in database.\n", word);
}

/*Save Database*/
void save_database(hash_t *arr)
{
    FILE *fptr = fopen("backup.txt", "w");
    if (!fptr)
    {
        printf("Error opening backup.txt for writing.\n");
        return;
    }

    for (int i = 0; i < 27; i++)
    {
        if (arr[i].link == NULL)
            continue;

        // Print hash index header
        fprintf(fptr, "#%d;\n", i);

        main_node *mlink = arr[i].link;
        while (mlink != NULL)
        {
            fprintf(fptr, "%s;%d;", mlink->word, mlink->file_count);

            sub_node *slink = mlink->sub_link;
            while (slink != NULL)
            {
                fprintf(fptr, "%s;%d;", slink->filename, slink->word_count);
                slink = slink->link;
            }

            fprintf(fptr, "#\n"); 
            mlink = mlink->main_link;
        }

        fprintf(fptr, "\n"); 
    }

    fclose(fptr);
    printf("Successfull: Database saved in backup.txt file\n");
}



/*Update Database*/
void update_database(hash_t *arr, file_t **head)
{
    char filename[50];
    printf("Enter filename to update: ");
    scanf("%49s", filename);

    FILE *fptr = fopen(filename, "r");
    if (!fptr)
    {
        printf("%s: File does not exist.\n", filename);
        return;
    }

    char *ext = strrchr(filename, '.');
    if (!ext || strcmp(ext, ".txt") != 0)
    {
        printf("%s: Not a .txt file.\n", filename);
        fclose(fptr);
        return;
    }

    fseek(fptr, 0, SEEK_END);
    if (ftell(fptr) == 0)
    {
        printf("%s: File is empty.\n", filename);
        fclose(fptr);
        return;
    }
    fseek(fptr, 0, SEEK_SET);

    file_t *temp = *head;
    while (temp != NULL)
    {
        if (strcmp(temp->file_name, filename) == 0)
        {
            printf("%s: Duplicate file. Cannot update.\n", filename);
            fclose(fptr);
            return;
        }
        temp = temp->link;
    }

    file_t *new_file = (file_t*)malloc(sizeof(file_t));
    strcpy(new_file->file_name, filename);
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

    printf("Successful: %s added to the list\n", filename); 

    /* Add words same as create_database logic */
    char word[50];
    while (fscanf(fptr, "%49s", word) != EOF)
    {
        int index = get_index(word);
        if (arr[index].link == NULL)
        {
            main_node *mnode = (main_node*)malloc(sizeof(main_node));
            strcpy(mnode->word, word);
            mnode->file_count = 1;
            mnode->main_link = NULL;

            sub_node *snode = (sub_node*)malloc(sizeof(sub_node));
            strcpy(snode->filename, filename);
            snode->word_count = 1;
            snode->link = NULL;

            mnode->sub_link = snode;
            arr[index].link = mnode;
        }
        else
        {
            main_node *mnode = find_word(arr[index].link, word);
            if (mnode != NULL)
            {
                sub_node *snode = find_filename(mnode->sub_link, filename);
                if (snode != NULL)
                    snode->word_count++;
                else
                {
                    sub_node *new_snode = (sub_node*)malloc(sizeof(sub_node));
                    strcpy(new_snode->filename, filename);
                    new_snode->word_count = 1;
                    new_snode->link = NULL;

                    sub_node *last = mnode->sub_link;
                    while (last->link != NULL)
                        last = last->link;
                    last->link = new_snode;

                    mnode->file_count++;
                }
            }
            else
            {
                main_node *new_mnode = (main_node*)malloc(sizeof(main_node));
                strcpy(new_mnode->word, word);
                new_mnode->file_count = 1;
                new_mnode->main_link = NULL;

                sub_node *new_snode = (sub_node*)malloc(sizeof(sub_node));
                strcpy(new_snode->filename, filename);
                new_snode->word_count = 1;
                new_snode->link = NULL;

                new_mnode->sub_link = new_snode;

                main_node *last = arr[index].link;
                while (last->main_link != NULL)
                    last = last->main_link;
                last->main_link = new_mnode;
            }
        }
    }

    fclose(fptr);
    printf("Successful: Creation of database for file %s\n", filename);

}
