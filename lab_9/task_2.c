#include "task_2.h"
#include "utils.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct TreeNode
{
  int key;
  char info[128];
  struct TreeNode *left;
  struct TreeNode *right;
} TreeNode;

static TreeNode *createNode(int key, const char *info)
{
  TreeNode *node = (TreeNode *)malloc(sizeof(TreeNode));
  if (!node)
    return NULL;
  node->key = key;
  strncpy(node->info, info, sizeof(node->info) - 1);
  node->info[sizeof(node->info) - 1] = '\0';
  node->left = NULL;
  node->right = NULL;
  return node;
}

static TreeNode *insert(TreeNode *root, int key, const char *info)
{
  if (root == NULL)
    return createNode(key, info);

  if (key < root->key)
  {
    root->left = insert(root->left, key, info);
  }
  else if (key > root->key)
  {
    root->right = insert(root->right, key, info);
  }
  else
  {
    printf("Ключ %d уже существует! Запись обновлена.\n", key);
    strncpy(root->info, info, sizeof(root->info) - 1);
  }
  return root;
}

static TreeNode *loadFromFile(const char *filename)
{
  FILE *file = fopen(filename, "r");
  if (!file)
  {
    printf("Файл %s не найден.\n", filename);
    return NULL;
  }
  TreeNode *root = NULL;
  int key;
  char info[128];

  while (fscanf(file, "%d ", &key) == 1)
  {
    if (fgets(info, sizeof(info), file))
    {
      info[strcspn(info, "\r\n")] = '\0';
      root = insert(root, key, info);
    }
  }
  fclose(file);
  printf("Данные успешно загружены из файла %s.\n", filename);
  return root;
}

static TreeNode *search(TreeNode *root, int key)
{
  if (root == NULL || root->key == key)
    return root;
  if (key < root->key)
    return search(root->left, key);
  return search(root->right, key);
}

static TreeNode *findMin(TreeNode *root)
{
  while (root && root->left != NULL)
    root = root->left;
  return root;
}

static TreeNode *deleteNode(TreeNode *root, int key)
{
  if (root == NULL)
    return NULL;

  if (key < root->key)
  {
    root->left = deleteNode(root->left, key);
  }
  else if (key > root->key)
  {
    root->right = deleteNode(root->right, key);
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
    root->key = temp->key;
    strcpy(root->info, temp->info);
    root->right = deleteNode(root->right, temp->key);
  }
  return root;
}

static void freeTree(TreeNode *root)
{
  if (root == NULL)
    return;
  freeTree(root->left);
  freeTree(root->right);
  free(root);
}

static void deleteMaxInLeftSubtree(TreeNode *root)
{
  if (root == NULL || root->left == NULL)
  {
    printf("Левое поддерево отсутствует.\n");
    return;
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

  printf("Удален узел [%d: %s] и все его потомки.\n", current->key, current->info);
  freeTree(current);
}

static void printInOrder(TreeNode *root)
{
  if (root == NULL)
    return;
  printInOrder(root->left);
  printf("Ключ: %-5d | Инфо: %s\n", root->key, root->info);
  printInOrder(root->right);
}

static void printTreeVisual(TreeNode *root, int space)
{
  if (root == NULL)
    return;
  space += 5;
  printTreeVisual(root->right, space);
  printf("\n");
  for (int i = 5; i < space; i++)
    printf(" ");
  printf("%d (%s)\n", root->key, root->info);
  printTreeVisual(root->left, space);
}

static void initTestFile(const char *filename)
{
  FILE *test = fopen(filename, "r");
  if (!test)
  {
    test = fopen(filename, "w");
    if (test)
    {
      fprintf(test, "50 Иванов И.И. AB1234567\n");
      fprintf(test, "30 Петров П.П. MP7654321\n");
      fprintf(test, "70 Сидоров С.С. KH1122334\n");
      fprintf(test, "20 Козлов К.К. BM5544332\n");
      fprintf(test, "40 Смирнова А.С. BM9988776\n");
      fprintf(test, "35 Волков В.В. HB4433221\n");
      fclose(test);
    }
  }
  else
  {
    fclose(test);
  }
}

void runTask2(void)
{
  TreeNode *root = NULL;
  int choice, key;
  char info[128];

  initTestFile("data.txt");

  do
  {
    printf("\n--- МЕНЮ (Дерево поиска) ---\n");
    printf("1. Загрузить дерево из файла (data.txt)\n");
    printf("2. Добавить новую запись\n");
    printf("3. Поиск по ключу\n");
    printf("4. Удалить запись по ключу\n");
    printf("5. Вывод информации (таблица и структура)\n");
    printf("6. Инд. задание: удалить max узел из левой ветви и его потомков\n");
    printf("0. Вернуться в главное меню\n");
    choice = getInt("Выбор: ");

    switch (choice)
    {
    case 1:
      freeTree(root);
      root = loadFromFile("data.txt");
      break;
    case 2:
      key = getInt("Введите ключ (целое число): ");
      getString("Введите ФИО и паспорт: ", info, sizeof(info));
      root = insert(root, key, info);
      break;
    case 3:
      key = getInt("Введите ключ для поиска: ");
      TreeNode *found = search(root, key);
      if (found)
        printf("Найдено -> [%d]: %s\n", found->key, found->info);
      else
        printf("Запись с ключом %d не найдена.\n", key);
      break;
    case 4:
      key = getInt("Введите ключ для удаления: ");
      root = deleteNode(root, key);
      printf("Операция удаления выполнена.\n");
      break;
    case 5:
      if (!root)
      {
        printf("Дерево пустое.\n");
      }
      else
      {
        printf("\n--- Список записей ---\n");
        printInOrder(root);
        printf("\n--- Структура дерева ---");
        printTreeVisual(root, 0);
      }
      break;
    case 6:
      deleteMaxInLeftSubtree(root);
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
