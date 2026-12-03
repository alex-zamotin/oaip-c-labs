#define _CRT_SECURE_NO_WARNINGS
#include "../../include/core/platform.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#ifdef _WIN32
	#define WIN32_LEAN_AND_MEAN
	#include <windows.h>
	#include <conio.h>
#else
	#include <locale.h>
#endif

/* Set console encoding to UTF-8 and initialize the random seed */
void console_init(void) {
#ifdef _WIN32
	SetConsoleCP(CP_UTF8);
	SetConsoleOutputCP(CP_UTF8);
#else
	setlocale(LC_ALL, "C.UTF-8");
#endif
	srand((unsigned int)time(NULL));
}

/* Clear the terminal screen using OS-specific commands */
void console_clear(void) {
#ifdef _WIN32
	system("cls");
#else
	system("clear");
#endif 
}

/* Block execution until the Enter key is pressed, ignoring other keys */
void console_pause(void) {
	printf("\nНажмите Enter, чтобы продолжить...");
	fflush(stdout);

#ifdef _WIN32
	while (_getch() != '\r') {}
#else
	// Disable line buffering and character echo in Unix terminal 
	system("stty -icanon -echo");
	while (getchar() != '\n') {}
	system("stty icanon echo");
#endif

	printf("\n");
}

/* Prompt for an integer until valid input */
int input_int(const char* prompt) {
	int value = 0;
	while (1) {
		printf("%s", prompt);
		if (scanf("%d", &value) == 1 && getchar() == '\n') {
			return value;
		}
		printf("Ошибка: введите целое число.\n");
		int ch;
		while ((ch = getchar()) != '\n' && ch != EOF) {}
	}
}

/* Prompt for a floating-point number until valid input */
double input_double(const char* prompt) {
	double value = 0.0;
	while (1) {
		printf("%s", prompt);
		if (scanf("%lf", &value) == 1 && getchar() == '\n') {
			return value;
		}
		printf("Ошибка: введите вещественное (дробное) число.\n");
		int ch;
		while ((ch = getchar()) != '\n' && ch != EOF) {}
	}
}
