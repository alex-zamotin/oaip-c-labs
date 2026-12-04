#define _CRT_SECURE_NO_WARNINGS
#include "../../include/core/platform.h"
#include "../../include/labs/lab_13.h"
#include "../../include/adt/stack.h"
#include "../../include/adt/queue.h"
#include "../../include/adt/sort_strings.h"
#include <ctype.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
	#include <direct.h>
	#define MAKE_DIR(path) _mkdir(path)
#else
	#include <sys/stat.h>
	#define MAKE_DIR(path) mkdir((path), 0755)
#endif

static void task_brackets_stack(void);
static void task_command_queue(void);
static void task_stream_router(void);
static void task_sort_benchmark(void);
static void read_text_line(const char* prompt, char* buf, int max_len);

/* Entry point for Laboratory Work #13: ADTs and sorting benchmarks */
void run_lab_13(void) {
	int choice = -1;
	do {
		console_clear();
		printf("ЛР №13: Структуры данных (АТД) и сортировка массивов:\n");
		printf("1. Задача 13.1.1: Баланс скобок в выражении (АТД Стек)\n");
		printf("2. Задача 13.1.2: Буфер обработки команд (АТД Очередь)\n");
		printf("3. Задача 13.1.3*: Шлюз потока символов (Стек + Очередь)\n");
		printf("4. Задача 13.2: Бенчмарк сортировок строк по словарям\n");
		printf("0. Назад в главное меню\n");

		choice = input_int("Выбор задачи >>> ");

		switch (choice) {
		case 1:
			task_brackets_stack();
			console_pause();
			break;
		case 2:
			task_command_queue();
			console_pause();
			break;
		case 3:
			task_stream_router();
			console_pause();
			break;
		case 4:
			task_sort_benchmark();
			console_pause();
			break;
		case 0:
			break;
		default:
			printf("\nОшибка! Выберите один из предложенных пунктов меню.\n");
			console_pause();
			break;
		}
	} while (choice != 0);
}

/* Read a text line safely into buffer and discard overflow characters */
static void read_text_line(const char* prompt, char* buf, int max_len) {
	printf("%s", prompt);
	if (fgets(buf, max_len, stdin) != NULL) {
		size_t len = strlen(buf);
		if (len > 0 && buf[len - 1] == '\n') {
			buf[len - 1] = '\0';
		}
		else {
			int ch;
			while ((ch = getchar()) != '\n' && ch != EOF) {}
		}
	}
	else {
		buf[0] = '\0';
	}
}

/* Task 13.1.1: Validate bracket matching (), [], {} using Array Stack */
static void task_brackets_stack(void) {
	char expr[256];
	printf("\nЗадача 13.1.1: Проверка баланса скобок (), [], {}\n");
	read_text_line("Введите выражение (пример: {[a + b] * (c - d)}): ",
		expr, sizeof(expr));

	struct Stack* st = stack_create();
	int balanced = 1;

	for (int i = 0; expr[i] != '\0'; i++) {
		char c = expr[i];
		if (c == '(' || c == '[' || c == '{') {
			stack_push(st, c);
		}
		else if (c == ')' || c == ']' || c == '}') {
			if (stack_is_empty(st)) {
				balanced = 0;
				break;
			}
			char open = stack_pop(st);
			if ((c == ')' && open != '(') ||
				(c == ']' && open != '[') ||
				(c == '}' && open != '{')) {
				balanced = 0;
				break;
			}
		}
	}

	if (!stack_is_empty(st)) {
		balanced = 0;
	}
	stack_destroy(st);

	if (balanced) {
		printf("Результат: скобки расставлены КОРРЕКТНО.\n");
	}
	else {
		printf("Результат: ОШИБКА в расстановке скобок!\n");
	}
}

/* Task 13.1.2: Process command packet in FIFO order using List Queue */
static void task_command_queue(void) {
	char cmds[128];
	printf("\nЗадача 13.1.2: Очередь выполнения команд (FIFO)\n");
	read_text_line("Введите пакет команд (пример: R W E S Q): ",
		cmds, sizeof(cmds));

	struct Queue* q = queue_create();
	printf("Постановка в очередь (Enqueue): ");
	for (int i = 0; cmds[i] != '\0'; i++) {
		if (!isspace((unsigned char)cmds[i])) {
			queue_enqueue(q, cmds[i]);
			printf("[%c] ", cmds[i]);
		}
	}

	printf("\nВыполнение команд (Dequeue): ");
	while (!queue_is_empty(q)) {
		printf("[%c] ", queue_dequeue(q));
	}
	printf("\nВсе команды выполнены строго в порядке поступления.\n");
	queue_destroy(q);
}

