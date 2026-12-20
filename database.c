#include "header.h"

/* Create database from all validated input files */
status create_database(struct mainnode *arr[], struct ip_file *ip_head)
{
    FILE *fp;

    char word[WORD_SIZE];
    char filename[IP_FILENAME_SIZE];

    int index;

    /* Check whether valid pointers are received */
    if (arr == NULL || ip_head == NULL)
    {
        return FAILURE;
    }

    /* Traverse the input filename linked list */
    while (ip_head != NULL)
    {
        strcpy(filename, ip_head->filename);

        /* Open current input file in read mode */
        fp = fopen(filename, "r");

        if (fp == NULL)
        {
            printf("Cannot open file: %s\n", filename);

            ip_head = ip_head->link;
            continue;
        }

        /* Read one word at a time from the file */
        while (fscanf(fp, "%24s", word) == 1)
        {
            /* Calculate hash index for current word */
            index = hash_function(word);

            /* Check whether word already exists */
            if (find_duplicate(arr[index], word))
            {
                /*
                   Word already exists.

                   Update its occurrence count if the
                   filename is already present.

                   Otherwise, add a new subnode.
                */
                if (!increment_wordcount(arr[index],
                                         word, filename))
                {
                    fclose(fp);
                    return FAILURE;
                }
            }
            else
            {
                /*
                   Word does not exist.

                   Create a new mainnode and subnode.
                */
                if (!insert_word(arr, word, filename))
                {
                    fclose(fp);
                    return FAILURE;
                }
            }
        }

        /* Close current input file */
        fclose(fp);

        /* Move to next input filename */
        ip_head = ip_head->link;
    }

    printf("Database created successfully!\n");

    return SUCCESS;
}


/* Display the complete inverted database */
status display_database(struct mainnode *arr[])
{
    int i;

    struct mainnode *main_temp;
    struct subnode *sub_temp;

    /* Validate hash table pointer */
    if (arr == NULL)
    {
        return FAILURE;
    }

    /* Print database column headings */
    printf("\n%-10s %-20s %-12s %-20s %-12s\n", "Index", "Word", "File Count", "Filename", "Word Count");

    /* Traverse all 27 hash table indexes */
    for (i = 0; i < SIZE; i++)
    {
        main_temp = arr[i];

        /* Traverse main linked list */
        while (main_temp != NULL)
        {
            /* Get first subnode */
            sub_temp = main_temp->sublink;

            /* Traverse file linked list */
            while (sub_temp != NULL)
            {
                printf("%-10d %-20s %-12d %-20s %-12d\n",
                       i,
                       main_temp->word,
                       main_temp->filecount,
                       sub_temp->filename,
                       sub_temp->wordcount);

                sub_temp = sub_temp->link;
            }

            /* Move to next word */
            main_temp = main_temp->mainlink;
        }
    }

    return SUCCESS;
}

/* 3. Search Word */

/* Search a word in the database */
status search_word(struct mainnode *arr[])
{
    char word[WORD_SIZE];

    int index;

    struct mainnode *main_temp;
    struct subnode *sub_temp;

    /* Check hash table pointer */
    if (arr == NULL)
    {
        return FAILURE;
    }

    printf("Enter the word to search: ");

    /* Read search word */
    if (scanf("%24s", word) != 1)
    {
        return FAILURE;
    }

    /* Calculate hash index */
    index = hash_function(word);

    /* Start searching from calculated index */
    main_temp = arr[index];

    while (main_temp != NULL)
    {
        /* Compare current word with search word */
        if (strcmp(main_temp->word, word) == 0)
        {
            printf("\nWord found: %s\n", main_temp->word);

            printf("File count: %d\n",
                   main_temp->filecount);

            /* Traverse file information */
            sub_temp = main_temp->sublink;

            while (sub_temp != NULL)
            {
                printf("Filename: %s | Word count: %d\n",
                       sub_temp->filename,
                       sub_temp->wordcount);

                sub_temp = sub_temp->link;
            }

            return SUCCESS;
        }

        /* Move to next word in the same bucket */
        main_temp = main_temp->mainlink;
    }

    printf("Word not found!\n");

    return NOT_FOUND;
}

