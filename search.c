#include "header.h"

int search_database(HashNode *HT, char *word) {
    int index = get_index(word[0]);
    MainNode *m_temp = HT[index].link;

    while (m_temp != NULL) {
        if (strcmp(m_temp->word, word) == 0) {
            printf("\nSUCCESS: Word '%s' found in database!\n", word);
            printf("Total Files present in: %d\n", m_temp->word_count);
            SubNode *s_temp = m_temp->sub_link;
            while (s_temp != NULL) {
                printf(" - File: %s | Frequency: %d\n", s_temp->file_name, s_temp->file_count);
                s_temp = s_temp->link;
            }
            return SUCCESS;
        }
        m_temp = m_temp->link;
    }

    printf("\nINFO: Word '%s' not found in database.\n", word);
    return DATA_NOT_FOUND;
}