#include "main.h"
int create_database(files *head, hash_t hash_table[])
{
    files *temp = head;
    int count = 0;
    while (temp != NULL)
    {
        FILE *fptr = fopen(temp->fileName, "r");
        if (fptr == NULL)
            return FAILURE;
        char word[100];
        while (fscanf(fptr, "%99s", word) == 1)
        {

            int index = (unsigned char)word[0] % 26;
            int found = 0;
            main_node *main = hash_table[index].link;
            main_node *prev = NULL;
            while (main != NULL)
            {
                if (strcmp(main->word, word) == 0)
                {
                    found = 1;
                    int flag = 0;
                    sub_node *sub = main->sub_link;
                    sub_node *prev1 = NULL;
                    while (sub != NULL)
                    {
                        if (strcmp(sub->file_name, temp->fileName) == 0)
                        {
                            sub->word_count++;
                            flag = 1;
                            break;
                        }
                        prev1 = sub;
                        sub = sub->link;
                    }
                    if (!flag)
                    {
                        sub_node *new = malloc(sizeof(sub_node));
                        if (new == NULL)
                        {
                            fclose(fptr);
                            return FAILURE;
                        }
                        new->file_name = malloc(strlen(temp->fileName) + 1);
                        if (new->file_name == NULL)
                        {
                            free(new);
                            fclose(fptr);
                            return FAILURE;
                        }
                        strcpy(new->file_name, temp->fileName);
                        new->word_count = 1;
                        new->link = NULL;
                        main->file_count++;
                        if (prev1 == NULL)
                            main->sub_link = new;
                        else
                            prev1->link = new;
                    }
                    break;
                }
                prev = main;
                main = main->main_link;
            }
            if (!found)
            {
                main_node *new = malloc(sizeof(main_node));
                if (new == NULL)
                {
                    fclose(fptr);
                    return FAILURE;
                }
                new->file_count = 1;
                new->word = malloc(strlen(word) + 1);
                if (new->word == NULL)
                {
                    free(new);
                    fclose(fptr);
                    return FAILURE;
                }
                strcpy(new->word, word);
                sub_node *new1 = malloc(sizeof(sub_node));
                if (new1 == NULL)
                {
                    free(new->word);
                    free(new);
                    fclose(fptr);
                    return FAILURE;
                }
                new1->file_name = malloc(strlen(temp->fileName) + 1);
                if (new1->file_name == NULL)
                {
                    free(new->word);
                    free(new);
                    free(new1);
                    fclose(fptr);
                    return FAILURE;
                }
                strcpy(new1->file_name, temp->fileName);
                new1->word_count = 1;
                new1->link = NULL;
                new->sub_link = new1;
                new->main_link = NULL;
                if (prev == NULL)
                    hash_table[index].link = new;
                else
                    prev->main_link = new;
                hash_table[index].word_count++;
            }
        }
        if (ferror(fptr))
        {
            fclose(fptr);
            return FAILURE;
        }
        fclose(fptr);
        count++;
        temp = temp->link;
    }
    if (count)
        return SUCCESS;
    else
        return FAILURE;
}

int display_database(hash_t *hash_table)
{
    for (int i = 0; i < 26; i++)
    {
        main_node *main = hash_table[i].link;

        // Skip empty indexes
        if (main == NULL)
            continue;

        printf("[%d]\n", i);

        while (main != NULL)
        {
            printf("    %-15s : %d : ",
                   main->word, main->file_count);

            sub_node *sub = main->sub_link;

            while (sub != NULL)
            {
                if (sub == main->sub_link)
                    printf("%s : %d\n", sub->file_name, sub->word_count);
                else
                    printf("\t\t\t  %s : %d\n",
                           sub->file_name, sub->word_count);

                sub = sub->link;
            }

            main = main->main_link;
        }
    }
    return SUCCESS;
}