/* 4. Save Database */

/* Save database into a backup file */
status save_database(struct mainnode *arr[])
{
    FILE *fp;

    char filename[IP_FILENAME_SIZE];
    char *extension;

    int i;

    struct mainnode *main_temp;
    struct subnode *sub_temp;

    if (arr == NULL)
    {
        return FAILURE;
    }

    printf("Enter the backup filename: ");

    if (scanf("%25s", filename) != 1)
    {
        return FAILURE;
    }

    /* Validate filename length */
    if (strlen(filename) >= IP_FILENAME_SIZE)
    {
        printf("Filename too long!\n");
        return FAILURE;
    }

    /* Check file extension */
    extension = strrchr(filename, '.');

    if (extension == NULL ||
        strcmp(extension, ".txt") != 0)
    {
        printf("Please enter a .txt filename!\n");
        return FAILURE;
    }

    /* Open backup file in write mode */
    fp = fopen(filename, "w");

    if (fp == NULL)
    {
        printf("Unable to create backup file!\n");
        return FAILURE;
    }

    /* Traverse all hash table indexes */
    for (i = 0; i < SIZE; i++)
    {
        main_temp = arr[i];

        while (main_temp != NULL)
        {
            /*
               Write hash index, word and file count.
               # marks the beginning of a record.
            */
            fprintf(fp, "#%d;%s;%d;", i, main_temp->word, main_temp->filecount);

            sub_temp = main_temp->sublink;

            /* Write all associated filenames and counts */
            while (sub_temp != NULL)
            {
                fprintf(fp, "%s;%d;", sub_temp->filename, sub_temp->wordcount);

                sub_temp = sub_temp->link;
            }

            /* # marks the end of a record */
            fprintf(fp, "#\n");

            main_temp = main_temp->mainlink;
        }
    }

    /* Close backup file */
    fclose(fp);

    printf("Database saved successfully!\n");

    return SUCCESS;
}


/* 5. Helper function */
/* Free subnodes of a mainnode */
static void free_subnodes(struct subnode *head)
{
    struct subnode *temp;

    while (head != NULL)
    {
        temp = head;
        head = head->link;
        free(temp);
    }
}

