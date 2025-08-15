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

void bfsWithHistory(int startNode, int goalNode) {
    int queue[MAX_VERTICES];
    int front = -1, rear = -1;
    int visited[MAX_VERTICES];
    int parent[MAX_VERTICES];
    memset(visited, 0, sizeof(visited));
    memset(parent, -1, sizeof(parent));

    visited[startNode] = 1;
    queue[++rear] = startNode;

    printf("--- BFS + History ---\n");
    while (front != rear) {
        int currentNode = queue[++front];
        printf("Exploring node %c\n", nodeNames[currentNode]);

        if (currentNode == goalNode) {
            printf("Shortest path found: ");
            int path[MAX_PATH_LENGTH];
            int pathIndex = 0;
            int temp = goalNode;
            while (temp != -1) {
                path[pathIndex++] = temp;
                temp = parent[temp];
            }
            for (int i = pathIndex - 1; i >= 0; i--) {
                printf("%c", nodeNames[path[i]]);
                if (i > 0) printf(" -> ");
            }
            printf("\n");
            return;
        }

        for (int neighbor = 0; neighbor < MAX_VERTICES; neighbor++) {
            if (adjacencyMatrix[currentNode][neighbor] == 1 && visited[neighbor] == 0) {
                visited[neighbor] = 1;
                parent[neighbor] = currentNode;
                queue[++rear] = neighbor;
            }
        }
    }
    printf("Goal not reachable.\n");
}

int main() {
    int startNode = 6;
    int goalNode = 5;
    bfsWithHistory(startNode, goalNode);
    return 0;
}