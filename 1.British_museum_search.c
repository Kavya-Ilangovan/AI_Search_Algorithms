#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_VERTICES 7
#define MAX_PATH_LENGTH 7

char nodeNames[MAX_VERTICES] = {'A', 'B', 'C', 'D', 'E', 'G', 'S'};

int adjacencyMatrix[MAX_VERTICES][MAX_VERTICES] = {
    {0, 1, 0, 1, 0, 0, 1},
    {1, 0, 1, 0, 0, 0, 1},
    {0, 1, 0, 0, 1, 0, 0},
    {1, 0, 0, 0, 0, 1, 0},
    {0, 0, 1, 0, 0, 0, 0},
    {0, 0, 0, 1, 0, 0, 0},
    {1, 1, 0, 0, 0, 0, 0}
};

void printPath(int path[], int pathIndex) {
    for (int i = 0; i < pathIndex; i++) {
        printf("%c -> ", nodeNames[path[i]]);
    }
    printf("%c\n", nodeNames[path[pathIndex]]);
}

void britishMuseumSearch(int startNode, int goalNode, int path[], int pathIndex, int visited[]) {
    visited[startNode] = 1;
    path[pathIndex] = startNode;
    
    printf("Exploring node %c\n", nodeNames[startNode]);

    if (startNode == goalNode) {
        printf("Path found: ");
        printPath(path, pathIndex);
    }

    for (int neighbor = 0; neighbor < MAX_VERTICES; neighbor++) {
        if (adjacencyMatrix[startNode][neighbor] == 1 && visited[neighbor] == 0) {
            britishMuseumSearch(neighbor, goalNode, path, pathIndex + 1, visited);
        }
    }
    visited[startNode] = 0;
}

int main() {
    int startNode = 6;
    int goalNode = 5;
    int path[MAX_PATH_LENGTH];
    int visited[MAX_VERTICES];
    memset(visited, 0, sizeof(visited));

    printf("--- British Museum Search ---\n");
    britishMuseumSearch(startNode, goalNode, path, 0, visited);
    printf("Exhaustive search complete.\n");
    return 0;
}