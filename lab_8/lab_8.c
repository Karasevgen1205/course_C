#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "utils.h"
#include <windows.h>
// Создать программу (выполнив функциональное разбиение)
// реализующую следующие функции работы с бинарным файлом.
// Предусмотреть создание меню со следующими пунктами:
// 1–СОЗДАНИЕНОВОГОФАЙЛА
// 2–ПРОСМОТРФАЙЛА
// 3–КОРРЕКТИРОВКА ЗАПИСЕЙ ФАЙЛА (изменение, добавление новой записи, удаление записи)
// 4–ВЫПОЛНЕНИЕЗАДАЧИ
// 5–ВЫХОД,
// Для книг, хранящихся в библиотеке, задаются регистрационный
// номер книги, автор, название, год издания, издательство, количество, страниц.
// ВЫВЕСТИ СПИСОК КНИГ, ОТСОРТИРОВАННЫЙ ПО ФАМИЛИИ АВТОРА (В
// АЛФАВИТНОМ ПОРЯДКЕ), КОТОРЫЕ БЫЛИ ИЗДАНЫ ПОСЛЕЗАДАННОГОГОДА."

#define FILE_NAME "books.bin"
#define MAX_STR 255

typedef struct
{
  int reg_num;
  char author[MAX_STR];
  char title[MAX_STR];
  int year;
  char publisher[MAX_STR];
  int count;
  int pages;
} Book;

void readString(char *buffer, int size);
Book inputBook(void);
void printTableHeader(void);
void printBook(const Book *b);

void createFile(void);
void viewFile(void);
void editMenu(void);
void addRecord(void);
void modifyRecord(void);
void deleteRecord(void);
void executeTask(void);
int compareByAuthor(const void *a, const void *b);

void main(void)
{
  system("chcp 65001 > nul");

  int taskId;
  do
  {
    printf("Меню:\n");
    printf("1 - Создать файл\n");
    printf("2 - Посмотреть файл\n");
    printf("3 - Изменение файла\n");
    printf("4 - Выполнение задачи\n");
    printf("5 - Выход\n");
    printSuccessMessage("Выберите пункт меню: \n");

    if (scanf("%d", &taskId) != 1)
    {
      printErrorMessage("Вы ничего не ввели! Выберите пункт из меню выше.\n");
      clearInputBuffer();
      continue;
    }
    clearInputBuffer();

    switch (taskId)
    {
    case 1:
      createFile();
      break;
    case 2:
      viewFile();
      break;
    case 3:
      editMenu();
      break;
    case 4:
      executeTask();
      break;
    case 5:
      printf("Завершение работы\n");
      exit(0);
    default:
      printErrorMessage("Такого пункта нет\n");
    }
  } while (1);
}

// Безопасное чтение строки с пробелами
void readString(char *buffer, int size)
{
  if (fgets(buffer, size, stdin) != NULL)
  {
    size_t len = strlen(buffer);
    if (len > 0 && buffer[len - 1] == '\n')
    {
      buffer[len - 1] = '\0';
    }
  }
}

// Ввод данных об одной книге с клавиатуры
Book inputBook(void)
{
  Book book;
  printf("Регистрационный номер: ");
  scanf("%d", &book.reg_num);
  clearInputBuffer();

  printf("Автор: ");
  readString(book.author, MAX_STR);

  printf("Название книги: ");
  readString(book.title, MAX_STR);

  printf("Год издания: ");
  scanf("%d", &book.year);
  clearInputBuffer();

  printf("Издательство: ");
  readString(book.publisher, MAX_STR);

  printf("Количество: ");
  scanf("%d", &book.count);

  printf("Страниц: ");
  scanf("%d", &book.pages);

  clearInputBuffer();

  return book;
}

// Вывод шапки таблицы
void printTableHeader(void)
{
  printf("\n%-8s | %-20s | %-25s | %-6s | %-15s | %-6s\n",
         "Рег.№", "Автор", "Название", "Год", "Издательство", "Стр.");
  printf("------------------------------------------------------------------------------------------\n");
}

// Вывод одной записи в виде строки таблицы
void printBook(const Book *book)
{
  printf("%-8d | %-20s | %-25s | %-6d | %-15s | %-6d\n",
         book->reg_num, book->author, book->title, book->year, book->publisher, book->pages);
}

// 1. Создание нового файла (перезаписывает существующий)
void createFile(void)
{
  FILE *fp = fopen(FILE_NAME, "wb");
  if (!fp)
  {
    printErrorMessage("Ошибка при создании файла");
    return;
  }

  int count;

  printf("Сколько записей добавить в новый файл? ");
  scanf("%d", &count);

  if (count != 1 || count < 0)
  {
    printErrorMessage("Вы указали неверное количество.\n");
    clearInputBuffer();
    fclose(fp);
    return;
  }
  clearInputBuffer();

  for (int i = 0; i < count; i++)
  {
    printf("\n--- Книга %d из %d ---\n", i + 1, count);
    Book b = inputBook();
    fwrite(&b, sizeof(Book), 1, fp);
  }

  fclose(fp);
  printSuccessMessage("Файл сохранен.\n");
}

// 2. Просмотр всех записей файла
void viewFile(void)
{
  FILE *fp = fopen(FILE_NAME, "rb");
  if (!fp)
  {
    printf("Файл не найден или еще не создан.\n");
    return;
  }

  Book b;
  int count = 0;
  printTableHeader();
  while (fread(&b, sizeof(Book), 1, fp) == 1)
  {
    printBook(&b);
    count++;
  }

  if (count == 0)
  {
    printf("Файл пуст.\n");
  }
  fclose(fp);
}

