#include "main.h"

int main(void)
{
    files *file_head = NULL;
    hash_t database[26];

    for (int i = 0; i < 26; i++)
    {
        database[i].index = i;
        database[i].word_count = 0;
        database[i].link = NULL;
    }

    int choice;
    char ch;
    int database_created = 0;
    int update_done = 0;

    do
    {
        printf("\nSelect your choice among following options:\n");
        printf("1. Create DATABASE\n");
        printf("2. Display Database\n");
        printf("3. Update DATABASE\n");
        printf("4. Search\n");
        printf("5. Save Database\n");
        printf("6. Add Files\n");
        printf("7. Exit\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input\n");
            return FAILURE;
        }

        int input_char;
        while ((input_char = getchar()) != '\n' && input_char != EOF)
            ;

        switch (choice)
        {
            case 1:
                if (database_created)
                {
                    printf("Database already created or restored.\n");
                    break;
                }

                if (validateInput(&file_head) == SUCCESS &&
                    create_database(file_head, database) == SUCCESS)
                {
                    database_created = 1;
                    printf("Successful: Creation of DATABASE\n");
                }
                else
                    printf("Database creation failed\n");

                break;

            case 2:
                if (database_created)
                    display_database(database);
                else
                    printf("Create or update the database first.\n");

                break;

            case 3:
                if (database_created || update_done)
                {
                    printf("Update is allowed only once and before database creation.\n");
                    break;
                }

                if (update_database(database, &file_head) == SUCCESS)
                {
                    database_created = 1;
                    update_done = 1;
                    printf("Database updated successfully\n");
                }
                else
                    printf("Database update failed\n");

                break;

            case 4:
                if (!database_created)
                {
                    printf("Create or update the database first.\n");
                    break;
                }

                {
                    char word[100];

                    printf("Enter the word you want to search: ");
                    scanf("%99s", word);

                    if (search_word(database, word) == FAILURE)
                        printf("Word not found\n");
                }

                break;

            case 5:
                if (!database_created)
                    printf("Create or update the database first.\n");
                else if (save_database(database, file_head) == SUCCESS)
                    printf("Database is saved\n");
                else
                    printf("Database save failed\n");

                break;

            case 6:
                if (!database_created)
                {
                    printf("Create or update the database first.\n");
                    break;
                }

                if (add_files(database, &file_head) == SUCCESS)
                    printf("Files added successfully\n");
                else
                    printf("No new valid files added\n");

                break;

            case 7:
                printf("Exiting Successfull\n");
                ch = 'n';
                break;

            default:
                printf("Invalid choice\n");
        }

    } while (choice!=7);

    return SUCCESS;
}