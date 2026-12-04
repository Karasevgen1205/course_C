#include "task_1.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>

typedef struct Node
{
  int data;
  struct Node *next;
} Node;

static void pushBack(Node **head, int value)
{
  Node *newNode = (Node *)malloc(sizeof(Node));
  if (!newNode)
    return;
  newNode->data = value;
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
    printf("Список пуст.\n");
    return;
  }
  while (head != NULL)
  {
    printf("%d -> ", head->data);
    head = head->next;
  }
  printf("NULL\n");
}

static void swapMinMax(Node *head)
{
  if (head == NULL || head->next == NULL)
    return;

  Node *minNode = head;
  Node *maxNode = head;
  Node *current = head->next;

  while (current != NULL)
  {
    if (current->data < minNode->data)
      minNode = current;
    if (current->data > maxNode->data)
      maxNode = current;
    current = current->next;
  }

  int temp = minNode->data;
  minNode->data = maxNode->data;
  maxNode->data = temp;
}

static void freeList(Node **head)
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

void runTask1(void)
{
  Node *head = NULL;
  int n = getInt("\n[Задание 1.1] Введите количество случайных элементов: ");

  for (int i = 0; i < n; i++)
  {
    pushBack(&head, rand() % 100 - 50);
  }

  int choice;
  do
  {
    printf("\n--- МЕНЮ (Односвязный список) ---\n");
    printf("1. Просмотр списка\n");
    printf("2. Добавить элемент\n");
    printf("3. Поменять местами min и max\n");
    printf("0. Вернуться в главное меню\n");
    choice = getInt("Выбор: ");

    switch (choice)
    {
    case 1:
      printList(head);
      break;
    case 2:
      pushBack(&head, getInt("Введите значение: "));
      break;
    case 3:
      swapMinMax(head);
      printf("Элементы min и max поменяны местами:\n");
      printList(head);
      break;
    case 0:
      break;
    default:
      printf("Неверный пункт меню.\n");
    }
  } while (choice != 0);

  freeList(&head);
}
