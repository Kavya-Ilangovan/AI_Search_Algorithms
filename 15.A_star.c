#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#define MAX_VERTICES 7
#define MAX_PQ_SIZE 100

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

typedef struct {
    int node;
    int cost;
    int totalEstimatedCost;
    int parent;
} PQNode;

PQNode pQueue[MAX_PQ_SIZE];
int pqSize = 0;

void swap(PQNode* a, PQNode* b) {
    PQNode temp = *a;
    *a = *b;
    *b = temp;
}

void enqueue(int node, int cost, int totalEstimatedCost, int parent) {
    pQueue[pqSize].node = node;
    pQueue[pqSize].cost = cost;
    pQueue[pqSize].totalEstimatedCost = totalEstimatedCost;
    pQueue[pqSize].parent = parent;
    int current = pqSize;
    pqSize++;
    while (current > 0 && pQueue[current].totalEstimatedCost < pQueue[(current - 1) / 2].totalEstimatedCost) {
        swap(&pQueue[current], &pQueue[(current - 1) / 2]);
        current = (current - 1) / 2;
    }
}

PQNode dequeue() {
    PQNode item = pQueue[0];
    pQueue[0] = pQueue[--pqSize];
    int current = 0;
    while (1) {
        int left = 2 * current + 1;
        int right = 2 * current + 2;
        int smallest = current;
        if (left < pqSize && pQueue[left].totalEstimatedCost < pQueue[smallest].totalEstimatedCost) {
            smallest = left;
        }
        if (right < pqSize && pQueue[right].totalEstimatedCost < pQueue[smallest].totalEstimatedCost) {
            smallest = right;
        }
        if (smallest != current) {
            swap(&pQueue[current], &pQueue[smallest]);
            current = smallest;
        } else {
            break;
        }
    }
    return item;
}

int isPQEmpty() {
    return pqSize == 0;
}

void printPath(int parent[], int goalNode) {
    int path[MAX_VERTICES];
    int pathIndex = 0;
    int temp = goalNode;
    while(temp != -1) {
        path[pathIndex++] = temp;
        temp = parent[temp];
    }
    for (int i = pathIndex - 1; i >= 0; i--) {
        printf("%c", nodeNames[path[i]]);
        if (i > 0) printf(" -> ");
    }
    printf("\n");
}

int aStarSearch(int startNode, int goalNode, int oracleCost) {
    int parent[MAX_VERTICES];
    int costs[MAX_VERTICES];
    
    for (int i = 0; i < MAX_VERTICES; i++) {
        costs[i] = INT_MAX;
        parent[i] = -1;
    }

    costs[startNode] = 0;
    enqueue(startNode, 0, heuristicValues[startNode], -1);
    
    printf("--- A* Search with Oracle Cost %d ---\n", oracleCost);
    
    while(!isPQEmpty()) {
        PQNode current = dequeue();
        int currentNode = current.node;
        
        printf("Exploring node %c with cost from start %d, estimated cost to goal %d, and total estimated cost %d\n", nodeNames[currentNode], current.cost, heuristicValues[currentNode], current.totalEstimatedCost);

        if (currentNode == goalNode) {
            printf("Optimal path found\nTotal Cost: %d. Path: ", current.cost);
            printPath(parent, currentNode);
            return 1;
        }
        
        if (current.cost > oracleCost) {
            printf("Pruning branch from %c: cost %d exceeds Oracle's cost %d.\n", nodeNames[currentNode], current.cost, oracleCost);
            continue;
        }

        for (int neighbor = 0; neighbor < MAX_VERTICES; neighbor++) {
            if (adjacencyMatrix[currentNode][neighbor] == 1) {
                int newCost = current.cost + edgeCost[currentNode][neighbor];
                if (newCost < costs[neighbor]) {
                    costs[neighbor] = newCost;
                    parent[neighbor] = currentNode;
                    int f_value = newCost + heuristicValues[neighbor];
                    enqueue(neighbor, newCost, f_value, currentNode);
                }
            }
        }
    }
    return 0;
}

int main() {
    int startNode = 6;
    int goalNode = 5;
    int oracleCost = 11;
    
    printf("--- A* ---\n");
    if (aStarSearch(startNode, goalNode, oracleCost) == 0) {
        printf("\nInitial search failed. Redefining Oracle cost to 17.\n");
        oracleCost = 17;
        aStarSearch(startNode, goalNode, oracleCost);
    }
    return 0;
}