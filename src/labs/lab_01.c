#include "../../include/core/platform.h"
#include "../../include/labs/lab_01.h"
#include <stdio.h>
#include <math.h>

static void task_student_info(void);
static void task_art(void);
static void task_free_fall(void);
static void task_apartment(void);
static void task_triangle_area(void);
static void task_kinetic_energy(void);
static void task_trip_fuel(void);

/* Entry point for Laboratory Work #1: Console input/output 
	and linear calculations */
void run_lab_01(void) {
	int choice = -1;
	do {
		console_clear();
		printf("ЛР №1: Консольный ввод/вывод и линейные расчёты:\n");
		printf("1. Задачи 1.1.1 - 1.1.3: Вывод информации о студенте\n");
		printf("2. Задача 1.1.4: Графика в консоли\n");
		printf("3. Задачи 1.2.1 - 1.2.2: Время свободного падения тела\n");
		printf("4. Задачи 1.2.3 - 1.2.4: Стоимость квартиры и срок накопления\n");
		printf("5. Задача 1.2.5: [Математика] Площадь треугольника (Герон)\n");
		printf("6. Задача 1.2.6: [Физика] Кинетическая энергия и тормозной путь\n");
		printf("7. Задача 1.2.7: [Экономика] Стоимость топлива на поездку\n");
		printf("0. Назад в главное меню\n");

		choice = input_int("Выбор задачи >>> ");

		switch (choice) {
		case 1:
			task_student_info();
			console_pause();
			break;
		case 2:
			task_art();
			console_pause();
			break;
		case 3:
			task_free_fall();
			console_pause();
			break;
		case 4:
			task_apartment();
			console_pause();
			break;
		case 5:
			task_triangle_area();
			console_pause();
			break;
		case 6:
			task_kinetic_energy();
			console_pause();
			break;
		case 7:
			task_trip_fuel();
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

/* Tasks 1.1.1 - 1.1.3: Formatted student info output 
	(forward & reverse order) */
static void task_student_info(void) {
	printf("\nЗадачи 1.1.1 - 1.1.3: Информация о студенте\n");
	printf("Прямой порядок:\n");
	printf("  ФИО: Замотин Александр Алексеевич\n");
	printf("  Группа: ПИбд-11 | Вариант: %d\n", STUDENT_VARIANT);
	printf("  Предмет: Основы алгоритмизации и программирования\n");
	printf("  Лабораторная работа №1\n");
	printf("Обратный порядок:\n");
	printf("  Лабораторная работа №1\n");
	printf("  Предмет: Основы алгоритмизации и программирования\n");
	printf("  Группа: ПИбд-11 | Вариант: %d\n", STUDENT_VARIANT);
	printf("  ФИО: Замотин Александр Алексеевич\n");
}

/* Task 1.1.4: Console art */
static void task_art(void) {
	printf("\nЗадача 1.1.4: Графика в консоли\n");
	printf("        /\\        \n");
	printf("       /  \\       \n");
	printf("  ____/    \\____  \n");
	printf("  \\            /  \n");
	printf("   \\  * C *   /   \n");
	printf("   /          \\   \n");
	printf("  /____    ____\\  \n");
	printf("       \\  /       \n");
	printf("        \\/        \n");
}

/* Tasks 1.2.1 - 1.2.2: Free fall time calculation */
static void task_free_fall(void) {
	const double g = 9.8;

	printf("\nЗадачи 1.2.1 - 1.2.2: Время свободного падения\n");
	double height = input_double("Введите высоту падения h (м): ");

	if (height < 0.0) {
		printf("Ошибка: высота не может быть отрицательной.\n");
		return;
	}

	double time = sqrt(2.0 * height / g);
	printf("Предмет падает с высоты %.2f м за %.3f с.\n", height, time);
}

/* Tasks 1.2.3 - 1.2.4: Apartment cost & savings duration */
static void task_apartment(void) {
	printf("\nЗадачи 1.2.3 - 1.2.4: Покупка квартиры\n");
	double area = input_double("Введите площадь квартиры (кв. м): ");
	double price_per_sqm = input_double("Введите стоимость 1 кв. м (руб.): ");
	double salary = input_double("Введите ежемесячную зарплату (руб.): ");

	if (area <= 0.0 || price_per_sqm <= 0.0 || salary <= 0.0) {
		printf("Ошибка: все значения должны быть положительными.\n");
		return;
	}

	double total_cost = area * price_per_sqm;
	double monthly_savings = salary * 0.5;
	double months = total_cost / monthly_savings;

	printf("Полная стоимость квартиры: %.2f руб.\n", total_cost);
	printf("Ежемесячные накопления (50%% зарплаты): %.2f руб.\n", 
		monthly_savings);
	printf("Срок накопления: %.1f мес. (%.1f лет)\n", months, months / 12.0);
}

/* Task 1.2.5: Calculate triangle area using Heron's formula */
static void task_triangle_area(void) {
	printf("\nЗадача 1.2.5 (Математика): "
		"Площадь треугольника по формуле Герона\n");
	double a = input_double("Сторона a: ");
	double b = input_double("Сторона b: ");
	double c = input_double("Сторона c: ");

	if (a <= 0.0 || b <= 0.0 || c <= 0.0 ||
		(a + b <= c) || (a + c <= b) || (b + c <= a)) {
		printf("Ошибка: треугольник с такими сторонами не существует.\n");
		return;
	}

	double p = (a + b + c) / 2.0;
	double area = sqrt(p * (p - a) * (p - b) * (p - c));
	printf("Полупериметр p = %.2f, площадь S = %.3f кв. ед.\n", p, area);
}

/* Task 1.2.6: Calculate vehicle kinetic energy and minimum braking distance */
static void task_kinetic_energy(void) {
	const double g = 9.8;

	printf("\nЗадача 1.2.6 (Физика): Кинетическая энергия и тормозной путь\n");
	double mass = input_double("Введите массу автомобиля (кг): ");
	double speed_kmh = input_double("Введите скорость (км/ч): ");
	double mu = input_double(
		"Введите коэффициент трения (например, 0.7 для сухого асфальта): ");

	if (mass <= 0.0 || speed_kmh <= 0.0 || mu <= 0.0) {
		printf("Ошибка: значения должны быть положительными.\n");
		return;
	}

	double speed_ms = speed_kmh / 3.6;
	double energy_kj = (mass * speed_ms * speed_ms) / 2000.0;
	double braking_dist = (speed_ms * speed_ms) / (2.0 * mu * g);

	printf("Скорость: %.2f м/с\n", speed_ms);
	printf("Кинетическая энергия: %.2f кДж\n", energy_kj);
	printf("Минимальный тормозной путь: %.2f м\n", braking_dist);
}

/* Task 1.2.7: Calculate total fuel required and trip cost */
static void task_trip_fuel(void) {
	printf("\nЗадача 1.2.7 (Экономика): Расчёт стоимости поездки на авто\n");
	double distance = input_double("Расстояние поездки (км): ");
	double consumption = input_double("Расход топлива на 100 км (л): ");
	double fuel_price = input_double("Цена 1 литра топлива (руб.): ");

	if (distance <= 0.0 || consumption <= 0.0 || fuel_price <= 0.0) {
		printf("Ошибка: значения должны быть положительными.\n");
		return;
	}

	double liters_needed = (distance / 100.0) * consumption;
	double total_price = liters_needed * fuel_price;

	printf("Потребуется топлива: %.2f л\n", liters_needed);
	printf("Итоговая стоимость поездки: %.2f руб.\n", total_price);
}
