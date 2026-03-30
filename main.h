#ifndef MAIN_H
#define MAIN_H



/* Sub-node: stores file information for a word */
typedef struct sub_node
{
    char filename[30];
    int word_count;
    struct sub_node *link;
} sub_node;

/* Main-node: stores a word and linked list of files */
typedef struct main_node
{
    int file_count;
    char word[50];
    struct sub_node *sub_link;
    struct main_node *main_link;
} main_node;

/* Hash table node */
typedef struct table
{
    int index;
    main_node *link;
} hash_t;

/* Linked list of input files */
typedef struct file
{
    char file_name[50];
    struct file *link;
} file_t;



void create_database(hash_t *arr, file_t *head);
void display_database(hash_t *arr);
void search_database(hash_t *arr);
void save_database(hash_t *arr);
void update_database(hash_t *arr, file_t **head);

void validation(int argc, char *argv[], file_t **head);

#endif