int search_word(hash_t *hash_table, char *word)
{
    if (hash_table == NULL || word == NULL || word[0] == '\0')
        return FAILURE;

    int index = (unsigned char)word[0] % 26;

    main_node *main = hash_table[index].link;

    while (main != NULL)
    {
        if (strcmp(main->word, word) == 0)
        {
            printf("Word %s is present in %d file/s\n",
                   main->word, main->file_count);

            sub_node *sub = main->sub_link;

            while (sub != NULL)
            {
                printf("In file: %s %d time/s\n",
                       sub->file_name, sub->word_count);

                sub = sub->link;
            }

            return SUCCESS;
        }

        main = main->main_link;
    }

    return FAILURE;
}

int save_database(hash_t *hash_table, files *file_head)
{
    // 1. Open backup.txt in write mode
    char filename[100];
    printf("Enter backup file name with .txt extension:");
    scanf("%99s",filename);
    FILE *fptr=NULL;
    if(has_txt_extension(filename))
    {
    fptr = fopen(filename, "w");
    }
    else
    {
      fptr = fopen("backup.txt", "w");
    }
    // 2. Check whether fopen succeeded
    if (fptr == NULL)
        return FAILURE;
    for (int i = 0; i < 26; i++)
    {
        main_node *main = hash_table[i].link;

        // Skip empty indexes
        if (main == NULL)
            continue;

        fprintf(fptr, "#%d;%d\n", i, hash_table[i].word_count);

        while (main != NULL)
        {
            fprintf(fptr, "%s;%d;", main->word, main->file_count);

            sub_node *sub = main->sub_link;

            while (sub != NULL)
            {
                fprintf(fptr, "%s;%d;", sub->file_name, sub->word_count);
                sub = sub->link;
            }
            fprintf(fptr, "\n");
            main = main->main_link;
        }
        fprintf(fptr, "#\n");
    }

    int file_count = 0;
    files *temp = file_head;

    while (temp != NULL)
    {
        file_count++;
        temp = temp->link;
    }

    fprintf(fptr, "#FILES;%d\n", file_count);

    temp = file_head;

    while (temp != NULL)
    {
        fprintf(fptr, "%s\n", temp->fileName);
        temp = temp->link;
    }
    if (ferror(fptr))
    {
        fclose(fptr);
        return FAILURE;
    }
    return fclose(fptr) == 0 ? SUCCESS : FAILURE;
}

