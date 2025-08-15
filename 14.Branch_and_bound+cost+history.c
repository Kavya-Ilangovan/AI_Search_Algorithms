#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#define MAX_VERTICES 7
#define MAX_PQ_SIZE 100
#define ORACLE_COST 11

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
    int parent;
} PQNode;

PQNode pQueue[MAX_PQ_SIZE];
int pqSize = 0;

void swap(PQNode* a, PQNode* b) {
    PQNode temp = *a;
    *a = *b;
    *b = temp;
}

void enqueue(int node, int cost, int parent) {
    pQueue[pqSize].node = node;
    pQueue[pqSize].cost = cost;
    pQueue[pqSize].parent = parent;
    int current = pqSize;
    pqSize++;
    while (current > 0 && pQueue[current].cost < pQueue[(current - 1) / 2].cost) {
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
        if (left < pqSize && pQueue[left].cost < pQueue[smallest].cost) {
            smallest = left;
        }
        if (right < pqSize && pQueue[right].cost < pQueue[smallest].cost) {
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

void printPath(int parent[], int goalNode, int pathCost) {
    int path[MAX_VERTICES];
    int pathIndex = 0;
    int temp = goalNode;
    while(temp != -1) {
        path[pathIndex++] = temp;
        temp = parent[temp];
    }
    printf("Total Cost: %d, Path: ", pathCost);
    for (int i = pathIndex - 1; i >= 0; i--) {
        printf("%c", nodeNames[path[i]]);
        if (i > 0) printf(" -> ");
    }
    printf("\n");
}

void branchAndBoundCostHistory(int startNode, int goalNode) {
    int parent[MAX_VERTICES];
    int costs[MAX_VERTICES];
    
    for (int i = 0; i < MAX_VERTICES; i++) {
        costs[i] = INT_MAX;
        parent[i] = -1;
    }

    costs[startNode] = 0;
    enqueue(startNode, 0, -1);
    
    printf("--- Branch and Bound + Cost + History ---\n");
    
    while(!isPQEmpty()) {
        PQNode current = dequeue();
        int currentNode = current.node;
        
        printf("Exploring node %c with cost from start %d\n", nodeNames[currentNode], current.cost);

        if (currentNode == goalNode) {
            printf("Optimal path found\n ");
            printPath(parent, currentNode, current.cost);
            return;
        }
        
        if (current.cost >= ORACLE_COST) {
            printf("Pruning branch from %c: cost %d exceeds Oracle's cost %d.\n", nodeNames[currentNode], current.cost, ORACLE_COST);
            continue;
        }

        for (int neighbor = 0; neighbor < MAX_VERTICES; neighbor++) {
            if (adjacencyMatrix[currentNode][neighbor] == 1) {
                int newCost = current.cost + edgeCost[currentNode][neighbor];
                if (newCost < costs[neighbor]) {
                    costs[neighbor] = newCost;
                    parent[neighbor] = currentNode;
                    enqueue(neighbor, newCost, currentNode);
                }
            }
        }
    }
    printf("Goal not reachable within the Oracle's cost bound.\n");
}

int main() {
    int startNode = 6;
    int goalNode = 5;
    branchAndBoundCostHistory(startNode, goalNode);
    return 0;
}