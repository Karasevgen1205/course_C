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

static TreeNode *search(TreeNode *root, int id)
{
  if (root == NULL || root->id == id)
  {
    return root;
  }

  if (id < root->id)
  {
    return search(root->left, id);
  }

  return search(root->right, id);
}

static int generateUniqueId(TreeNode *root)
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
  } while (search(root, newId) != NULL);

  return newId;
}

static TreeNode *insert(TreeNode *root, int id, User person)
{
  if (root == NULL)
  {
    return createNode(id, person);
  }

  if (id < root->id)
  {
    root->left = insert(root->left, id, person);
  }
  else if (id > root->id)
  {
    root->right = insert(root->right, id, person);
  }

  return root;
}

static void saveNodePreOrder(TreeNode *root, FILE *file)
{
  if (root == NULL)
  {
    return;
  }

  fprintf(file, "%d;%s;%s;%s;%s\n",
          root->id,
          root->person.lastName,
          root->person.firstName,
          root->person.surName,
          root->person.passport);

  saveNodePreOrder(root->left, file);
  saveNodePreOrder(root->right, file);
}

static void saveToFile(TreeNode *root, const char *filename)
{
  FILE *file = fopen(filename, "w");

  if (!file)
  {
    printErrorMessage("Ошибка открытия файла для записи.\n");
    return;
  }

  saveNodePreOrder(root, file);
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

  TreeNode *root = NULL;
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

      root = insert(root, id, user);
    }
  }

  fclose(file);
  printSuccessMessage("Данные успешно загружены из файла.\n");
  return root;
}

static TreeNode *findMin(TreeNode *root)
{
  while (root && root->left != NULL)
  {
    root = root->left;
  }

  return root;
}

static TreeNode *deleteNode(TreeNode *root, int id)
{
  if (root == NULL)
  {
    return NULL;
  }

  if (id < root->id)
  {
    root->left = deleteNode(root->left, id);
  }
  else if (id > root->id)
  {
    root->right = deleteNode(root->right, id);
  }
  else
  {
    if (root->left == NULL)
    {
      TreeNode *temp = root->right;
      free(root);

      return temp;
    }
    else if (root->right == NULL)
    {
      TreeNode *temp = root->left;
      free(root);

      return temp;
    }
    TreeNode *temp = findMin(root->right);
    root->id = temp->id;
    root->person = temp->person;
    root->right = deleteNode(root->right, temp->id);
  }

  return root;
}

static void freeTree(TreeNode *root)
{
  if (root == NULL)
  {
    return;
  }

  freeTree(root->left);
  freeTree(root->right);
  free(root);
}

static int deleteMaxInLeftSubtree(TreeNode *root)
{
  if (root == NULL || root->left == NULL)
  {
    printErrorMessage("Левое поддерево отсутствует.\n");
    return 0;
  }

  TreeNode *parent = root;
  TreeNode *current = root->left;

  while (current->right != NULL)
  {
    parent = current;
    current = current->right;
  }

  if (parent == root)
  {
    parent->left = NULL;
  }
  else
  {
    parent->right = NULL;
  }

  printf("Удален узел [ID: %d | %s %s %s | Паспорт: %s] и все его потомки.\n",
         current->id,
         current->person.lastName,
         current->person.firstName,
         current->person.surName,
         current->person.passport);
  freeTree(current);
  return 1;
}

