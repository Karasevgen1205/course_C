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
// АЛФАВИТНОМ ПОРЯДКЕ), КОТОРЫЕ БЫЛИ ИЗДАНЫ ПОСЛЕ ЗАДАННОГО ГОДА."

#define FILE_NAME "books.bin"
#define TEMP_FILE_NAME "tempBooks.bin"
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

void readString(char *buffer);
Book createBook(void);
void printTableHeader(void);
void printBook(const Book *b);

void createFile(void);
void viewFile(void);
void editMenu(void);
void addRecord(void);
void editRecord(void);
void deleteRecord(void);
void executeTask(void);
int compareByAuthor(const void *a, const void *b);

void main(void)
{
  system("chcp 65001 > nul");

  printf("Меню:\n");
  printf("1 - Создать файл\n");
  printf("2 - Посмотреть файл\n");
  printf("3 - Изменение файла\n");
  printf("4 - Выполнение задачи\n");
  printf("5 - Выход\n");

  int taskId;
  do
  {
    printSuccessMessage("Выберите пункт меню: \n");

    if (scanf("%d", &taskId) != 1)
    {
      printErrorMessage("Вы ничего не ввели! Выберите пункт из меню выше.\n");
      continue;
    }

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
      printErrorMessage("Такого пункта нет, выберите другой\n");
    }
  } while (1);
}

void readString(char *buffer)
{
  if (fgets(buffer, MAX_STR, stdin) != NULL)
  {
    size_t len = strlen(buffer);

    if (len > 0 && buffer[len - 1] == '\n')
    {
      buffer[len - 1] = '\0';
    }
  }
}

Book createBook(void)
{
  Book book;

  printf("Регистрационный номер: ");

  scanf("%d", &book.reg_num);
  clearInputBuffer();

  printf("Автор: ");
  readString(book.author);

  printf("Название книги: ");
  readString(book.title);

  printf("Год: ");
  scanf("%d", &book.year);

  clearInputBuffer();

  printf("Издательство: ");
  readString(book.publisher);

  printf("Количество: ");
  scanf("%d", &book.count);

  printf("Страниц: ");
  scanf("%d", &book.pages);

  clearInputBuffer();

  return book;
}

void printTableHeader(void)
{
  printf("\n%-5s | %-20s | %-40s | %-8s | %-20s | %-8s | %-8s\n",
         "Номер", "Автор", "Название", "Год", "Издательство", "Количество", "Стр.");
  printf("==================================================================================================\n");
}

void printBook(const Book *book)
{
  // char reg_num[MAX_STR] = book->reg_num;
  // char author[MAX_STR] = book->author;
  // char title[MAX_STR] = book->title;
  // char year[MAX_STR] = book->year;
  // char publisher[MAX_STR] = book->publisher;
  // char count[MAX_STR] = book->count;
  // char pages[MAX_STR] = book->pages;

  printf("%-5d | %-20s | %-40s | %-8d | %-20s | %-8d | %-8d\n",
         book->reg_num, book->author, book->title, book->year, book->publisher, book->count, book->pages);
}

void createFile(void)
{
  FILE *file = fopen(FILE_NAME, "wb");

  if (!file)
  {
    printErrorMessage("Ошибка при создании файла");
    return;
  }

  int count = 0;
  int isContinue = 1;

  do
  {
    printf("\nКнига №%d \n", count + 1);
    Book book = createBook();
    fwrite(&book, sizeof(Book), 1, file);

    printf("Хотите ввести еще одну книгу (если да то введите цифру 1)? ");

    scanf("%d", &isContinue);
    clearInputBuffer();

    if (isContinue == 1)
    {
      count++;
    }
    else
    {
      isContinue = 0;
    }

  } while (isContinue);

  fclose(file);
  printSuccessMessage("Файл сохранен.\n");
}

void viewFile(void)
{
  FILE *file = fopen(FILE_NAME, "rb");

  if (!file)
  {
    printErrorMessage("Файл не найден.\n");
    return;
  }

  Book book;
  int count = 0;

  printTableHeader();

  while (fread(&book, sizeof(Book), 1, file) == 1)
  {
    printBook(&book);
    count++;
  }

  if (count == 0)
  {
    printErrorMessage("Файл пустой.\n");
  }
  fclose(file);
}

void editMenu(void)
{
  int taskId;
  printf("\nКорректировка книг:\n");
  printf("1 - Добавить новую книгу\n");
  printf("2 - Изменить книгу\n");
  printf("3 - Удалить книгу\n");
  printf("0 - Назад\n");
  printf("Выберите пункт (0 - 3): ");

  if (scanf("%d", &taskId) != 1)
  {
    printErrorMessage("Вы ничего не ввели! Выберите пункт из меню выше.\n");
    clearInputBuffer();
    return;
  }
  clearInputBuffer();

  switch (taskId)
  {
  case 1:
    addRecord();
    break;
  case 2:
    editRecord();
    break;
  case 3:
    deleteRecord();
    break;
  case 0:
    break;
  default:
    printErrorMessage("Такого пункта нет, выберите другой\n");
  }
}