// 3. Подменю корректировки записей
void editMenu(void)
{
  int subChoice;
  printf("\n--- КОРРЕКТИРОВКА ЗАПИСЕЙ ---\n");
  printf("1 - Добавить новую запись\n");
  printf("2 - Изменить существующую запись\n");
  printf("3 - Удалить запись\n");
  printf("0 - Назад в главное меню\n");
  printf("Выберите действие: ");

  if (scanf("%d", &subChoice) != 1)
  {
    clearInputBuffer();
    return;
  }
  clearInputBuffer();

  switch (subChoice)
  {
  case 1:
    addRecord();
    break;
  case 2:
    modifyRecord();
    break;
  case 3:
    deleteRecord();
    break;
  case 0:
    break;
  default:
    printf("Неверный выбор.\n");
  }
}

// Добавление записи в конец файла
void addRecord(void)
{
  FILE *fp = fopen(FILE_NAME, "ab");
  if (!fp)
  {
    perror("Ошибка открытия файла");
    return;
  }

  printf("\n--- Добавление новой книги ---\n");
  Book b = inputBook();
  fwrite(&b, sizeof(Book), 1, fp);

  fclose(fp);
  printf("Запись успешно добавлена.\n");
}

// Изменение записи по регистрационному номеру
void modifyRecord(void)
{
  FILE *fp = fopen(FILE_NAME, "r+b");
  if (!fp)
  {
    printf("Файл не найден.\n");
    return;
  }

  int target_reg;
  printf("Введите регистрационный номер книги для изменения: ");
  scanf("%d", &target_reg);
  clearInputBuffer();

  Book b;
  int found = 0;
  while (fread(&b, sizeof(Book), 1, fp) == 1)
  {
    if (b.reg_num == target_reg)
    {
      printf("Найдена книга: %s - \"%s\". Введите новые данные:\n", b.author, b.title);
      Book updated = inputBook();

      // Возвращаем указатель файла на одну структуру назад и перезаписываем
      fseek(fp, -(long)sizeof(Book), SEEK_CUR);
      fwrite(&updated, sizeof(Book), 1, fp);
      found = 1;
      printf("Запись успешно обновлена.\n");
      break;
    }
  }

  if (!found)
  {
    printf("Книга с регистрационным номером %d не найдена.\n", target_reg);
  }
  fclose(fp);
}

// Удаление записи через создание временного файла
void deleteRecord(void)
{
  FILE *fp = fopen(FILE_NAME, "rb");
  if (!fp)
  {
    printf("Файл не найден.\n");
    return;
  }

  FILE *temp = fopen("temp.bin", "wb");
  if (!temp)
  {
    perror("Ошибка создания временного файла");
    fclose(fp);
    return;
  }

  int target_reg;
  printf("Введите регистрационный номер книги для удаления: ");
  scanf("%d", &target_reg);
  clearInputBuffer();

  Book b;
  int found = 0;
  while (fread(&b, sizeof(Book), 1, fp) == 1)
  {
    if (b.reg_num == target_reg)
    {
      found = 1; // Пропускаем запись (не пишем во временный файл)
    }
    else
    {
      fwrite(&b, sizeof(Book), 1, temp);
    }
  }

  fclose(fp);
  fclose(temp);

  if (found)
  {
    remove(FILE_NAME);
    rename("temp.bin", FILE_NAME);
    printf("Запись успешно удалена.\n");
  }
  else
  {
    remove("temp.bin");
    printf("Книга с регистрационным номером %d не найдена.\n", target_reg);
  }
}

// Функция-компаратор для qsort (сортировка по фамилии автора по алфавиту)
int compareByAuthor(const void *a, const void *b)
{
  const Book *bookA = (const Book *)a;
  const Book *bookB = (const Book *)b;
  return strcmp(bookA->author, bookB->author);
}

// 4. Выполнение индивидуального задания
void executeTask(void)
{
  FILE *fp = fopen(FILE_NAME, "rb");
  if (!fp)
  {
    printf("Файл не найден.\n");
    return;
  }

  int min_year;
  printf("Введите год (выведутся книги, изданные ПОСЛЕ этого года): ");
  if (scanf("%d", &min_year) != 1)
  {
    printf("Ошибка ввода года.\n");
    clearInputBuffer();
    fclose(fp);
    return;
  }
  clearInputBuffer();

  // Динамический массив для хранения подходящих книг
  Book *filtered = NULL;
  int count = 0;
  Book temp;

  while (fread(&temp, sizeof(Book), 1, fp) == 1)
  {
    if (temp.year > min_year)
    {
      Book *new_ptr = realloc(filtered, (count + 1) * sizeof(Book));
      if (!new_ptr)
      {
        printf("Ошибка выделения памяти!\n");
        free(filtered);
        fclose(fp);
        return;
      }
      filtered = new_ptr;
      filtered[count++] = temp;
    }
  }
  fclose(fp);

  if (count == 0)
  {
    printf("Книг, изданных после %d года, не найдено.\n", min_year);
    return;
  }

  // Сортировка отобранных записей по автору
  qsort(filtered, count, sizeof(Book), compareByAuthor);

  printf("\nКниги, изданные после %d года (в алфавитном порядке авторов):\n", min_year);
  printTableHeader();
  for (int i = 0; i < count; i++)
  {
    printBook(&filtered[i]);
  }

  free(filtered);
}
