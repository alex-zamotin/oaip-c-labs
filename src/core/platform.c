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

/* Configure UTF-8 console encoding and seed random number generation */
void console_init(void) {
#ifdef _WIN32
	SetConsoleCP(CP_UTF8);
	SetConsoleOutputCP(CP_UTF8);
#else
	setlocale(LC_ALL, "C.UTF-8");
#endif
	srand((unsigned int)time(NULL));
}

/* Clear terminal screen */
void console_clear(void) {
#ifdef _WIN32
	system("cls");
#else
	system("clear");
#endif 
}

/* Flush input buffer and wait for the Enter key */
void console_pause(void) {
	int ch;
	while ((ch = getchar()) != '\n' && ch != EOF) {}

	printf("\nНажмите Enter, чтобы продолжить...");
	fflush(stdout);

#ifdef _WIN32
	// Enter key code in Windows console
	while (_getch() != '\r') {}
#else
	// Disable canonical mode and echo in Unix terminal
	system("stty -icanon -echo");
	while (getchar() != '\n') {}
	system("stty icanon echo");
#endif 

	printf("\n");
}

/* Read the integer safely, retrying on invalid characters */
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

/* Read the floating-point number safely, retrying on invalid characters */
double input_double(const char* prompt) {
	double value = 0.0;
	while (1) {
		printf("%s", prompt);
		if (scanf("%lf", &value) == 1) {
			return value;
		}
		printf("Ошибка: введите вещественное (дробное) число.\n");
		int ch;
		while ((ch = getchar()) != '\n' && ch != EOF) {}
	}
}