void addRecord(void)
{
  FILE *file = fopen(FILE_NAME, "ab");
  if (!file)
  {
    printErrorMessage("Ошибка при открытии файла");
    return;
  }

  printf("\nДобавление новой книги:\n");

  Book book = createBook();
  fwrite(&book, sizeof(Book), 1, file);

  fclose(file);
  printSuccessMessage("Файл сохранен.\n");
}

void editRecord(void)
{
  FILE *file = fopen(FILE_NAME, "r+b");
  if (!file)
  {
    printErrorMessage("Ошибка при открытии файла");
    return;
  }

  int target_reg;

  printf("Введите номер редактируемой книги: ");
  scanf("%d", &target_reg);
  clearInputBuffer();

  Book book;
  int found = 0;

  while (fread(&book, sizeof(Book), 1, file) == 1)
  {
    if (book.reg_num == target_reg)
    {
      printf("Редактируемая книга: \"%s\":\n", book.title);
      Book updated = createBook();

      fseek(file, -(long)sizeof(Book), SEEK_CUR);
      fwrite(&updated, sizeof(Book), 1, file);
      found = 1;
      printSuccessMessage("Файл сохранен.\n");
      break;
    }
  }

  if (!found)
  {
    const char string_target_reg = (char)target_reg;

    printErrorMessage("Книга с регистрационным номером ");
    printErrorMessage(&string_target_reg);
    printErrorMessage(" не обнаружена.\n");
  }
  fclose(file);
}

void deleteRecord(void)
{
  FILE *file = fopen(FILE_NAME, "rb");
  if (!file)
  {
    printErrorMessage("Ошибка при открытии файла");
    return;
  }

  FILE *tempFile = fopen(TEMP_FILE_NAME, "wb");

  if (!tempFile)
  {
    printErrorMessage("Ошибка создания временного файла");
    fclose(file);
    return;
  }

  int target_reg;
  printf("Введите регистрационный номер удаляемой книги: ");
  scanf("%d", &target_reg);
  clearInputBuffer();

  Book book;
  int found = 0;

  while (fread(&book, sizeof(Book), 1, file) == 1)
  {
    if (book.reg_num == target_reg)
    {
      found = 1;
    }
    else
    {
      fwrite(&book, sizeof(Book), 1, tempFile);
    }
  }

  fclose(file);
  fclose(tempFile);

  if (found)
  {
    remove(FILE_NAME);
    rename(TEMP_FILE_NAME, FILE_NAME);
    printSuccessMessage("Книга удалена. Файл сохранен.\n");
  }
  else
  {
    const char string_target_reg = (char)target_reg;

    remove(TEMP_FILE_NAME);
    printErrorMessage("Книга с регистрационным номером ");
    printErrorMessage(&string_target_reg);
    printErrorMessage(" не обнаружена.\n");
  }
}

int compareByAuthor(const void *a, const void *b)
{
  const Book *bookA = (const Book *)a;
  const Book *bookB = (const Book *)b;

  return strcmp(bookA->author, bookB->author);
}

void executeTask(void)
{
  FILE *file = fopen(FILE_NAME, "rb");
  if (!file)
  {
    printErrorMessage("Ошибка при открытии файла");
    return;
  }

  int min_year;
  printf("Введите год: ");
  if (scanf("%d", &min_year) != 1)
  {
    printErrorMessage("Ошибка ввода года.\n");
    clearInputBuffer();
    fclose(file);
    return;
  }
  clearInputBuffer();

  Book *filtered = NULL;
  int count = 0;
  Book temp;

  while (fread(&temp, sizeof(Book), 1, file) == 1)
  {
    if (temp.year > min_year)
    {
      Book *new_ptr = realloc(filtered, (count + 1) * sizeof(Book));
      if (!new_ptr)
      {
        printErrorMessage("Ошибка выделения памяти!\n");
        free(filtered);
        fclose(file);
        return;
      }
      filtered = new_ptr;
      filtered[count++] = temp;
    }
  }
  fclose(file);

  if (count == 0)
  {
    printErrorMessage("Книг не обнаржено.\n");
    return;
  }

  qsort(filtered, count, sizeof(Book), compareByAuthor);

  printSuccessMessage("\nКниги, изданные после указанного года (в алфавитном порядке авторов):\n");
  printTableHeader();

  for (int i = 0; i < count; i++)
  {
    printBook(&filtered[i]);
  }

  free(filtered);
}
