#ifndef SORT_STRINGS_H
#define SORT_STRINGS_H

#define MAX_LEN_WORD 80
#define MAX_WORDS 20000

/* Load words from file into reference buffer; returns 1 on success, 0 fail */
int sort_load_words(const char* filename);
int sort_get_word_count(void);

/* Copy reference words into working array before each benchmark run */
void sort_reset_array(void);

/* Simple sorting algorithms O(N^2) */
void sort_selection(void);
void sort_bubble(void);
void sort_insert(void);

/* Fast sorting algorithms O(N log N) */
void sort_merge(void);
void sort_quick(void);

/* Return 1 if working array is sorted in ascending order, 0 otherwise */
int sort_is_sorted(void);

#endif // !SORT_STRINGS_H
