#include "task_2.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Создание и обработка структур типа «дерево» Разработать проект для обработки дерева
// поиска, каждый элемент которого содержит целочисленный ключ и строку текста, содержащую,
// например, ФИО и номер паспорта(ввод исходной информации рекомендуется записать в файл).
// В программе должны быть реализованы следующие возможности :
// – создание дерева;
// – добавление новой записи;
// – поиск информации по заданному ключу;
// – удаление информации с заданным ключом;
// – вывод информации;
// – решение индивидуального задания;
// – освобождение памяти при выходе из программы

// Удалить из левой ветви дерева узел с максимальным значением ключа
// и все связанные с ним узлы.

#define MAX_SIZE 255
#define FILE_NAME "data.txt"

typedef struct User
{
  char firstName[100];
  char lastName[100];
  char surName[100];
  char passport[32];
} User;

typedef struct TreeNode
{
  int id;
  User person;
  struct TreeNode *left;
  struct TreeNode *right;
} TreeNode;

static TreeNode *createNode(int id, User person)
{
  TreeNode *node = (TreeNode *)malloc(sizeof(TreeNode));

  if (!node)
  {
    printErrorMessage("Ошибка создания новой Node.\n");
    return NULL;
  }

  node->id = id;
  node->person = person;
  node->left = NULL;
  node->right = NULL;

  return node;
}

static TreeNode *search(TreeNode *node, int id)
{
  if (node == NULL || node->id == id)
  {
    return node;
  }

  if (id < node->id)
  {
    return search(node->left, id);
  }

  return search(node->right, id);
}

static int generateUniqueId(TreeNode *node)
{
  int newId;
  int maxRange = 100000000;
  int attempts = 0;

  do
  {
    newId = rand() % maxRange + 1;
    attempts++;

    if (attempts > maxRange)
    {
      maxRange *= 10;
    }
  } while (search(node, newId) != NULL);

  return newId;
}

static TreeNode *insert(TreeNode *node, int id, User person)
{
  if (node == NULL)
  {
    return createNode(id, person);
  }

  if (id < node->id)
  {
    node->left = insert(node->left, id, person);
  }
  else if (id > node->id)
  {
    node->right = insert(node->right, id, person);
  }

  return node;
}

static void saveNodePreOrder(TreeNode *node, FILE *file)
{
  if (node == NULL)
  {
    return;
  }

  fprintf(file, "%d;%s;%s;%s;%s\n",
          node->id,
          node->person.lastName,
          node->person.firstName,
          node->person.surName,
          node->person.passport);

  saveNodePreOrder(node->left, file);
  saveNodePreOrder(node->right, file);
}

static void saveToFile(TreeNode *node, const char *filename)
{
  FILE *file = fopen(filename, "w");

  if (!file)
  {
    printErrorMessage("Ошибка открытия файла для записи.\n");
    return;
  }

  saveNodePreOrder(node, file);
  fclose(file);
  printSuccessMessage("Изменения сохранены в файл.\n");
}

static TreeNode *loadFromFile(const char *filename)
{
  FILE *file = fopen(filename, "r");

  if (!file)
  {
    printErrorMessage("Ошибка открытия файла.\n");
    return NULL;
  }

  TreeNode *node = NULL;
  char line[512];

  while (fgets(line, sizeof(line), file))
  {
    line[strcspn(line, "\r\n")] = '\0';

    if (strlen(line) == 0)
    {
      continue;
    }

    char *idStr = strtok(line, ";");
    char *lastName = strtok(NULL, ";");
    char *firstName = strtok(NULL, ";");
    char *surName = strtok(NULL, ";");
    char *passport = strtok(NULL, ";");

    if (idStr && lastName && firstName && surName && passport)
    {
      int id = atoi(idStr);
      User user;

      strncpy(user.lastName, lastName, sizeof(user.lastName) - 1); // !!!костыль чтоб оставить один байт на нуль-терминотор из след строки в случае переполнения
      user.lastName[sizeof(user.lastName) - 1] = '\0';

      strncpy(user.firstName, firstName, sizeof(user.firstName) - 1);
      user.firstName[sizeof(user.firstName) - 1] = '\0';

      strncpy(user.surName, surName, sizeof(user.surName) - 1);
      user.surName[sizeof(user.surName) - 1] = '\0';

      strncpy(user.passport, passport, sizeof(user.passport) - 1);
      user.passport[sizeof(user.passport) - 1] = '\0';

      node = insert(node, id, user);
    }
  }

  fclose(file);
  printSuccessMessage("Данные успешно загружены из файла.\n");
  return node;
}

