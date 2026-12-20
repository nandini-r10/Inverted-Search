
#include "header.h"

/* Validate all filenames received through command-line */
status validate_arguments(int argc, char *argv[],
                          struct ip_file **ip_file_head)
{
    int i;
    FILE *fp;
    char *extension;
    status result;

    /* Check whether valid arguments are provided */
    if (argc < 2 || argv == NULL || ip_file_head == NULL)
    {
        return FAILURE;
    }

    /* Start from argv[1], because argv[0] is program name */
    for (i = 1; i < argc; i++)
    {
        /* Find the last dot in the filename */
        extension = strrchr(argv[i], '.');

        /* Check whether file has .txt extension */
        if (extension == NULL ||
            strcmp(extension, ".txt") != 0)
        {
            printf("ERROR: %s is not a .txt file\n", argv[i]);
            continue;
        }

        /* Check maximum filename length */
        if (strlen(argv[i]) >= IP_FILENAME_SIZE)
        {
            printf("ERROR: Filename is too long: %s\n", argv[i]);
            continue;
        }

        /* Try opening the file in read mode */
        fp = fopen(argv[i], "r");

        /* Check whether file exists and can be opened */
        if (fp == NULL)
        {
            printf("ERROR: Cannot open file: %s\n", argv[i]);
            continue;
        }

        /* Close file after checking */
        fclose(fp);

        /* Insert validated filename into linked list */
        result = add_to_last_ip_files(argv[i], ip_file_head);

        /* Handle duplicate filename */
        if (result == DUPLICATE)
        {
            printf("ERROR: Duplicate file: %s\n", argv[i]);
        }

        /* Handle successful insertion */
        else if (result == SUCCESS)
        {
            printf("SUCCESS: %s added\n", argv[i]);
        }

        /* Handle memory allocation or insertion failure */
        else
        {
            printf("ERROR: Unable to add file: %s\n", argv[i]);
        }
    }

    /* Check whether at least one valid file was added */
    if (*ip_file_head == NULL)
    {
        return FAILURE;
    }

    return SUCCESS;
}