static void printInOrder(TreeNode *root)
{
  if (root == NULL)
  {
    return;
  }

  printInOrder(root->left);
  printf("ID: %-9d | ФИО: %s %s %s | Паспорт: %s\n",
         root->id,
         root->person.lastName,
         root->person.firstName,
         root->person.surName,
         root->person.passport);
  printInOrder(root->right);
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

static void printTreeVisual(TreeNode *root)
{
  if (root == NULL)
  {
    return;
  }

  printf("[");
  printSuccessMessage("root");
  printf("] ");
  printf("[%d] %s %s %s (%s)\n",
         root->id,
         root->person.lastName,
         root->person.firstName,
         root->person.surName,
         root->person.passport);

  if (root->right != NULL && root->left != NULL)
  {
    printTreeBranches(root->right, "", 0, "Прав");
    printTreeBranches(root->left, "", 1, "Лев");
  }
  else if (root->right != NULL)
  {
    printTreeBranches(root->right, "", 1, "Прав");
  }
  else if (root->left != NULL)
  {
    printTreeBranches(root->left, "", 1, "Лев");
  }
}

static TreeNode *addRandomRecords(TreeNode *root, int count)
{
  const char *lastNames[] = {
      "Карась", "Петров", "Сидоров", "Козлов", "Новиков",
      "Морозов", "Волков", "Соколов", "Лебедев", "Егоров"};
  const char *firstNames[] = {
      "Евгений", "Дмитрий", "Максим", "Артем", "Иван",
      "Кирилл", "Михаил", "Даниил", "Егор", "Андрей"};
  const char *surNames[] = {
      "Михайлович", "Дмитриевич", "Сергеевич", "Андреевич", "Иванович",
      "Алексеевич", "Владимирович", "Николаевич", "Павлович", "Олегович"};
  const char *series[] = {"MP", "AB", "BM", "HB", "KH", "MC"};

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

    int newId = generateUniqueId(root);
    root = insert(root, newId, user);
  }

  printf("Успешно добавлено %d случайных записей!\n", count);
  return root;
}

void runTask2(void)
{
  TreeNode *root = NULL;
  int choice, id;

  do
  {
    printf("Меню (Дерево поиска):\n");
    printf("1. Загрузить данные из файла (%s)\n", FILE_NAME);
    printf("2. Добавить новую запись (ID присвоится автоматически)\n");
    printf("3. Поиск записи по ID\n");
    printf("4. Удалить запись по ID\n");
    printf("5. Вывод информации (таблица и структура дерева)\n");
    printf("6. Инд. задание: удалить max узел из левой ветви и его потомков\n");
    printf("7. Сохранить дерево в файл (%s)\n", FILE_NAME);
    printf("8. Добавить 10 случайных записей\n");
    printf("0. Вернуться в главное меню\n");
    choice = getInt("Выбор: ");

    switch (choice)
    {
    case 1:
      freeTree(root);
      root = loadFromFile(FILE_NAME);
      break;
    case 2:
    {
      User p;
      getString("Введите фамилию: ", p.lastName, sizeof(p.lastName));
      getString("Введите имя: ", p.firstName, sizeof(p.firstName));
      getString("Введите отчество: ", p.surName, sizeof(p.surName));
      getString("Введите номер паспорта: ", p.passport, sizeof(p.passport));

      int newId = generateUniqueId(root);
      root = insert(root, newId, p);
      printf("Запись добавлена! Присвоен уникальный ID: %d\n", newId);
      saveToFile(root, FILE_NAME);
      break;
    }
    case 3:
    {
      id = getInt("Введите ID для поиска: ");
      TreeNode *found = search(root, id);
      if (found)
      {
        printf("Найдено -> [ID: %d] ФИО: %s %s %s | Паспорт: %s\n",
               found->id,
               found->person.lastName,
               found->person.firstName,
               found->person.surName,
               found->person.passport);
      }
      else
      {
        printf("Запись с ID %d не найдена.\n", id);
      }
      break;
    }
    case 4:
      id = getInt("Введите ID для удаления: ");
      if (search(root, id))
      {
        root = deleteNode(root, id);
        printf("Запись с ID %d удалена.\n", id);
        saveToFile(root, FILE_NAME);
      }
      else
      {
        printf("Запись с ID %d не найдена.\n", id);
      }
      break;
    case 5:
      if (!root)
      {
        printf("Дерево пустое.\n");
      }
      else
      {
        printSuccessMessage("Список записей (по возрастанию ID):\n");
        printInOrder(root);

        printSuccessMessage("Структура дерева:\n");
        printTreeVisual(root);
      }
      break;
    case 6:
      if (deleteMaxInLeftSubtree(root))
      {
        saveToFile(root, FILE_NAME);
      }
      break;
    case 7:
      saveToFile(root, FILE_NAME);
      break;
    case 8:
      root = addRandomRecords(root, 10);
      break;
    case 0:
      break;
    default:
      printf("Неверный пункт меню.\n");
    }
  } while (choice != 0);

  freeTree(root);
  printf("Память дерева очищена.\n");
}