static TreeNode *findMin(TreeNode *node)
{
  while (node && node->left != NULL)
  {
    node = node->left;
  }

  return node;
}

static TreeNode *deleteNode(TreeNode *node, int id)
{
  if (node == NULL)
  {
    return NULL;
  }

  if (id < node->id)
  {
    node->left = deleteNode(node->left, id);
  }
  else if (id > node->id)
  {
    node->right = deleteNode(node->right, id);
  }
  else
  {
    if (node->left == NULL)
    {
      TreeNode *temp = node->right;
      free(node);

      return temp;
    }
    else if (node->right == NULL)
    {
      TreeNode *temp = node->left;
      free(node);

      return temp;
    }
    TreeNode *temp = findMin(node->right);
    node->id = temp->id;
    node->person = temp->person;
    node->right = deleteNode(node->right, temp->id);
  }

  return node;
}

static void freeTree(TreeNode *node)
{
  if (node == NULL)
  {
    return;
  }

  freeTree(node->left);
  freeTree(node->right);
  free(node);
}

static int deleteMaxInLeftSubtree(TreeNode *node)
{
  if (node == NULL || node->left == NULL)
  {
    printErrorMessage("Левое поддерево отсутствует.\n");
    return 0;
  }

  TreeNode *parent = node;
  TreeNode *current = node->left;

  while (current->right != NULL)
  {
    parent = current;
    current = current->right;
  }

  if (parent == node)
  {
    parent->left = NULL;
  }
  else
  {
    parent->right = NULL;
  }

  printf("Удален узел [Идентификатор: %d | ФИО: %s %s %s | Паспорт: %s] и все его дочерние узлы.\n",
         current->id,
         current->person.lastName,
         current->person.firstName,
         current->person.surName,
         current->person.passport);
  freeTree(current);
  return 1;
}

static void printInOrder(TreeNode *node)
{
  if (node == NULL)
  {
    return;
  }

  printInOrder(node->left);
  printf("Идентификатор: %-9d | ФИО: %s %s %s | Паспорт: %s\n",
         node->id,
         node->person.lastName,
         node->person.firstName,
         node->person.surName,
         node->person.passport);
  printInOrder(node->right);
}

static void printTreeBranches(TreeNode *node, const char *prefix, int isLast, const char *branchLabel)
{
  if (node == NULL)
  {
    return;
  }

  printf("%s", prefix);
  printf("%s", isLast ? "└── " : "├── ");
  printf("[");
  printSuccessMessage(branchLabel);
  printf("] ");
  printf("[%d] %s %s %s (%s)\n",
         node->id,
         node->person.lastName,
         node->person.firstName,
         node->person.surName,
         node->person.passport);

  char newPrefix[512];
  snprintf(newPrefix, sizeof(newPrefix), "%s%s", prefix, isLast ? "    " : "│   ");

  // Если есть оба потомка, правый идет не последним (├──), а левый — последним (└──)
  if (node->right != NULL && node->left != NULL)
  {
    printTreeBranches(node->right, newPrefix, 0, "Прав");
    printTreeBranches(node->left, newPrefix, 1, "Лев");
  }
  else if (node->right != NULL)
  {
    printTreeBranches(node->right, newPrefix, 1, "Прав");
  }
  else if (node->left != NULL)
  {
    printTreeBranches(node->left, newPrefix, 1, "Лев");
  }
}

static void printTreeVisual(TreeNode *node)
{
  if (node == NULL)
  {
    return;
  }

  printf("[");
  printSuccessMessage("node");
  printf("] ");
  printf("[%d] %s %s %s (%s)\n",
         node->id,
         node->person.lastName,
         node->person.firstName,
         node->person.surName,
         node->person.passport);

  if (node->right != NULL && node->left != NULL)
  {
    printTreeBranches(node->right, "", 0, "Прав");
    printTreeBranches(node->left, "", 1, "Лев");
  }
  else if (node->right != NULL)
  {
    printTreeBranches(node->right, "", 1, "Прав");
  }
  else if (node->left != NULL)
  {
    printTreeBranches(node->left, "", 1, "Лев");
  }
}

