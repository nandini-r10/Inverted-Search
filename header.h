
#ifndef HEADER_H
#define HEADER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* Total number of hash table indexes */
#define SIZE 27

/* Maximum word length including NULL character */
#define WORD_SIZE 25

/* Maximum filename length including NULL character */
#define FILENAME_SIZE 25

/* Maximum input filename length including NULL character */
#define IP_FILENAME_SIZE 26


/* Return status values */
typedef enum
{
    SUCCESS = 0,
    FAILURE = 1,
    DUPLICATE = 2,
    EMPTY = 3,
    NOT_FOUND = 4

} status;


/* Structure to store filename and word count */
struct subnode
{
    char filename[FILENAME_SIZE];

    int wordcount;

    /* Points to the next file node */
    struct subnode *link;
};


/* Structure to store each unique word */
struct mainnode
{
    char word[WORD_SIZE];

    /* Number of files containing this word */
    int filecount;

    /* Points to the next word node */
    struct mainnode *mainlink;

    /* Points to the list of files */
    struct subnode *sublink;
};


/* Structure to maintain input filenames */
struct ip_file
{
    char filename[IP_FILENAME_SIZE];

    /* Points to the next input file */
    struct ip_file *link;
};


/* Main database functions */
status create_database(struct mainnode *arr[],struct ip_file *ip_head);

status display_database(struct mainnode *arr[]);

status search_word(struct mainnode *arr[]);

status update_database(struct mainnode *arr[],struct ip_file **ip_head);

status save_database(struct mainnode *arr[]);

status display_help_menu(void);


/* Input file list functions */
status validate_arguments(int argc, char *argv[], struct ip_file **ip_file_head);

status add_to_last_ip_files(char *filename, struct ip_file **head);

status delete_file(struct ip_file **head, char *filename);


/* Database helper functions */
int increment_wordcount(struct mainnode *head, char *word, char *filename);

int insert_word(struct mainnode *arr[], char *word, char *filename);

int find_duplicate(struct mainnode *head, char *word);

int hash_function(char *word);


/* Memory cleanup functions */
void free_database(struct mainnode *arr[]);

void free_ip_list(struct ip_file **head);

#endif
