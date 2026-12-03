#include "header.h"

int save_database(HashNode *HT, char *filename) {
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("Error opening file for saving.\n");
        return FAILURE;
    }

    for (int i = 0; i < 27; i++) {
        MainNode *m_temp = HT[i].link;
        while (m_temp != NULL) {
            fprintf(fp, "#%d;%s;%d;", i, m_temp->word, m_temp->word_count);
            SubNode *s_temp = m_temp->sub_link;
            while (s_temp != NULL) {
                fprintf(fp, "%s;%d;", s_temp->file_name, s_temp->file_count);
                s_temp = s_temp->link;
            }
            fprintf(fp, "#\n");
            m_temp = m_temp->link;
        }
    }

    fclose(fp);
    printf("INFO: Database successfully saved to %s\n", filename);
    return SUCCESS;
}