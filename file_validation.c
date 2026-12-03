#include "header.h"

int insert_file_node(FileNode **head, char *filename)
{
    FileNode *new_node = malloc(sizeof(FileNode));
    if (new_node == NULL) return FAILURE;

    strcpy(new_node->file_name, filename);
    new_node->link = NULL;

    if (*head == NULL)
    {
        *head = new_node;
        return SUCCESS;
    }

    FileNode *temp = *head;
    while (temp->link != NULL)
    {
        if (strcmp(temp->file_name, filename) == 0)
        {
            free(new_node);
            return FAILURE; // Duplicate found
        }
        temp = temp->link;
    }

    if (strcmp(temp->file_name, filename) == 0)
    {
        free(new_node);
        return FAILURE;
    }

    temp->link = new_node;
    return SUCCESS;
}

int validate_args(int argc, char *argv[], FileNode **head)
{
    if (argc < 2)
    {
        printf("Error: Insufficient arguments.\n");
        return FAILURE;
    }

    int valid_files_count = 0;

    for (int i = 1; i < argc; i++)
    {
        char *ext = strrchr(argv[i], '.');
        if (ext == NULL || strcmp(ext, ".txt") != 0)
        {
            printf("INFO: File '%s' does not have a .txt extension. Ignoring.\n", argv[i]);
            continue;
        }

        FILE *fp = fopen(argv[i], "r");
        if (fp == NULL)
        {
            printf("INFO: File '%s' does not exist. Ignoring.\n", argv[i]);
            continue;
        }

        fseek(fp, 0, SEEK_END);
        if (ftell(fp) == 0)
        {
            printf("INFO: File '%s' is empty. Ignoring.\n", argv[i]);
            fclose(fp);
            continue;
        }
        fclose(fp);

        if (insert_file_node(head, argv[i]) == SUCCESS)
        {
            valid_files_count++;
        } 
        else
        {
            printf("INFO: File '%s' is a duplicate. Ignoring.\n", argv[i]);
        }
    }

    if (valid_files_count == 0)
    {
        return FAILURE;
    }

    return SUCCESS;
}