/* 6. Update Database */
/* Restore database from backup file */
status update_database(struct mainnode *arr[], struct ip_file **ip_head)
{
    FILE *fp;

    char backup[IP_FILENAME_SIZE];
    char word[WORD_SIZE];
    char filename[FILENAME_SIZE];

    char *extension;

    int index;
    int filecount;
    int wordcount;
    int i;
    int ch;

    struct mainnode *new_main;
    struct mainnode *main_temp;

    struct subnode *new_sub;
    struct subnode *sub_temp;

    if (arr == NULL || ip_head == NULL)
    {
        return FAILURE;
    }

    printf("Enter the backup filename: ");

    if (scanf("%25s", backup) != 1)
    {
        return FAILURE;
    }

    /* Validate backup filename length */
    if (strlen(backup) >= IP_FILENAME_SIZE)
    {
        printf("Filename too long!\n");
        return FAILURE;
    }

    /* Check backup file extension */
    extension = strrchr(backup, '.');

    if (extension == NULL ||
        strcmp(extension, ".txt") != 0)
    {
        printf("Invalid backup file extension!\n");
        return FAILURE;
    }

    /* Open backup file in read mode */
    fp = fopen(backup, "r");

    if (fp == NULL)
    {
        printf("Unable to open backup file!\n");
        return FAILURE;
    }

    /* Check whether backup file is empty */
    fseek(fp, 0, SEEK_END);

    if (ftell(fp) == 0)
    {
        printf("Backup file is empty!\n");
        fclose(fp);
        return EMPTY;
    }

    /* Move file pointer back to beginning */
    rewind(fp);

    while (1)
    {
        /* Skip whitespace characters */
        do
        {
            ch = fgetc(fp);

        } while (ch != EOF &&
                 isspace((unsigned char)ch));

        /* Stop when end of file is reached */
        if (ch == EOF)
        {
            break;
        }

        /* Every record must start with # */
        if (ch != '#')
        {
            printf("Invalid backup file format!\n");
            fclose(fp);
            return FAILURE;
        }

        /*
           Read:
           hash index ; word ; file count ;
        */
        if (fscanf(fp, "%d;%24[^;];%d;", &index, word, &filecount) != 3)
        {
            printf("Invalid backup record!\n");
            fclose(fp);
            return FAILURE;
        }

        /* Validate index and file count */
        if (index < 0 || index >= SIZE ||
            filecount <= 0 ||
            hash_function(word) != index)
        {
            printf("Invalid index or file count!\n");
            fclose(fp);
            return FAILURE;
        }

        /* Check whether word already exists */
        if (find_duplicate(arr[index], word))
        {
            printf("Duplicate word in backup: %s\n", word);
            fclose(fp);
            return FAILURE;
        }

        /* Allocate memory for main node */
        new_main = malloc(sizeof(struct mainnode));

        if (new_main == NULL)
        {
            fclose(fp);
            return FAILURE;
        }

        /* Initialize main node */
        strcpy(new_main->word, word);

        new_main->filecount = filecount;
        new_main->mainlink = NULL;
        new_main->sublink = NULL;

        /* Read all subnode records */
        for (i = 0; i < filecount; i++)
        {
            /*
               Read:
               filename ; word count ;
            */
            if (fscanf(fp, "%24[^;];%d;",
                       filename, &wordcount) != 2)
            {
                printf("Invalid subnode record!\n");

                free_subnodes(new_main->sublink);
                free(new_main);

                fclose(fp);
                return FAILURE;
            }

            /* Validate word count */
            if (wordcount <= 0)
            {
                printf("Invalid word count!\n");

                free_subnodes(new_main->sublink);
                free(new_main);

                fclose(fp);
                return FAILURE;
            }

            /* Allocate memory for subnode */
            new_sub = malloc(sizeof(struct subnode));

            if (new_sub == NULL)
            {
                free_subnodes(new_main->sublink);
                free(new_main);

                fclose(fp);
                return FAILURE;
            }

            /* Initialize subnode */
            strcpy(new_sub->filename, filename);

            new_sub->wordcount = wordcount;
            new_sub->link = NULL;

            /* Insert subnode into subnode linked list */
            if (new_main->sublink == NULL)
            {
                new_main->sublink = new_sub;
            }
            else
            {
                sub_temp = new_main->sublink;

                while (sub_temp->link != NULL)
                {
                    sub_temp = sub_temp->link;
                }

                sub_temp->link = new_sub;
            }

            /* Remove restored filename from input list */
            delete_file(ip_head, filename);
        }

        /* Check closing # of the current record */
        ch = fgetc(fp);

        if (ch != '#')
        {
            printf("Invalid closing symbol!\n");

            free_subnodes(new_main->sublink);
            free(new_main);

            fclose(fp);
            return FAILURE;
        }

        /* Insert restored mainnode into hash table */
        if (arr[index] == NULL)
        {
            arr[index] = new_main;
        }
        else
        {
            main_temp = arr[index];

            while (main_temp->mainlink != NULL)
            {
                main_temp = main_temp->mainlink;
            }

            main_temp->mainlink = new_main;
        }
    }

    fclose(fp);

    printf("Database updated successfully!\n");

    return SUCCESS;
}

/* 7. Display Help Menu */
status display_help_menu(void)
{
    printf("\n========== HELP MENU ==========\n");

    printf("1. Create Database\n");
    printf("2. Display Database\n");
    printf("3. Search Word\n");
    printf("4. Update Database\n");
    printf("5. Save Database\n");
    printf("6. Exit\n");

    printf("===============================\n");

    return SUCCESS;
}
