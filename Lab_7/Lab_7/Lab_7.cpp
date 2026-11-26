#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

typedef struct Node {
    int vertex;
    struct Node* next;
} Node;

void addEdgeToList(Node** adjList, int src, int dest) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->vertex = dest;
    newNode->next = NULL;

    if (adjList[src] == NULL) {
        adjList[src] = newNode;
    }
    else {
        Node* temp = adjList[src];
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

void DFS_Matrix_Recursive(int v, int n, int** G, int* NUM) {
    NUM[v] = 1;
    printf("%d ", v + 1);

    for (int i = 0; i < n; i++) {
        if (G[v][i] == 1 && NUM[i] == 0) {
            DFS_Matrix_Recursive(i, n, G, NUM);
        }
    }
}

void DFS_List_Recursive(int v, Node** adjList, int* NUM) {
    NUM[v] = 1;
    printf("%d ", v + 1);

    Node* temp = adjList[v];
    while (temp != NULL) {
        int neighbor = temp->vertex;
        if (NUM[neighbor] == 0) {
            DFS_List_Recursive(neighbor, adjList, NUM);
        }
        temp = temp->next;
    }
}

void DFS_Matrix_Iterative(int start_v, int n, int** G, int* NUM) {
    int* stack = (int*)malloc(n * n * sizeof(int));
    int top = -1;

    stack[++top] = start_v;

    while (top >= 0) {
        int v = stack[top--];

        if (NUM[v] == 0) {
            NUM[v] = 1;
            printf("%d ", v + 1);

            for (int i = n - 1; i >= 0; i--) {
                if (G[v][i] == 1 && NUM[i] == 0) {
                    stack[++top] = i;
                }
            }
        }
    }

    free(stack);
}

int main() {
    setlocale(LC_ALL, "Russian");
    setlocale(LC_NUMERIC, "C");
    srand((unsigned int)time(NULL));

    int n, start_v;
    double prob;

    printf("Введите количество вершин графа: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Ошибка: количество вершин должно быть положительным числом.\n");
        return 1;
    }

    printf("Введите вероятность появления ребра (от 0.0 до 1.0): ");
    if (scanf("%lf", &prob) != 1 || prob < 0.0 || prob > 1.0) {
        printf("Ошибка: вероятность должна быть в диапазоне от 0.0 до 1.0.\n");
        return 1;
    }

    int** G = (int**)malloc(n * sizeof(int*));
    for (int i = 0; i < n; i++) {
        G[i] = (int*)calloc(n, sizeof(int));
    }

    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            double r = (double)rand() / RAND_MAX;
            int edge = (r < prob) ? 1 : 0;
            G[i][j] = edge;
            G[j][i] = edge;
        }
    }

    printf("\nМатрица смежности графа G:\n");
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%d ", G[i][j]);
        }
        printf("\n");
    }

    printf("\nВведите стартовую вершину (1-%d): ", n);
    if (scanf("%d", &start_v) != 1 || start_v < 1 || start_v > n) {
        printf("Ошибка: некорректный номер стартовой вершины.\n");
        return 1;
    }
    start_v--;

    int* NUM = (int*)calloc(n, sizeof(int));

    printf("\n1. Обход в глубину (матрица, рекурсивно): ");
    DFS_Matrix_Recursive(start_v, n, G, NUM);
    for (int v = 0; v < n; v++) {
        if (NUM[v] == 0) {
            DFS_Matrix_Recursive(v, n, G, NUM);
        }
    }
    printf("\n");

    Node** adjList = (Node**)calloc(n, sizeof(Node*));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (G[i][j] == 1) {
                addEdgeToList(adjList, i, j);
            }
        }
    }

    printf("\nСписки смежности графа G:\n");
    for (int i = 0; i < n; i++) {
        printf("%d: ", i + 1);
        Node* temp = adjList[i];
        while (temp != NULL) {
            printf("%d ", temp->vertex + 1);
            temp = temp->next;
        }
        printf("\n");
    }

    for (int i = 0; i < n; i++) NUM[i] = 0;

    printf("\n2. [Задание 1.3] Обход в глубину (списки смежности): ");
    DFS_List_Recursive(start_v, adjList, NUM);
    for (int v = 0; v < n; v++) {
        if (NUM[v] == 0) {
            DFS_List_Recursive(v, adjList, NUM);
        }
    }
    printf("\n");

    for (int i = 0; i < n; i++) NUM[i] = 0;

    printf("3. [Задание 2] Обход в глубину (матрица, нерекурсивно): ");
    DFS_Matrix_Iterative(start_v, n, G, NUM);
    for (int v = 0; v < n; v++) {
        if (NUM[v] == 0) {
            DFS_Matrix_Iterative(v, n, G, NUM);
        }
    }
    printf("\n");

    for (int i = 0; i < n; i++) {
        free(G[i]);
        Node* curr = adjList[i];
        while (curr != NULL) {
            Node* next = curr->next;
            free(curr);
            curr = next;
        }
    }
    free(G);
    free(adjList);
    free(NUM);

    return 0;
}