/* Task 13.1.3*: Route letters to Queue (FIFO) and digits to Stack (LIFO) */
static void task_stream_router(void) {
	char stream[256];
	printf("\nЗадача 13.1.3*: Маршрутизатор потока (Стек + Очередь)\n");
	printf("Буквы сохраняют порядок (FIFO), цифры инвертируются (LIFO).\n");
	read_text_line("Введите смешанную строку (пример: a1b2c3d4): ",
		stream, sizeof(stream));

	struct Queue* letters_q = queue_create();
	struct Stack* digits_st = stack_create();

	for (int i = 0; stream[i] != '\0'; i++) {
		unsigned char ch = (unsigned char)stream[i];
		if (isalpha(ch)) {
			queue_enqueue(letters_q, (char)ch);
		}
		else if (isdigit(ch)) {
			stack_push(digits_st, (char)ch);
		}
	}

	printf("Итоговый пакет (буквы FIFO + цифры LIFO): ");
	while (!queue_is_empty(letters_q)) {
		printf("%c", queue_dequeue(letters_q));
	}
	while (!stack_is_empty(digits_st)) {
		printf("%c", stack_pop(digits_st));
	}
	printf("\n");

	queue_destroy(letters_q);
	stack_destroy(digits_st);
}

/* Measure average execution time per single sort run */
static double measure_sort(void (*sort_fn)(void), int iterations) {
	clock_t t_start = clock();
	for (int i = 0; i < iterations; i++) {
		sort_reset_array();
		sort_fn();
	}
	clock_t t_end = clock();
	if (!sort_is_sorted()) {
		return -1.0;
	}
	return ((double)(t_end - t_start) / CLOCKS_PER_SEC) / iterations;
}

/* Task 13.2: Benchmark sorting algorithms across dictionary files */
static void task_sort_benchmark(void) {
	const char* dicts[] = {
		"dict0.txt", "dict1.txt", "dict2.txt", "dict3.txt", "dict4.txt",
		"dict0a.txt", "dict1a.txt", "dict2a.txt", "dict3a.txt", "dict4a.txt",
		"dict0b.txt", "dict1b.txt", "dict2b.txt", "dict3b.txt", "dict4b.txt"
	};
	const int dict_count = (int)(sizeof(dicts) / sizeof(dicts[0]));

	printf("\nЗадача 13.2: Бенчмарк сортировок строк\n");
	printf("Ожидание словарей dict0..4[a/b].txt в %slab_13/\n\n", 
		DATA_INPUT_DIR);

	MAKE_DIR(DATA_OUTPUT_DIR "lab_13");
	FILE* report = fopen(DATA_OUTPUT_DIR "lab_13/benchmark.txt", "wt");

	printf("%-12s | %-6s | %-9s | %-9s | %-9s | %-9s | %-9s\n",
		"File", "Words", "Selection", "Bubble", "Insert", "Merge", "Quick");
	printf("----------------------------------------"
		"----------------------------------------\n");

	if (report != NULL) {
		fprintf(report, "%-12s | %-6s | %-9s | %-9s | %-9s | %-9s | %-9s\n",
			"File", "Words", "Selection", "Bubble", "Insert", "Merge", "Quick");
		fprintf(report, "----------------------------------------"
			"----------------------------------------\n");
	}

	MAKE_DIR(DATA_INPUT_DIR "lab_13");

	int found_any = 0;
	for (int d = 0; d < dict_count; d++) {
		char path[256];
		snprintf(path, sizeof(path), "%slab_13/%s", DATA_INPUT_DIR, dicts[d]);

		if (!sort_load_words(path)) {
			continue;
		}
		found_any = 1;
		int n = sort_get_word_count();

		// Average multiple runs for small dictionaries (< 500 words) 
		int iters_slow = (n < 500) ? 1000 : 1;
		int iters_fast = (n < 500) ? 10000 : 50;

		double t_sel = measure_sort(sort_selection, iters_slow);
		double t_bub = measure_sort(sort_bubble, iters_slow);
		double t_ins = measure_sort(sort_insert, iters_slow);
		double t_mrg = measure_sort(sort_merge, iters_fast);
		double t_qck = measure_sort(sort_quick, iters_fast);

		printf("%-12s | %-6d | %.7f | %.7f | %.7f | %.7f | %.7f\n",
			dicts[d], n, t_sel, t_bub, t_ins, t_mrg, t_qck);

		if (report != NULL) {
			fprintf(report,
				"%-12s | %-6d | %.7f | %.7f | %.7f | %.7f | %.7f\n",
				dicts[d], n, t_sel, t_bub, t_ins, t_mrg, t_qck);
		}
	}

	if (report != NULL) {
		fclose(report);
	}

	if (!found_any) {
		printf("Словари не найдены в %slab_13/!\n", DATA_INPUT_DIR);
	}
	else {
		printf("\nРезультаты сохранены в %slab_13/benchmark.txt\n",
			DATA_OUTPUT_DIR);
	}
}
