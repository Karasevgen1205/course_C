#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <conio.h>

#include "utils.h"
#include "task_1.h"
#include "task_1_1.h"
#include "task_2.h"

int main(void)
{
  srand((unsigned int)time(NULL));
  system("chcp 65001 > nul");

  int taskId;

  do
  {
    system("cls");

    printf("Главное меню:\n");
    printf("1. Задание 1.1 (однонаправленный список)\n");
    printf("2. Задание 1.2 (двунаправленный список)\n");
    printf("3. Задание 2   (бинарное дерево)\n");
    printf("0. Завершение работы\n");

    taskId = getInt("Выберите пункт (0 - 3): ");

    switch (taskId)
    {
    case 1:
      runTask1();
      break;
    case 2:
      runTask1_1();
      break;
    case 3:
      runTask2();
      break;
    case 0:
      printf("Завершение работы.\n");
      exit(0);
    default:
      printErrorMessage("Такого пункта нет. Попробуйте еще раз (0-3).\n");
      _getch();
    }
  } while (taskId != 0);

  return 0;
}