int update_database(hash_t *hash_table, files **file_head)
{
    char filename_bck[100];

    printf("Enter backup filename: ");
    if (scanf("%99s", filename_bck) != 1)
        return FAILURE;

    if (!has_txt_extension(filename_bck))
    {
        fprintf(stderr, "Invalid file name: %s\n", filename_bck);
        return FAILURE;
    }

    FILE *fptr = fopen(filename_bck, "r");

    if (fptr == NULL)
    {
        printf("Unable to open backup file\n");
        return FAILURE;
    }

    int ch;

    while ((ch = getc(fptr)) != EOF)
    {
        if (ch != '#')
        {
            fclose(fptr);
            return FAILURE;
        }

        ch = getc(fptr);

        // Check whether this is the filename section
        if (ch == 'F')
        {
            int file_count;

            if (fscanf(fptr, "ILES;%d", &file_count) != 1 ||
                file_count < 0)
            {
                fclose(fptr);
                return FAILURE;
            }

            if (getc(fptr) != '\n')
            {
                fclose(fptr);
                return FAILURE;
            }

            char filename[100];

            for (int i = 0; i < file_count; i++)
            {
                if (fscanf(fptr, "%99s", filename) != 1 ||
                    !has_txt_extension(filename))
                {
                    fclose(fptr);
                    return FAILURE;
                }

                // Use your existing file linked-list insertion logic
                files *new = malloc(sizeof(files));

                if (new == NULL)
                {
                    fclose(fptr);
                    return FAILURE;
                }

                new->fileName = malloc(strlen(filename) + 1);

                if (new->fileName == NULL)
                {
                    free(new);
                    fclose(fptr);
                    return FAILURE;
                }

                strcpy(new->fileName, filename);
                new->link = *file_head;
                *file_head = new;
            }

            // Check for unexpected content after the file list
            while ((ch = getc(fptr)) != EOF)
            {
                if (ch != '\n' && ch != '\r' &&
                    ch != ' ' && ch != '\t')
                {
                    fclose(fptr);
                    return FAILURE;
                }
            }

            fclose(fptr);
            return SUCCESS;
        }

        // Read bucket index
        int index = 0;
        int digit_count = 0;

        while (ch >= '0' && ch <= '9')
        {
            index = index * 10 + (ch - '0');
            digit_count++;
            ch = getc(fptr);
        }

        if (digit_count == 0 || index >= 26 || ch != ';')
        {
            fclose(fptr);
            return FAILURE;
        }

        // Read bucket word count
        int bucket_word_count = 0;
        int count_digits = 0;

        while ((ch = getc(fptr)) >= '0' && ch <= '9')
        {
            bucket_word_count = bucket_word_count * 10 + (ch - '0');
            count_digits++;
        }

        if (count_digits == 0 || ch != '\n')
        {
            fclose(fptr);
            return FAILURE;
        }

        char word[100];
        char filename[100];
        int file_count;
        int word_count;

        for (int i = 0; i < bucket_word_count; i++)
        {
            do
            {
                ch = getc(fptr);
            } while (ch == '\n' || ch == '\r');

            if (ch == EOF || ungetc(ch, fptr) == EOF)
            {
                fclose(fptr);
                return FAILURE;
            }

            if (fscanf(fptr, "%99[^;];", word) != 1 || word[0] == '\0')
            {
                fclose(fptr);
                return FAILURE;
            }

            ch = getc(fptr);
            if (ch != ';' && ungetc(ch, fptr) == EOF)
            {
                fclose(fptr);
                return FAILURE;
            }

            if (fscanf(fptr, "%d;", &file_count) != 1 ||
                file_count <= 0 ||
                (unsigned char)word[0] % 26 != index)
            {
                fclose(fptr);
                return FAILURE;
            }

            // Insert main node directly (database is initially empty)
            if (insert_main(&hash_table[index].link,
                            word, file_count) == FAILURE)
            {
                fclose(fptr);
                return FAILURE;
            }

            main_node *main = hash_table[index].link;
            hash_table[index].word_count++;

            // Insert the subnodes
            for (int j = 0; j < file_count; j++)
            {
                if (fscanf(fptr, "%99[^;];%d;", filename, &word_count) != 2 ||
                    filename[0] == '\0' || word_count <= 0)
                {
                    fclose(fptr);
                    return FAILURE;
                }

                if (insert_sub(&main->sub_link,
                               filename, word_count) == FAILURE)
                {
                    fclose(fptr);
                    return FAILURE;
                }
            }
        }

        // Consume newline after the final word record
        ch = getc(fptr);

        if (ch != '\n')
        {
            fclose(fptr);
            return FAILURE;
        }

        // Consume bucket separator
        if (getc(fptr) != '#' || getc(fptr) != '\n')
        {
            fclose(fptr);
            return FAILURE;
        }
    }

    fclose(fptr);
    return FAILURE;
}

int add_files(hash_t *hash_table, files **head)
{
    files *old_head = *head;

    // Get new filenames from user
    if (validateInput(head) == FAILURE)
        return FAILURE;

    files *temp = *head;

    // Find the last newly added node
    while (temp->link != old_head)
    {
        temp = temp->link;
    }

    // Temporarily disconnect old files
    temp->link = NULL;

    // Create database using only new files
    int status = create_database(*head, hash_table);

    // Reconnect old files
    temp->link = old_head;

    return status;
}