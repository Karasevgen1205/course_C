#include "task_1_1.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>

typedef struct DNode
{
  int data;
  struct DNode *prev;
  struct DNode *next;
} DNode;

static void append(DNode **head, int value)
{
  DNode *newNode = (DNode *)malloc(sizeof(DNode));
  if (!newNode)
    return;
  newNode->data = value;
  newNode->next = NULL;

  if (*head == NULL)
  {
    newNode->prev = NULL;
    *head = newNode;
    return;
  }
  DNode *temp = *head;
  while (temp->next != NULL)
  {
    temp = temp->next;
  }
  temp->next = newNode;
  newNode->prev = temp;
}

static void printDList(DNode *head)
{
  if (head == NULL)
  {
    printf("Список пуст.\n");
    return;
  }
  printf("NULL <-> ");
  while (head != NULL)
  {
    printf("%d <-> ", head->data);
    head = head->next;
  }
  printf("NULL\n");
}

static void deleteAfterMin(DNode *head)
{
  if (head == NULL)
    return;

  DNode *minNode = head;
  DNode *current = head->next;

  while (current != NULL)
  {
    if (current->data < minNode->data)
    {
      minNode = current;
    }
    current = current->next;
  }

  DNode *toDelete = minNode->next;
  minNode->next = NULL;

  while (toDelete != NULL)
  {
    DNode *next = toDelete->next;
    free(toDelete);
    toDelete = next;
  }
}

static void freeDList(DNode **head)
{
  DNode *current = *head;
  while (current != NULL)
  {
    DNode *next = current->next;
    free(current);
    current = next;
  }
  *head = NULL;
}

void runTask1_1(void)
{
  DNode *head = NULL;
  int n = getInt("\n[Задание 1.2] Введите количество случайных элементов: ");

  for (int i = 0; i < n; i++)
  {
    append(&head, rand() % 100);
  }

  int choice;
  do
  {
    printf("\n--- МЕНЮ (Двусвязный список) ---\n");
    printf("1. Просмотр списка\n");
    printf("2. Добавить элемент\n");
    printf("3. Удалить все элементы после минимального\n");
    printf("0. Вернуться в главное меню\n");
    choice = getInt("Выбор: ");

    switch (choice)
    {
    case 1:
      printDList(head);
      break;
    case 2:
      append(&head, getInt("Введите значение: "));
      break;
    case 3:
      deleteAfterMin(head);
      printf("Элементы после минимального удалены:\n");
      printDList(head);
      break;
    case 0:
      break;
    default:
      printf("Неверный пункт меню.\n");
    }
  } while (choice != 0);

  freeDList(&head);
}
