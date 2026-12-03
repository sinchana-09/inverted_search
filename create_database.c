#include "header.h"

int get_index(char ch) {
    ch = tolower(ch);
    if (ch >= 'a' && ch <= 'z') {
        return ch - 'a';
    }
    return 26;
}

int create_database(FileNode *head, HashNode *HT) {
    FileNode *file_temp = head;

    while (file_temp != NULL) {
        FILE *fp = fopen(file_temp->file_name, "r");
        if (fp == NULL) {
            file_temp = file_temp->link;
            continue;
        }

        char word[50];
        while (fscanf(fp, "%s", word) == 1) {
            int index = get_index(word[0]);

            MainNode *m_temp = HT[index].link;
            int word_found = 0;

            while (m_temp != NULL) {
                if (strcmp(m_temp->word, word) == 0) {
                    word_found = 1;
                    break;
                }
                m_temp = m_temp->link;
            }

            if (word_found) {
                SubNode *s_temp = m_temp->sub_link;
                SubNode *s_prev = NULL;
                int file_found = 0;

                while (s_temp != NULL) {
                    if (strcmp(s_temp->file_name, file_temp->file_name) == 0) {
                        file_found = 1;
                        break;
                    }
                    s_prev = s_temp;
                    s_temp = s_temp->link;
                }

                if (file_found) {
                    s_temp->file_count++;
                } else {
                    SubNode *new_sub = malloc(sizeof(SubNode));
                    if (!new_sub) return FAILURE;
                    strcpy(new_sub->file_name, file_temp->file_name);
                    new_sub->file_count = 1;
                    new_sub->link = NULL;

                    s_prev->link = new_sub;
                    m_temp->word_count++;
                }
            } else {
                MainNode *new_main = malloc(sizeof(MainNode));
                if (!new_main) return FAILURE;
                strcpy(new_main->word, word);
                new_main->word_count = 1;
                new_main->link = NULL;

                SubNode *new_sub = malloc(sizeof(SubNode));
                if (!new_sub) return FAILURE;
                strcpy(new_sub->file_name, file_temp->file_name);
                new_sub->file_count = 1;
                new_sub->link = NULL;

                new_main->sub_link = new_sub;

                if (HT[index].link == NULL) {
                    HT[index].link = new_main;
                } else {
                    m_temp = HT[index].link;
                    while (m_temp->link != NULL) {
                        m_temp = m_temp->link;
                    }
                    m_temp->link = new_main;
                }
            }
        }
        fclose(fp);
        file_temp = file_temp->link;
    }
    return SUCCESS;
}