
#include "header.h"

/* Find hash index using the first character of the word */
int hash_function(char *word)
{
    /* Handle NULL or empty string */
    if (word == NULL || word[0] == '\0')
    {
        return 26;
    }

    /* Convert first character into lowercase */
    char ch = tolower((unsigned char)word[0]);

    /* Calculate index for alphabets a to z */
    if (ch >= 'a' && ch <= 'z')
    {
        return ch - 'a';
    }

    /* Index 26 is reserved for special characters */
    return 26;
}


/* Check whether a word already exists in a linked list */
int find_duplicate(struct mainnode *head, char *word)
{
    struct mainnode *temp = head;

    /* Traverse the linked list */
    while (temp != NULL)
    {
        /* Compare current word with given word */
        if (strcmp(temp->word, word) == 0)
        {
            return 1;
        }

        temp = temp->mainlink;
    }

    /* Word not found */
    return 0;
}


/* Insert a new word and its filename into the hash table */
int insert_word(struct mainnode *arr[], char *word, char *filename)
{
    int index;

    struct mainnode *new_main;
    struct mainnode *temp;

    struct subnode *new_sub;

    /* Validate input pointers */
    if (arr == NULL || word == NULL || filename == NULL)
    {
        return 0;
    }

    /* Check maximum string lengths */
    if (strlen(word) >= WORD_SIZE ||
        strlen(filename) >= FILENAME_SIZE)
    {
        return 0;
    }

    /* Calculate hash index */
    index = hash_function(word);

    /* Allocate memory for main node */
    new_main = malloc(sizeof(struct mainnode));

    if (new_main == NULL)
    {
        return 0;
    }

    /* Allocate memory for sub node */
    new_sub = malloc(sizeof(struct subnode));

    if (new_sub == NULL)
    {
        free(new_main);
        return 0;
    }

    /* Initialize main node */
    strcpy(new_main->word, word);

    new_main->filecount = 1;
    new_main->mainlink = NULL;
    new_main->sublink = new_sub;

    /* Initialize sub node */
    strcpy(new_sub->filename, filename);

    new_sub->wordcount = 1;
    new_sub->link = NULL;

    /* If hash index is empty */
    if (arr[index] == NULL)
    {
        arr[index] = new_main;
    }
    else
    {
        /* Traverse to the last main node */
        temp = arr[index];

        while (temp->mainlink != NULL)
        {
            temp = temp->mainlink;
        }

        /* Attach new main node at the end */
        temp->mainlink = new_main;
    }

    return 1;
}


/* Update word count or add a new filename */
int increment_wordcount(struct mainnode *head,
                        char *word, char *filename)
{
    struct mainnode *temp = head;

    struct subnode *sub;
    struct subnode *new_sub;

    /* Search for the word in main linked list */
    while (temp != NULL)
    {
        if (strcmp(temp->word, word) == 0)
        {
            /* Start traversing subnode list */
            sub = temp->sublink;

            while (sub != NULL)
            {
                /* Check whether filename already exists */
                if (strcmp(sub->filename, filename) == 0)
                {
                    /* Increase occurrence count */
                    sub->wordcount++;

                    return 1;
                }

                sub = sub->link;
            }

            /* Word exists but filename is new */
            new_sub = malloc(sizeof(struct subnode));

            if (new_sub == NULL)
            {
                return 0;
            }

            /* Initialize new subnode */
            strcpy(new_sub->filename, filename);

            new_sub->wordcount = 1;
            new_sub->link = NULL;

            /* Insert new subnode at the end */
            sub = temp->sublink;

            if (sub == NULL)
            {
                temp->sublink = new_sub;
            }
            else
            {
                while (sub->link != NULL)
                {
                    sub = sub->link;
                }

                sub->link = new_sub;
            }

            /* Increase number of files containing this word */
            temp->filecount++;

            return 1;
        }

        temp = temp->mainlink;
    }

    /* Word not found */
    return 0;
}
