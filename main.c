#include "header.h"

int main(int argc, char *argv[])
{
    // 1. CLA Validation
    FileNode *f_head = NULL;
    if (validate_args(argc, argv, &f_head) == FAILURE)
    {
        printf("INFO: Command Line Argument Validation Failed.\n");
        printf("Usage: ./a.out <file1.txt> <file2.txt> ...\n");
        return 1;
    }

    // Initialize Hash Table (27 indices: 0-25 for a-z, 26 for non-alphabet)
    HashNode HT[27];
    for (int i = 0; i < 27; i++)
    {
        HT[i].index = i;
        HT[i].link = NULL;
    }

    int choice;
    char word[50];
    char filename[50];
    int db_created = 0;

    // 2. Display Menu & Handle User Input
    while (1)
    {
        printf("\n------------------ INVERTED SEARCH MENU ------------------\n");
        printf("1. Create Database\n");
        printf("2. Display Database\n");
        printf("3. Search Database\n");
        printf("4. Save Database\n");
        printf("5. Update Database\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");
        
        if (scanf("%d", &choice) != 1)
        {
            printf("Invalid input. Exiting.\n");
            break;
        }

        switch (choice) {
            case 1:
                if (db_created)
                {
                    printf("INFO: Database already created.\n");
                } 
                else
                {
                    if (create_database(f_head, HT) == SUCCESS)
                    {
                        printf("INFO: Database created successfully.\n");
                        db_created = 1;
                    }
                    else
                    {
                        printf("INFO: Failed to create database.\n");
                    }
                }
                break;

            case 2:
                display_database(HT);
                break;

            case 3:
                printf("Enter the word to search: ");
                scanf("%s", word);
                search_database(HT, word);
                break;

            case 4:
                printf("Enter output backup filename (e.g., backup.txt): ");
                scanf("%s", filename);
                save_database(HT, filename);
                break;

            case 5:
                printf("Enter database file to update from (e.g., backup.txt): ");
                scanf("%s", filename);
                if (update_database(HT, filename) == SUCCESS)
                {
                    printf("INFO: Database updated successfully.\n");
                    db_created = 1;
                } 
                else
                {
                    printf("INFO: Update failed.\n");
                }
                break;

            case 6:
                printf("Exiting program. Thank you!\n");
                return 0;

            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}