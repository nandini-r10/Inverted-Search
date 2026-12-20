/*
    Name : NANDINI R
    Project Title: Inverted Search
    Register number: 26018_222
    Start date and End date : 11/12/2026 to 18/12/2026
    Discription :  The Display Database function is used to display the complete inverted search database in a structured format.
                    It traverses the hash table and linked lists to retrieve each word along with its index, file count, filename
                    and word count. It uses main and sub linked list pointers to access the stored information and displays the 
                    database in a tabular format.
*/


#include "header.h"

/* Free the complete database */
void free_database(struct mainnode *arr[])
{
    int i;

    struct mainnode *main_temp, *main_next;
    struct subnode *sub_temp, *sub_next;

    /* Traverse all 27 hash table indexes */
    for (i = 0; i < SIZE; i++)
    {
        main_temp = arr[i];

        /* Traverse the main linked list */
        while (main_temp != NULL)
        {
            /* Store the next main node before freeing */
            main_next = main_temp->mainlink;

            /* Get the first subnode */
            sub_temp = main_temp->sublink;

            /* Free all subnodes */
            while (sub_temp != NULL)
            {
                sub_next = sub_temp->link;

                free(sub_temp);

                sub_temp = sub_next;
            }

            /* Free the main node */
            free(main_temp);

            main_temp = main_next;
        }

        /* Reset the hash table index */
        arr[i] = NULL;
    }
}


int main(int argc, char *argv[])
{
    /* Head pointer for input filename linked list */
    struct ip_file *head = NULL;

    /* Initialize all 27 hash table indexes to NULL */
    struct mainnode *arr[SIZE] = {NULL};

    int choice = 0;

    /*
       last_operation:
       0 = No operation performed
       1 = Database created
       2 = Database updated
    */
    int last_operation = 0;


    /* Check whether input filenames are provided */
    if (argc < 2)
    {
        printf("ERROR: Please provide input text files.\n");
        return FAILURE;
    }


    /* Validate command-line arguments */
    if (validate_arguments(argc, argv, &head) != SUCCESS)
    {
        printf("ERROR: No valid input files provided.\n");

        free_ip_list(&head);

        return FAILURE;
    }


    /* Display validated input filenames */
    printf("\nValidated file list:\n");

    struct ip_file *temp = head;

    while (temp != NULL)
    {
        printf("%s\n", temp->filename);

        temp = temp->link;
    }


    /* Display menu until the user chooses Exit */
    do
    {
        printf("\n========== INVERTED SEARCH ==========\n");

        printf("1. Create Database\n");
        printf("2. Display Database\n");
        printf("3. Search Word\n");
        printf("4. Update Database\n");
        printf("5. Save Database\n");
        printf("6. Exit\n");

        printf("Enter your choice: ");


        /* Read user's choice */
        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input!\n");

            int ch;

            /* Clear invalid input from stdin */
            while ((ch = getchar()) != '\n' && ch != EOF)
            {
                ;
            }

            /* Handle end of input */
            if (ch == EOF)
            {
                break;
            }

            choice = 0;

            continue;
        }


        /* Perform operation according to user's choice */
        switch (choice)
        {
            case 1:

                /* Create database only when allowed */
                if (last_operation == 0 ||
                    last_operation == 2)
                {
                    if (create_database(arr, head) == SUCCESS)
                    {
                        last_operation = 1;
                    }
                }
                else
                {
                    printf("Create Database is not allowed now!\n");
                }

                break;


            case 2:

                /* Display complete database */
                display_database(arr);

                break;


            case 3:

                /* Search a particular word */
                search_word(arr);

                break;


            case 4:

                /* Update database only before creation */
                if (last_operation == 0)
                {
                    if (update_database(arr, &head) == SUCCESS)
                    {
                        last_operation = 2;
                    }
                }
                else
                {
                    printf("Update Database is not allowed now!\n");
                }

                break;


            case 5:

                /* Save database into a file */
                save_database(arr);

                break;


            case 6:

                /* Exit the program */
                printf("Exiting Inverted Search...\n");

                break;


            default:

                printf("Invalid choice! Enter 1 to 6.\n");

                break;
        }

    } while (choice != 6);


    /* Free all dynamically allocated database nodes */
    free_database(arr);

    /* Free input filename linked list */
    free_ip_list(&head);


    return SUCCESS;
}
