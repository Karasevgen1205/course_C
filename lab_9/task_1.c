#include "task_1.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>

// Однонаправленные списки
// Написать программу по созданию, просмотру, добавлению и решению поставленной задачи
// для однонаправленного линейного списка(стек и / или очередь).
// Создать список из случайных целых чисел и поменять местами элементы,
// содержащие максимальное и минимальное значения.

typedef struct Node
{
  int value;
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
    *head = newNode;
    return;
  }

  Node *temp = *head;

  while (temp->next != NULL)
  {
    temp = temp->next;
  }

  temp->next = newNode;
}

static void printList(Node *head)
{
  if (head == NULL)
  {
    printErrorMessage("Список пустой.\n");
    return;
  }

  while (head != NULL)
  {
    printf("%d - ", head->value);
    head = head->next;
  }

  printf("NULL\n");
}

static void swapMinMax(Node *head)
{
  if (head == NULL || head->next == NULL)
  {
    printErrorMessage("Список пустой, сначала заполните список.\n");
    return;
  }

  Node *minNode = head;
  Node *maxNode = head;
  Node *nextNode = head->next;

  while (nextNode != NULL)
  {
    if (nextNode->value < minNode->value)
    {
      minNode = nextNode;
    }
    if (nextNode->value > maxNode->value)
    {
      maxNode = nextNode;
    }

    nextNode = nextNode->next;
  }

  int temp = minNode->value;
  minNode->value = maxNode->value;
  maxNode->value = temp;
}

static void freeList(Node **head)
{
  Node *currentNode = *head;

  while (currentNode != NULL)
  {
    Node *next = currentNode->next;
    free(currentNode);
    currentNode = next;
  }

  *head = NULL;
}

void runTask1(void)
{
  Node *head = NULL;
  int length = getInt("\n[Задание 1.1] Введите количество случайных элементов: ");

  for (int i = 0; i < length; i++)
  {
    pushBack(&head, rand() % 100 - 50);
  }

  int taskId;

  do
  {
    printf("Меню (Односвязный список)\n");
    printf("1. Просмотр списка\n");
    printf("2. Добавить элемент\n");
    printf("3. Поменять местами min и max\n");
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
      swapMinMax(head);
      printSuccessMessage("Элементы min и max после замены местами:\n");
      printList(head);
      break;
    case 0:
      break;
    default:
      printErrorMessage("Такого пункта нет. Попробуйте еще раз (0-3).\n");
    }
  } while (taskId != 0);

  freeList(&head);
}
