#include "task_1_1.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>

// Двунаправленные списки
// Написать программу по созданию,
// просмотру, добавлению и решению поставленной задачи для двунаправленного линейного списка.
// Создать список из случайных целых чисел.Удалить из списка все элементы,
// находящиеся после минимального элемента.

typedef struct Node
{
  int value;
  struct Node *prev;
  struct Node *next;
} Node;

static void pushBack(Node **head, int value)
{
  Node *newNode = (Node *)malloc(sizeof(Node));

  if (!newNode)
  {
    printErrorMessage("Ошибка создания новой Node.\n");
    return;
  }

  newNode->value = value;
  newNode->next = NULL;

  if (*head == NULL)
  {
    newNode->prev = NULL;
    *head = newNode;
    return;
  }

  Node *temp = *head;

  while (temp->next != NULL)
  {
    temp = temp->next;
  }

  temp->next = newNode;
  newNode->prev = temp;
}

static void printList(Node *head)
{
  if (head == NULL)
  {
    printErrorMessage("Список пустой.\n");
    return;
  }
  printf("NULL - ");

  while (head != NULL)
  {
    printf("%d - ", head->value);
    head = head->next;
  }

  printf("NULL\n");
}

static void deleteAfterMin(Node *head)
{
  if (head == NULL)
  {
    printErrorMessage("Список пустой.\n");
    return;
  }

  Node *minNode = head;
  Node *nextNode = head->next;

  while (nextNode != NULL)
  {
    if (nextNode->value < minNode->value)
    {
      minNode = nextNode;
    }

    nextNode = nextNode->next;
  }

  Node *toDelete = minNode->next;
  minNode->next = NULL;

  while (toDelete != NULL)
  {
    Node *next = toDelete->next;
    free(toDelete);
    toDelete = next;
  }
}

static void freeDList(Node **head)
{
  Node *current = *head;

  while (current != NULL)
  {
    Node *next = current->next;
    free(current);
    current = next;
  }

  *head = NULL;
}

void runTask1_1(void)
{
  Node *head = NULL;
  int n = getInt("\n[Задание 1.2] Введите количество случайных элементов: ");

  for (int i = 0; i < n; i++)
  {
    pushBack(&head, rand() % 100);
  }

  int taskId;

  do
  {
    printf("Меню (Двусвязный список)\n");
    printf("1. Просмотр списка\n");
    printf("2. Добавить элемент\n");
    printf("3. Удалить все элементы после минимального\n");
    printf("0. Вернуться в главное меню\n");

    taskId = getInt("Выбор: ");

    switch (taskId)
    {
    case 1:
      printList(head);
      break;
    case 2:
      pushBack(&head, getInt("Введите значение: "));
      break;
    case 3:
      deleteAfterMin(head);
      printSuccessMessage("Все элементы после минимального удалены:\n");
      printList(head);
      break;
    case 0:
      break;
    default:
      printErrorMessage("Такого пункта нет. Попробуйте еще раз (0-3).\n");
    }
  } while (taskId != 0);

  freeDList(&head);
}
