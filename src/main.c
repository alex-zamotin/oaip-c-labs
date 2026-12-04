#include "../include/core/platform.h"
#include "../include/labs/lab_01.h"
#include "../include/labs/lab_13.h"
#include <stdio.h>

/* Main entry point and top-level menu for console laboratory works */
int main(void) {
	console_init();

	int choice = -1;
	do {
		console_clear();
		printf("ОАиП (C + WinAPI) - Сборник лабораторных работ (Вариант %d):\n", 
			STUDENT_VARIANT);
		printf("1. ЛР №1: Консольный ввод/вывод и линейные расчёты\n");
		printf("13. ЛР №13: Структуры данных (АТД) и сортировка массивов\n");
		printf("0. Выход из программы\n");
		
		choice = input_int("Выбор операции >>> ");

		switch (choice) {
		case 1:
			run_lab_01();
			break;
		case 13:
			run_lab_13();
			break;
		case 0:
			printf("\nВыход из программы.\n");
			break;
		default:
			printf("\nОшибка! Выберите один из предложенных пунктов меню.\n");
			console_pause();
			break;
		}
	} while (choice != 0);
	
	return 0;
}
