#include <stdio.h>
#include <stdlib.h>
#include <float.h>
#include <stdbool.h>
#include <string.h>
#include "simulation.h"
#include "blockchain.h"

// Helper function for Dijkstra's algorithm
int minDistance(double dist[], bool visited[], int n) {
    double min = DBL_MAX;
    int min_index = -1;
    for (int v = 0; v < n; v++) {
        if (!visited[v] && dist[v] <= min) {
            min = dist[v];
            min_index = v;
        }
    }
    return min_index;
}

// Main Dijkstra's algorithm implementation with blockchain logging
void findShortestPath(Graph* graph, int src, int dest, Block** blockchainTail) {
    int n = graph->numNodes;
    double dist[n];
    bool visited[n];
    int parent[n];

    // Initialize arrays
    for (int i = 0; i < n; i++) {
        dist[i] = DBL_MAX;
        visited[i] = false;
        parent[i] = -1;
    }

    dist[src] = 0.0;

    // Dijkstra's algorithm main loop
    for (int count = 0; count < n - 1; count++) {
        int u = minDistance(dist, visited, n);
        if (u == -1) break;
        visited[u] = true;

        // Update distances for all adjacent vertices
        Edge* e = graph->nodes[u].edges;
        while (e != NULL) {
            int v = e->dest;
            double cost = e->base_cost + e->load;  // Base cost + current load
            if (!visited[v] && dist[u] + cost < dist[v]) {
                dist[v] = dist[u] + cost;
                parent[v] = u;
            }
            e = e->next;
        }
    }

    // Display shortest path result
    printf("\n📍 Shortest path from %s to %s: ", graph->nodes[src].name, graph->nodes[dest].name);

    if (dist[dest] == DBL_MAX) {
        printf("No path exists.\n");

        // Log failure to blockchain
        char log[256];
        snprintf(log, sizeof(log), "ROUTE_FAIL src=%d dest=%d", src, dest);
        *blockchainTail = addBlock(*blockchainTail, log);
        return;
    }

    // Reconstruct path
    int path[100];
    int idx = 0;
    for (int v = dest; v != -1; v = parent[v]) {
        path[idx++] = v;
    }

    // Print path
    for (int i = idx - 1; i >= 0; i--) {
        printf("%s", graph->nodes[path[i]].name);
        if (i != 0) printf(" -> ");
    }
    printf("\nTotal cost: %.2f\n", dist[dest]);

    // Log successful route to blockchain
    char log[256];
    snprintf(log, sizeof(log), "ROUTE src=%s dest=%s path=",
             graph->nodes[src].name, graph->nodes[dest].name);

    // Build path string
    char pathStr[100] = "";
    for (int i = idx - 1; i >= 0; i--) {
        strcat(pathStr, graph->nodes[path[i]].name);
        if (i > 0) strcat(pathStr, "-");
    }

    strcat(log, pathStr);

    // Add cost information
    char costStr[50];
    snprintf(costStr, sizeof(costStr), " cost=%.2f", dist[dest]);
    strcat(log, costStr);

    // Add to blockchain
    *blockchainTail = addBlock(*blockchainTail, log);
}
