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

int depthLimitedDFS(int startNode, int goalNode, int path[], int pathIndex, int visited[], int limit) {
    path[pathIndex] = startNode;
    if (startNode == goalNode) {
        printf("Path found (at depth %d): ", limit);
        printPath(path, pathIndex);
        return 1;
    }
    if (limit <= 0) return 0;
    
    visited[startNode] = 1;
    for (int neighbor = 0; neighbor < MAX_VERTICES; neighbor++) {
        if (adjacencyMatrix[startNode][neighbor] == 1 && visited[neighbor] == 0) {
            if (depthLimitedDFS(neighbor, goalNode, path, pathIndex + 1, visited, limit - 1)) {
                return 1;
            }
        }
    }
    return 0;
}

void iterativeDeepeningSearch(int startNode, int goalNode) {
    printf("--- DFS+BFS ---\n");
    for (int limit = 0; limit < MAX_VERTICES; limit++) {
        int visited[MAX_VERTICES];
        int path[MAX_PATH_LENGTH];
        memset(visited, 0, sizeof(visited));
        if (depthLimitedDFS(startNode, goalNode, path, 0, visited, limit)) {
            printf("Search completed.\n");
            return;
        }
    }
    printf("Goal not reachable.\n");
}

int main() {
    int startNode = 6;
    int goalNode = 5;
    iterativeDeepeningSearch(startNode, goalNode);
    return 0;
}