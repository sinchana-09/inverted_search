#ifndef HEADER_H
#define HEADER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define SUCCESS 0
#define FAILURE -1
#define DATA_NOT_FOUND -2
#define FILE_EMPTY -3

// Structure for file list (Single Linked List to store valid filenames)
typedef struct file_node
{
    char file_name[50];
    struct file_node *link;
} FileNode;

// Structure for sub-node (stores file name and word frequency in that file)
typedef struct sub_node
{
    int file_count;
    char file_name[50];
    struct sub_node *link;
} SubNode;

// Structure for main node (stores the word, total file count, and pointer to sub-node list)
typedef struct main_node
{
    int word_count;
    char word[50];
    SubNode *sub_link;
    struct main_node *link;
} MainNode;

// Structure for Hash Table
typedef struct hash_table
{
    int index;
    MainNode *link;
} HashNode;

// Function Declarations
int validate_args(int argc, char *argv[], FileNode **head);
int insert_file_node(FileNode **head, char *filename);
int create_database(FileNode *head, HashNode *HT);
int display_database(HashNode *HT);
int search_database(HashNode *HT, char *word);
int save_database(HashNode *HT, char *filename);
int update_database(HashNode *HT, char *filename);
int get_index(char ch);

#endif