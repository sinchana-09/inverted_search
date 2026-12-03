#include "header.h"

int update_database(HashNode *HT, char *filename) {
    // Static flag to track if update has already been performed in this run
    static int is_updated = 0;
    if (is_updated) {
        printf("INFO: Database already updated. Cannot update again in the same session.\n");
        return FAILURE;
    }

    // Check if hash table is already populated
    for (int i = 0; i < 27; i++) {
        if (HT[i].link != NULL) {
            printf("INFO: Database already exists. Cannot update over existing data.\n");
            return FAILURE;
        }
    }

    // Validation: Check .txt extension
    char *ext = strrchr(filename, '.');
    if (ext == NULL || strcmp(ext, ".txt") != 0) {
        printf("Error: File '%s' is not a valid .txt backup file.\n", filename);
        return FAILURE;
    }

    // Open file in "r" mode
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: Backup file '%s' does not exist.\n", filename);
        return FAILURE;
    }

    // Mark as updated so it blocks subsequent duplicate loads
    is_updated = 1;

    // Read file contents line by line and store into HT
    char line[256];
    while (fgets(line, sizeof(line), fp)) {
        line[strcspn(line, "\r\n")]='\0';
        if (line[0] == '#') {
            int index, word_count;
            char word[50];
            
            char *token = strtok(line + 1, ";");
            if (!token) continue;
            index = atoi(token);

            token = strtok(NULL, ";");
            if (!token) continue;
            strcpy(word, token);

            token = strtok(NULL, ";");
            if (!token) continue;
            word_count = atoi(token);

            MainNode *new_main = malloc(sizeof(MainNode));
            if (!new_main) {
                fclose(fp);
                return FAILURE;
            }
            strcpy(new_main->word, word);
            new_main->word_count = word_count;
            new_main->sub_link = NULL;
            new_main->link = NULL;

            SubNode *last_sub = NULL;
            for (int i = 0; i < word_count; i++) {
                char f_name[50];
                int f_count;

                token = strtok(NULL, ";");
                if (!token) break;
                strcpy(f_name, token);

                token = strtok(NULL, ";");
                if (!token) break;
                f_count = atoi(token);

                SubNode *new_sub = malloc(sizeof(SubNode));
                if (!new_sub) {
                    fclose(fp);
                    return FAILURE;
                }
                strcpy(new_sub->file_name, f_name);
                new_sub->file_count = f_count;
                new_sub->link = NULL;

                if (new_main->sub_link == NULL) {
                    new_main->sub_link = new_sub;
                } else {
                    last_sub->link = new_sub;
                }
                last_sub = new_sub;
            }

            // Insert into Hash Table
            if (HT[index].link == NULL) {
                HT[index].link = new_main;
            } else {
                MainNode *temp = HT[index].link;
                while (temp->link != NULL) {
                    temp = temp->link;
                }
                temp->link = new_main;
            }
        }
    }

    fclose(fp);
    printf("INFO: Database updated successfully.\n");
    return SUCCESS;
}