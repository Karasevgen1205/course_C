#include <stdio.h>

void printSuccessMessage(const char *text)
{
  printf("\033[1;32m%s\033[0m", text);
}

void printErrorMessage(const char *text)
{
  printf("\033[31m%s\033[0m", text);
}

void clearInputBuffer()
{
  int character;
  // удаляем посимвольно из строки пока не достигнем конца из-за того что
  // метод fgets считает что последний введенный Enter и есть строка (после выбора задачи)
  while ((character = getchar()) != '\n' && character != EOF)
    ;
}
