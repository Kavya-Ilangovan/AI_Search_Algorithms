#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#define MAX_VERTICES 7
#define MAX_PATH_LENGTH 7
#define BEAM_WIDTH 2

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

void beamSearchWithHistory(int startNode, int goalNode) {
    int queue[MAX_VERTICES];
    int front = -1, rear = -1;
    int visited[MAX_VERTICES];
    int parent[MAX_VERTICES];
    memset(visited, 0, sizeof(visited));
    memset(parent, -1, sizeof(parent));
    
    int neighbors[MAX_VERTICES];
    
    visited[startNode] = 1;
    queue[++rear] = startNode;
    
    printf("--- Beam Search with History (Beam Width: %d) ---\n", BEAM_WIDTH);
    
    while (front != rear) {
        int currentNode = queue[++front];
        printf("Exploring node %c with estimated cost to goal %d\n", nodeNames[currentNode], heuristicValues[currentNode]);
        
        if (currentNode == goalNode) {
            printf("Goal reached\n");
            printf("Shortest path found: ");
            int path[MAX_PATH_LENGTH];
            int pathIndex = 0;
            int temp = goalNode;
            int totalCost = 0;
            while (parent[temp] != -1) {
                totalCost += edgeCost[parent[temp]][temp];
                path[pathIndex++] = temp;
                temp = parent[temp];
            }
            path[pathIndex++] = startNode;
            
            printf("Total Cost: %d, Path: ", totalCost);
            for (int i = pathIndex - 1; i >= 0; i--) {
                printf("%c", nodeNames[path[i]]);
                if (i > 0) printf(" -> ");
            }
            printf("\n");
            return;
        }
        
        int neighborCount = 0;
        for (int neighbor = 0; neighbor < MAX_VERTICES; neighbor++) {
            if (adjacencyMatrix[currentNode][neighbor] == 1 && visited[neighbor] == 0) {
                neighbors[neighborCount++] = neighbor;
            }
        }
        
        for (int i = 0; i < neighborCount - 1; i++) {
            for (int j = 0; j < neighborCount - i - 1; j++) {
                if (heuristicValues[neighbors[j]] > heuristicValues[neighbors[j+1]]) {
                    int temp = neighbors[j];
                    neighbors[j] = neighbors[j+1];
                    neighbors[j+1] = temp;
                }
            }
        }
        
        for (int i = 0; i < neighborCount && i < BEAM_WIDTH; i++) {
            int bestNeighbor = neighbors[i];
            if (visited[bestNeighbor] == 0) {
                visited[bestNeighbor] = 1;
                parent[bestNeighbor] = currentNode;
                queue[++rear] = bestNeighbor;
            }
        }
    }
    
    printf("Goal not reachable within the beam.\n");
}

int main() {
    int startNode = 6;
    int goalNode = 5;
    beamSearchWithHistory(startNode, goalNode);
    return 0;
}