#include "header.h"

int display_database(HashNode *HT) {
    printf("\n[Index]  [Word]     [File Count]  [File Name(s) -> Word Count]\n");
    printf("----------------------------------------------------------------\n");
    
    int empty = 1;
    for (int i = 0; i < 27; i++) {
        if (HT[i].link != NULL) {
            empty = 0;
            MainNode *m_temp = HT[i].link;
            while (m_temp != NULL) {
                printf("[%2d]     %-10s %-12d", i, m_temp->word, m_temp->word_count);
                SubNode *s_temp = m_temp->sub_link;
                while (s_temp != NULL) {
                    printf("  %s (%d)", s_temp->file_name, s_temp->file_count);
                    s_temp = s_temp->link;
                }
                printf("\n");
                m_temp = m_temp->link;
            }
        }
    }
    if (empty) {
        printf("Database is empty.\n");
    }
    return SUCCESS;
}