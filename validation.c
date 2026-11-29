#include "main.h"
#include <ctype.h>

static int insert_first_f(files **head, const char *filename)
{
    files *new = malloc(sizeof(files));
    if (new == NULL)
        return FAILURE;

    new->fileName = malloc(strlen(filename) + 1);
    if (new->fileName == NULL)
    {
        free(new);
        return FAILURE;
    }

    strcpy(new->fileName, filename);

    new->link = *head;
    *head = new;

    return SUCCESS;
}

static int duplicate(const char *filename, files *head)
{
    files *temp = head;
    while (temp != NULL)
    {
        if (strcmp(temp->fileName, filename) == 0)
            return FOUND;

        temp = temp->link;
    }
    return NOT_FOUND;
}

int has_txt_extension(const char *filename)
{
    if (filename == NULL)
        return 0 ;

    size_t len = strlen(filename);
    if (len <= 4)
        return 0;
    return filename[len - 4] == '.' &&
           tolower((unsigned char)filename[len - 3]) == 't' &&
           tolower((unsigned char)filename[len - 2]) == 'x' &&
           tolower((unsigned char)filename[len - 1]) == 't';
}

int validateInput(files **head)
{
    if (head == NULL)
        return FAILURE;

    char input[1024];
    int valid_files = 0;

    printf("\nEnter file names separated by spaces: ");

    if (fgets(input, sizeof(input), stdin) == NULL)
        return FAILURE;

    if (strchr(input, '\n') == NULL && !feof(stdin))
    {
        int character;
        while ((character = getchar()) != '\n' && character != EOF)
            ;

        printf("File name list is too long\n");
        return FAILURE;
    }

    char *filename = strtok(input, " \t\r\n");
    while (filename != NULL)
    {
        if (strcmp(filename, "done") == 0)
            break;

        if (strlen(filename) >= 100)
        {
            printf("File name is too long: %s\n", filename);
            filename = strtok(NULL, " \t\r\n");
            continue;
        }

        if (!has_txt_extension(filename))
        {
            printf("Invalid file extension: %s\n", filename);
            filename = strtok(NULL, " \t\r\n");
            continue;
        }

        if (duplicate(filename, *head) == FOUND)
        {
            printf("Duplicate file: %s\n", filename);
            filename = strtok(NULL, " \t\r\n");
            continue;
        }

        FILE *fptr = fopen(filename, "r");

        if (fptr == NULL)
        {
            printf("Unable to open file: %s\n", filename);
            filename = strtok(NULL, " \t\r\n");
            continue;
        }

        int has_content = 0;
        int character;

        while ((character = fgetc(fptr)) != EOF)
        {
            if (!isspace((unsigned char)character))
            {
                has_content = 1;
                break;
            }
        }

        int read_error = ferror(fptr);
        fclose(fptr);

        if (read_error)
        {
            printf("Error reading file: %s\n", filename);
            filename = strtok(NULL, " \t\r\n");
            continue;
        }

        if (!has_content)
        {
            printf("File is empty: %s\n", filename);
            filename = strtok(NULL, " \t\r\n");
            continue;
        }

        if (insert_first_f(head, filename) == FAILURE)
        {
            printf("Memory allocation failed\n");
            return FAILURE;
        }

        printf("File added successfully: %s\n", filename);
        valid_files++;
        filename = strtok(NULL, " \t\r\n");
    }

    return valid_files > 0 ? SUCCESS : FAILURE;
}

int insert_main(main_node **head, char *word, int filecount)
{
    main_node *new = malloc(sizeof(main_node));

    if (new == NULL)
        return FAILURE;

    new->word = malloc(strlen(word) + 1);

    if (new->word == NULL)
    {
        free(new);
        return FAILURE;
    }

    strcpy(new->word, word);

    new->file_count = filecount;
    new->main_link = *head;
    new->sub_link = NULL;

    *head = new;

    return SUCCESS;
}

int insert_sub(sub_node **head, char *filename, int wordcount)
{
    sub_node *new = malloc(sizeof(sub_node));

    if (new == NULL)
        return FAILURE;

    new->file_name = malloc(strlen(filename) + 1);

    if (new->file_name == NULL)
    {
        free(new);
        return FAILURE;
    }

    strcpy(new->file_name, filename);

    new->word_count = wordcount;
    new->link = *head;

    *head = new;

    return SUCCESS;
}