static TreeNode *addRandomRecords(TreeNode *node, int count)
{
  const char *lastNames[] = {
      "Карась_0", "Карась_1", "Карась_2", "Карась_3", "Карась_4",
      "Карась_5", "Карась_6", "Карась_7", "Карась_8", "Карась_9"};
  const char *firstNames[] = {
      "Евгений_0", "Евгений_1", "Евгений_2", "Евгений_3", "Евгений_4",
      "Евгений_5", "Евгений_6", "Евгений_7", "Евгений_8", "Евгений_9"};
  const char *surNames[] = {
      "Михайлович_0", "Михайлович_1", "Михайлович_2", "Михайлович_3", "Михайлович_4",
      "Михайлович_5", "Михайлович_6", "Михайлович_7", "Михайлович_8", "Михайлович_9"};
  const char *series[] = {"AA", "BB", "CC", "DD", "HH", "KK"};

  int lnCount = sizeof(lastNames) / sizeof(lastNames[0]);
  int fnCount = sizeof(firstNames) / sizeof(firstNames[0]);
  int snCount = sizeof(surNames) / sizeof(surNames[0]);
  int srCount = sizeof(series) / sizeof(series[0]);

  for (int i = 0; i < count; i++)
  {
    User user;
    strcpy(user.lastName, lastNames[rand() % lnCount]);
    strcpy(user.firstName, firstNames[rand() % fnCount]);
    strcpy(user.surName, surNames[rand() % snCount]);

    int number = 1000000 + rand() % 9000000;
    snprintf(user.passport, sizeof(user.passport), "%s%d", series[rand() % srCount], number);

    int newId = generateUniqueId(node);
    node = insert(node, newId, user);
  }

  printf("Успешно добавлено %d случайных записей!\n", count);
  return node;
}

void runTask2(void)
{
  TreeNode *node = NULL;
  int choice, id;

  do
  {
    printf("Меню (Дерево поиска):\n");
    printf("1. Загрузить данные из файла (%s)\n", FILE_NAME);
    printf("2. Добавить новую запись\n");
    printf("3. Поиск записи по идентификатору\n");
    printf("4. Удалить запись по идентификатору\n");
    printf("5. Вывод информации (таблица и структура дерева)\n");
    printf("6. Инд. задание: удалить max узел из левой ветви и его потомков\n");
    printf("7. Сохранить дерево в файл (%s)\n", FILE_NAME);
    printf("8. Добавить 10 случайных записей\n");
    printf("0. Вернуться в главное меню\n");
    choice = getInt("Выбор: ");

    switch (choice)
    {
    case 1:
      freeTree(node);
      node = loadFromFile(FILE_NAME);
      break;
    case 2:
    {
      User p;
      getString("Введите фамилию: ", p.lastName, sizeof(p.lastName));
      getString("Введите имя: ", p.firstName, sizeof(p.firstName));
      getString("Введите отчество: ", p.surName, sizeof(p.surName));
      getString("Введите номер паспорта: ", p.passport, sizeof(p.passport));

      int newId = generateUniqueId(node);
      node = insert(node, newId, p);
      printf("Запись добавлена! Присвоен уникальный идентификатор: %d\n", newId);
      saveToFile(node, FILE_NAME);
      break;
    }
    case 3:
    {
      id = getInt("Введите идентификатор для поиска: ");
      TreeNode *found = search(node, id);
      if (found)
      {
        printf("Найдено -> [идентификатор: %d] ФИО: %s %s %s | Паспорт: %s\n",
               found->id,
               found->person.lastName,
               found->person.firstName,
               found->person.surName,
               found->person.passport);
      }
      else
      {
        printf("Запись с идентификатором %d не найдена.\n", id);
      }
      break;
    }
    case 4:
      id = getInt("Введите идентификатор для удаления: ");
      if (search(node, id))
      {
        node = deleteNode(node, id);
        printf("Запись с идентификатором %d удалена.\n", id);
        saveToFile(node, FILE_NAME);
      }
      else
      {
        printf("Запись с идентификатором %d не найдена.\n", id);
      }
      break;
    case 5:
      if (!node)
      {
        printf("Дерево пустое.\n");
      }
      else
      {
        printSuccessMessage("Список записей (по возрастанию идентификаторов):\n");
        printInOrder(node);

        printSuccessMessage("Структура дерева:\n");
        printTreeVisual(node);
      }
      break;
    case 6:
      if (deleteMaxInLeftSubtree(node))
      {
        saveToFile(node, FILE_NAME);
      }
      break;
    case 7:
      saveToFile(node, FILE_NAME);
      break;
    case 8:
      node = addRandomRecords(node, 10);
      break;
    case 0:
      break;
    default:
      printf("Неверный пункт меню.\n");
    }
  } while (choice != 0);

  freeTree(node);
  printf("Память дерева очищена.\n");
}
