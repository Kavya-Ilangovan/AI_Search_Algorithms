#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#define MAX_VERTICES 7
#define MAX_PATH_LENGTH 7

char nodeNames[MAX_VERTICES] = {'A', 'B', 'C', 'D', 'E', 'G', 'S'};

int heuristicValues[MAX_VERTICES] = {7, 6, 7, 3, 4, 0, 6};

int adjacencyMatrix[MAX_VERTICES][MAX_VERTICES] = {
    {0, 1, 0, 1, 0, 0, 1},
    {1, 0, 1, 0, 0, 0, 1},
    {0, 1, 0, 0, 1, 0, 0},
    {1, 0, 0, 0, 0, 1, 0},
    {0, 0, 1, 0, 0, 0, 0},
    {0, 0, 0, 1, 0, 0, 0},
    {1, 1, 0, 0, 0, 0, 0}
};

int edgeCost[MAX_VERTICES][MAX_VERTICES] = {
    {0, 4, 0, 3, 0, 0, 3},
    {4, 0, 4, 0, 0, 0, 5},
    {0, 4, 0, 0, 6, 0, 0},
    {3, 0, 0, 0, 0, 5, 0},
    {0, 0, 6, 0, 0, 0, 0},
    {0, 0, 0, 5, 0, 0, 0},
    {3, 5, 0, 0, 0, 0, 0}
};

void printPath(int path[], int pathIndex, int totalCost) {
    printf("Path Cost: %d, Path: ", totalCost);
    for (int i = 0; i < pathIndex; i++) {
        printf("%c -> ", nodeNames[path[i]]);
    }
    printf("%c\n", nodeNames[path[pathIndex]]);
}

void hillClimbingWithHistory(int startNode, int goalNode) {
    int currentNode = startNode;
    int path[MAX_PATH_LENGTH];
    int pathIndex = 0;
    int visited[MAX_VERTICES];
    memset(visited, 0, sizeof(visited));
    int totalCost = 0;

    printf("--- Hill Climbing + History ---\n");
    printf("Starting search from node %c with estimated cost to goal %d\n", nodeNames[startNode], heuristicValues[startNode]);

    while (currentNode != goalNode) {
        path[pathIndex++] = currentNode;
        visited[currentNode] = 1;

        int bestNeighbor = -1;
        int lowestHeuristic = INT_MAX;
        
        for (int neighbor = 0; neighbor < MAX_VERTICES; neighbor++) {
            if (adjacencyMatrix[currentNode][neighbor] == 1 && visited[neighbor] == 0) {
                int h_value = heuristicValues[neighbor];
                printf("  - Considering neighbor %c with estimated cost to goal %d\n", nodeNames[neighbor], h_value);
                if (h_value < lowestHeuristic) {
                    lowestHeuristic = h_value;
                    bestNeighbor = neighbor;
                }
            }
        }
        
        if (bestNeighbor == -1 || lowestHeuristic >= heuristicValues[currentNode]) {
            printf("Stuck at a local maximum or dead end at node %c.\n", nodeNames[currentNode]);
            break;
        }

        totalCost += edgeCost[currentNode][bestNeighbor];
        currentNode = bestNeighbor;
    }

    if (currentNode == goalNode) {
        path[pathIndex++] = currentNode;
        printf("Goal reached! ");
        printPath(path, pathIndex - 1, totalCost);
    } else {
        printf("Failed to reach goal. Partial path: ");
        printPath(path, pathIndex - 1, totalCost);
    }
}

int main() {
    int startNode = 6;
    int goalNode = 5;
    hillClimbingWithHistory(startNode, goalNode);
    return 0;
}