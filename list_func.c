
#include "header.h"

/*
   Function Name : add_to_last_ip_files
   Description   : Insert a filename at the end of the linked list.
   Return        : SUCCESS, FAILURE or DUPLICATE
*/

status add_to_last_ip_files(char *filename, struct ip_file **head)
{
    struct ip_file *newnode;
    struct ip_file *temp;

    /* Validate pointers */
    if (filename == NULL || head == NULL)
    {
        return FAILURE;
    }

    /* Check maximum filename length */
    if (strlen(filename) >= IP_FILENAME_SIZE)
    {
        return FAILURE;
    }

    /* Check whether filename already exists */
    temp = *head;

    while (temp != NULL)
    {
        if (strcmp(temp->filename, filename) == 0)
        {
            return DUPLICATE;
        }

        temp = temp->link;
    }

    /* Allocate memory for new node */
    newnode = malloc(sizeof(struct ip_file));

    if (newnode == NULL)
    {
        return FAILURE;
    }

    /* Store filename inside new node */
    strcpy(newnode->filename, filename);

    /* New node will be the last node */
    newnode->link = NULL;

    /* If linked list is empty */
    if (*head == NULL)
    {
        *head = newnode;
        return SUCCESS;
    }

    /* Traverse to the last node */
    temp = *head;

    while (temp->link != NULL)
    {
        temp = temp->link;
    }

    /* Connect last node to new node */
    temp->link = newnode;

    return SUCCESS;
}


/*
   Function Name : delete_file
   Description   : Delete a particular filename from linked list.
   Return        : SUCCESS, FAILURE or NOT_FOUND
*/

status delete_file(struct ip_file **head, char *filename)
{
    struct ip_file *temp;
    struct ip_file *prev;

    /* Validate pointers and check empty list */
    if (head == NULL || *head == NULL || filename == NULL)
    {
        return FAILURE;
    }

    temp = *head;
    prev = NULL;

    /* Search for the filename */
    while (temp != NULL)
    {
        if (strcmp(temp->filename, filename) == 0)
        {
            /* If first node needs to be deleted */
            if (prev == NULL)
            {
                *head = temp->link;
            }
            else
            {
                /* Connect previous node to next node */
                prev->link = temp->link;
            }

            /* Free deleted node */
            free(temp);

            return SUCCESS;
        }

        /* Move both pointers forward */
        prev = temp;
        temp = temp->link;
    }

    /* Filename was not found */
    return NOT_FOUND;
}


/*
   Function Name : free_ip_list
   Description   : Free the complete input filename linked list.
   Return        : void
*/

void free_ip_list(struct ip_file **head)
{
    struct ip_file *temp;

    /* Check pointer validity */
    if (head == NULL)
    {
        return;
    }

    /* Traverse until list becomes empty */
    while (*head != NULL)
    {
        /* Store current node */
        temp = *head;

        /* Move head to next node */
        *head = (*head)->link;

        /* Release current node memory */
        free(temp);
    }
}
