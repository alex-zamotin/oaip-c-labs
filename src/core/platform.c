#define _CRT_SECURE_NO_WARNINGS
#include "../../include/core/platform.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#ifdef _WIN32
	#define WIN32_LEAN_AND_MEAN
	#include <windows.h>
#else
	#include <locale.h>
#endif

void console_init(void) {
#ifdef _WIN32
	SetConsoleCP(CP_UTF8);
	SetConsoleOutputCP(CP_UTF8);
#else
	setlocale(LC_ALL, "C.UTF-8");
#endif
	srand((unsigned int)time(NULL));
}

void console_clear(void) {
#ifdef _WIN32
	system("cls");
#else
	system("clear");
#endif 
}

void console_pause(void) {
	printf("\nНажмите Enter, чтобы продолжить...");
	int ch;
	while ((ch = getchar()) != '\n' && ch != EOF) {}
	getchar();
}

int input_int(const char* prompt) {
	int value = 0;
	while (1) {
		printf("%s", prompt);
		if (scanf("%d", &value) == 1) {
			return value;
		}
		printf("Ошибка: введите целое число.\n");
		int ch;
		while ((ch = getchar()) != '\n' && ch != EOF) {}
	}
}
