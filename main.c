#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <stdbool.h>

#define MAX_V 20
#define INF 999999

typedef struct {
    int path[MAX_V];
    int length;
    int weight;
} PathInfo;

int adj[MAX_V][MAX_V];
int V;
PathInfo allPaths[1000];
int pathsCount = 0;


int comparePaths(const void *a, const void *b) {
    PathInfo *p1 = (PathInfo *)a;
    PathInfo *p2 = (PathInfo *)b;
    return p1->weight - p2->weight;
}

// --- DFS для поиска всех путей ---
void findPathsDFS(int u, int destination, bool visited[], int path[], int pathIndex, int currentWeight) {
    visited[u] = true;
    path[pathIndex] = u;
    pathIndex++;

    if (u == destination) {
        // Сохраняем путь в глобальный массив
        for (int i = 0; i < pathIndex; i++) {
            allPaths[pathsCount].path[i] = path[i];
        }
        allPaths[pathsCount].length = pathIndex;
        allPaths[pathsCount].weight = currentWeight;
        pathsCount++;
    } else {
        // Если не достигли, идем к соседям
        for (int v = 0; v < V; v++) {
            // Если есть ребро и вершина не посещена
            if (adj[u][v] != INF && !visited[v]) {
                findPathsDFS(v, destination, visited, path, pathIndex, currentWeight + adj[u][v]);
            }
        }
    }
    
    visited[u] = false;
    pathIndex--;
}

// --- Алгоритм Флойд-Уоршелла для поиска центра графа ---
void findGraphCenter(void) {
    int dist[MAX_V][MAX_V];

    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            if (i == j) dist[i][j] = 0;
            else dist[i][j] = adj[i][j];
        }
    }

    // Алгоритм Флойда-Уоршелла
    for (int k = 0; k < V; k++) {
        for (int i = 0; i < V; i++) {
            for (int j = 0; j < V; j++) {
                if (dist[i][k] != INF && dist[k][j] != INF && dist[i][k] + dist[k][j] < dist[i][j]) {
                    dist[i][j] = dist[i][k] + dist[k][j];
                }
            }
        }
    }

    // Поиск эксцентриситета для каждой вершины
    // Эксцентриситет вершины v - это макс. расстояние от v до любой другой вершины
    int eccentricities[MAX_V];
    int minEccentricity = INF;

    printf("\n--- Анализ центра графа ---\n");
    for (int i = 0; i < V; i++) {
        int maxDist = 0;
        for (int j = 0; j < V; j++) {
            if (dist[i][j] == INF) {
                maxDist = INF;
                break;
            }
            if (dist[i][j] > maxDist) {
                maxDist = dist[i][j];
            }
        }
        eccentricities[i] = maxDist;
        if (maxDist < minEccentricity) {
            minEccentricity = maxDist;
        }
        if (maxDist == INF)
            printf("Вершина %d: Эксцентриситет = бесконечность\n", i);
        else
            printf("Вершина %d: Эксцентриситет = %d\n", i, maxDist);
    }

    printf("Центр(ы) графа (вершины с мин. эксцентриситетом): ");
    bool found = false;
    for (int i = 0; i < V; i++) {
        if (eccentricities[i] == minEccentricity && minEccentricity != INF) {
            printf("%d ", i);
            found = true;
        }
    }
    if (!found) printf("нету");
    printf("\n");
}

int main(void) {
    int edges, startNode, endNode;
    int u, v, w;

    printf("Введите количество вершин в графе: ");
    scanf("%d", &V);

    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            adj[i][j] = INF;
        }
    }

    printf("Введите количество ребер: ");
    scanf("%d", &edges);

    printf("Введите ребра в формате: Источник Назначение Вес\n");
    printf("(Пример: 0 1 5)\n");
    for (int i = 0; i < edges; i++) {
        scanf("%d %d %d", &u, &v, &w);
        adj[u][v] = w;
    }

    printf("Укажите вершину-источник: ");
    scanf("%d", &startNode);
    printf("Укажите результирующую вершину: ");
    scanf("%d", &endNode);

    // Часть 1: Поиск путей
    bool visited[MAX_V];
    int path[MAX_V];
    for (int i=0; i < V; i++) visited[i] = false;

    findPathsDFS(startNode, endNode, visited, path, 0, 0);

    if (pathsCount == 0) {
        printf("\nПути между вершинами %d и %d не найдены.\n", startNode, endNode);
    } else {
        // Сортировка путей по возрастанию веса
        qsort(allPaths, pathsCount, sizeof(PathInfo), comparePaths);

        printf("\n--- Результаты поиска путей ---\n");
        
        // 1. Кратчайший путь (первый после сортировки)
        printf("Кратчайший путь: ");
        for (int i = 0; i < allPaths[0].length; i++)
            printf("%d%s", allPaths[0].path[i], (i < allPaths[0].length - 1) ? "->" : "");
        printf(" (Вес: %d)\n", allPaths[0].weight);

        // 2. Самый длинный путь (последний после сортировки)
        printf("Самый длинный путь: ");
        int last = pathsCount - 1;
        for (int i = 0; i < allPaths[last].length; i++)
            printf("%d%s", allPaths[last].path[i], (i < allPaths[last].length - 1) ? "->" : "");
        printf(" (Вес: %d)\n", allPaths[last].weight);

        // 3. Все пути по возрастанию
        printf("\nВсе пути между %d и %d (по возрастанию):\n", startNode, endNode);
        for (int k = 0; k < pathsCount; k++) {
            printf("%d) ", k + 1);
            for (int i = 0; i < allPaths[k].length; i++) {
                printf("%d%s", allPaths[k].path[i], (i < allPaths[k].length - 1) ? "->" : "");
            }
            printf(" | Вес: %d\n", allPaths[k].weight);
        }
    }

    // Часть 2: Центр графа
    findGraphCenter();

    return 0;
}
