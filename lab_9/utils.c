#include <stdio.h>
#include "utils.h"
#include <stdio.h>
#include <string.h>

void printSuccessMessage(const char *text)
{
  printf("\033[1;32m%s\033[0m", text);
}

void printErrorMessage(const char *text)
{
  printf("\033[31m%s\033[0m", text);
}

void clearInputBuffer(void)
{
  int c;
  while ((c = getchar()) != '\n' && c != EOF)
    ;
}

int getInt(const char *prompt)
{
  int value;

  while (1)
  {
    printSuccessMessage(prompt);

    if (scanf("%d", &value) == 1)
    {
      clearInputBuffer();
      return value;
    }

    printErrorMessage("Ошибка! Введите целое число.\n");
    clearInputBuffer();
  }
}

void getString(const char *prompt, char *buffer, int size)
{
  printf("%s", prompt);

  if (fgets(buffer, size, stdin))
  {
    buffer[strcspn(buffer, "\r\n")] = '\0';
  }
}