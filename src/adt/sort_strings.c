#define _CRT_SECURE_NO_WARNINGS
#include "../../include/adt/sort_strings.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char ref_words[MAX_WORDS][MAX_LEN_WORD];
static char work_arr[MAX_WORDS][MAX_LEN_WORD];
static char temp_arr[MAX_WORDS][MAX_LEN_WORD];
static int word_count = 0;

/* Return 1 if ch is an ASCII or Windows-1251 Cyrillic letter, 0 otherwise */
static int is_alpha_custom(unsigned char ch) {
	if (isalpha(ch) || ch >= 192) {
		return 1;
	}
	return 0;
}

/* Consume a single non-letter character; returns 1 if skipped, 0 otherwise */
static int get_next_delim(FILE* fp) {
	int ch = getc(fp);
	if (ch == EOF) {
		return 0;
	}
	if (is_alpha_custom((unsigned char)ch)) {
		ungetc(ch, fp);
		return 0;
	}
	return 1;
}

/* Read contiguous letters into token; returns 1 if word read, 0 otherwise */
static int get_next_word(FILE* fp, char token[], int max_len) {
	int i = 0;
	int ch;
	while ((ch = getc(fp)) != EOF && i < max_len - 1) {
		if (!is_alpha_custom((unsigned char)ch)) {
			break;
		}
		token[i++] = (char)ch;
	}
	if (ch != EOF) {
		ungetc(ch, fp);
	}
	token[i] = '\0';
	return (i > 0);
}

/* Load words from file into ref_words; returns 1 on success, 0 on error */
int sort_load_words(const char* filename) {
	FILE* fin = fopen(filename, "rt");
	if (fin == NULL) {
		return 0;
	}

	word_count = 0;
	char token[MAX_LEN_WORD];

	while (!feof(fin)) {
		while (get_next_delim(fin)) {}
		if (get_next_word(fin, token, MAX_LEN_WORD)) {
			if (word_count < MAX_WORDS) {
				strcpy(ref_words[word_count], token);
				word_count++;
			}
			else {
				fclose(fin);
				return 0;
			}
		}
	}

	fclose(fin);
	return 1;
}

/* Return the number of loaded words */
int sort_get_word_count(void) {
	return word_count;
}

/* Copy original unsorted words from ref_words into work_arr */
void sort_reset_array(void) {
	for (int i = 0; i < word_count; i++) {
		strcpy(work_arr[i], ref_words[i]);
	}
}

/* Sort work_arr in ascending order using Selection Sort, O(N^2) */
void sort_selection(void) {
	for (int i = 0; i < word_count - 1; i++) {
		int min_idx = i;
		for (int j = i + 1; j < word_count; j++) {
			if (strcmp(work_arr[j], work_arr[min_idx]) < 0) {
				min_idx = j;
			}
		}
		if (i != min_idx) {
			char tmp[MAX_LEN_WORD];
			strcpy(tmp, work_arr[i]);
			strcpy(work_arr[i], work_arr[min_idx]);
			strcpy(work_arr[min_idx], tmp);
		}
	}
}

/* Sort work_arr in ascending order using Bubble Sort with early exit */
void sort_bubble(void) {
	for (int i = 0; i < word_count - 1; i++) {
		int swapped = 0;
		for (int j = word_count - 1; j > i; j--) {
			if (strcmp(work_arr[j - 1], work_arr[j]) > 0) {
				char tmp[MAX_LEN_WORD];
				strcpy(tmp, work_arr[j - 1]);
				strcpy(work_arr[j - 1], work_arr[j]);
				strcpy(work_arr[j], tmp);
				swapped = 1;
			}
		}
		if (!swapped) {
			break;
		}
	}
}

/* Sort work_arr in ascending order using Insertion Sort */
void sort_insert(void) {
	for (int pos = 1; pos < word_count; pos++) {
		char value[MAX_LEN_WORD];
		strcpy(value, work_arr[pos]);
		int i = pos;
		while (i > 0 && strcmp(value, work_arr[i - 1]) < 0) {
			strcpy(work_arr[i], work_arr[i - 1]);
			i--;
		}
		strcpy(work_arr[i], value);
	}
}

/* Recursively divide and merge sorted subarrays [left..right] */
static void merge_sort_rec(int left, int right) {
	if (left >= right) {
		return;
	}
	int mid = left + (right - left) / 2;
	merge_sort_rec(left, mid);
	merge_sort_rec(mid + 1, right);

	int i = left;
	int j = mid + 1;
	int k = left;

	while (i <= mid && j <= right) {
		if (strcmp(work_arr[i], work_arr[j]) <= 0) {
			strcpy(temp_arr[k++], work_arr[i++]);
		}
		else {
			strcpy(temp_arr[k++], work_arr[j++]);
		}
	}
	while (i <= mid) {
		strcpy(temp_arr[k++], work_arr[i++]);
	}
	while (j <= right) {
		strcpy(temp_arr[k++], work_arr[j++]);
	}
	for (int idx = left; idx <= right; idx++) {
		strcpy(work_arr[idx], temp_arr[idx]);
	}
}

/* Sort work_arr in ascending order using Merge Sort, O(N log N) */
void sort_merge(void) {
	if (word_count > 1) {
		merge_sort_rec(0, word_count - 1);
	}
}

/* Lexicographical string comparator for qsort */
static int cmp_strings(const void* a, const void* b) {
	return strcmp((const char*)a, (const char*)b);
}

/* Sort work_arr in ascending order using standard qsort, O(N log N) */
void sort_quick(void) {
	if (word_count > 1) {
		qsort(work_arr, (size_t)word_count, sizeof(work_arr[0]), cmp_strings);
	}
}

/* Return 1 if work_arr is sorted in ascending order, 0 otherwise */
int sort_is_sorted(void) {
	for (int i = 0; i < word_count - 1; i++) {
		if (strcmp(work_arr[i], work_arr[i + 1]) > 0) {
			return 0;
		}
	}
	return 1;
}
