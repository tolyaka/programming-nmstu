#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <windows.h>
#include <string.h>

struct Date {
	unsigned char day;
	unsigned char month;
	unsigned short year;
	bool CheckDate() {
		unsigned char daysInMonths[12] = { 31,28,31,30,31,30,31,31,30,31,30,31 };
		if (day < 1 || month < 1 || year < 1900 || month > 12 || year > 2026)
			return false;
		if (year % 400 == 0 || (year % 4 == 0 && year % 100 != 0))
			daysInMonths[1] = 29;
		return day <= daysInMonths[month - 1];
	}
	long DateToNumber() { // дата в виде числа ггггммдд
		return year * 10000L + month * 100 + day;
	}
};

struct Profile {
	char lastName[21];
	char firstName[21];
	Date birth;
	unsigned char marks[5];
};

// заголовок таблицы
void PrintHeader(char exams[][21], int examsCount) {
	printf("\n%-21s%-21s%-17s", "Фамилия", "Имя", "Дата рождения");
	for (int k = 0; k < examsCount; k++)
		printf("%-21s", exams[k]);
}

// строка таблицы
void PrintRow(Profile& s, int examsCount) {
	printf("\n%-21s%-21s%02hhu.%02hhu.%-11hu", s.lastName, s.firstName,
		s.birth.day, s.birth.month, s.birth.year);
	for (int k = 0; k < examsCount; k++)
		printf("%-21hhu", s.marks[k]);
}

//вариант 4: вывести профили с "неуд." по физике
void Variant4(Profile students[], int n, int physNum) {
	bool found = false;

	if (physNum == -1) {
		printf("\n\nНет экзамена по физике\n");
		return;
	}

	for (int i = 0; i < n; i++)
		if (students[i].marks[physNum] == 2) {
			if (!found) {
				printf("\n\nВариант 4. Студенты с оценкой \"Неудовлетворительно\" по физике\n%-21s%-21s%-17s\n",
					"Фамилия", "Имя", "Дата рождения");
				found = true;
			}
			printf("%-21s%-21s%02hhu.%02hhu.%-11hu\n", students[i].lastName, students[i].firstName,
				students[i].birth.day, students[i].birth.month, students[i].birth.year);
		}

	if (!found)
		printf("\n\nНет студентов с оценкой \"Неудовлетворительно\" по физике\n");
}

//вариант 16: сортировка по дате рождения
void Variant16(Profile students[], int n, char exams[][21], int examsCount) {
	for (int i = 0; i < n - 1; i++)
		for (int j = 0; j < n - 1 - i; j++)
			if (students[j].birth.DateToNumber() > students[j + 1].birth.DateToNumber()) {
				Profile tmp = students[j];
				students[j] = students[j + 1];
				students[j + 1] = tmp;
			}

	printf("\n\nВариант 16. Список, упорядоченный по дате рождения:");
	PrintHeader(exams, examsCount);
	for (int i = 0; i < n; i++)
		PrintRow(students[i], examsCount);
}

int main() {
	setlocale(LC_ALL, "Russian");
	SetConsoleCP(1251);
	SetConsoleOutputCP(1251);

	const unsigned int Nmax = 25;
	int n, tempMarks, examsCount;
	char exams[5][21];
	int physNum = -1;

	Profile students[Nmax];

	// ввод количества студентов
	do {
		printf("Введите количество студентов (не больше %u)\n", Nmax);
		scanf("%d", &n);
	} while (n < 1 || n > Nmax);

	// ввод количества экзаменов
	do {
		printf("Введите количество экзаменов (от 3 до 5)\n");
		scanf("%d", &examsCount);
	} while (examsCount < 3 || examsCount > 5);

	// ввод предметов
	for (unsigned int i = 0; i < examsCount; i++) {
		printf("Введите предмет %u-го экзамена\n", i + 1);
		scanf("%20s", exams[i]);
		if (_strcmpi(exams[i], "физика") == 0)
			physNum = i;
	}

	// ввод профилей
	for (unsigned int i = 0; i < n; i++) {
		printf("\nВведите информацию о %u-м студенте\n", i + 1);
		printf("\nВведите фамилию и имя студента\n");
		scanf("%20s%20s", students[i].lastName, students[i].firstName);

		do {
			printf("\nВведите день, месяц и год рождения студента\n");
			scanf("%hhu%hhu%hu", &students[i].birth.day,
				&students[i].birth.month, &students[i].birth.year);
		} while (!students[i].birth.CheckDate());

		for (unsigned int j = 0; j < examsCount; j++) {
			do {
				printf("\nВведите оценку за экзамен по дисциплине \"%s\"\n", exams[j]);
				scanf("%d", &tempMarks);
			} while (tempMarks < 2 || tempMarks > 5);
			students[i].marks[j] = (unsigned char)tempMarks;
		}
	}

	// исходная таблица
	printf("\n\nСписок группы:");
	PrintHeader(exams, (int)examsCount);
	for (unsigned int i = 0; i < n; i++)
		PrintRow(students[i], (int)examsCount);

	Variant4(students, n, physNum);
	Variant16(students, n, exams, examsCount);

	printf("\n");
	return 0;
}
