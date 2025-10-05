#include <stdio.h>
#include "network.h"
#include "simulation.h"
#include "blockchain.h"

int main() {
    printf("=== RouteChain: Integrated Network + Blockchain Test ===\n");

    // Initialize blockchain
    Block* blockchain = createGenesisBlock();
    Block* tail = blockchain;

    // Create network
    Graph* g = createGraph(5);
    addEdge(g, 0, 1, 10.5);
    addEdge(g, 0, 2, 5.2);
    addEdge(g, 1, 3, 2.8);
    addEdge(g, 2, 3, 1.1);
    addEdge(g, 3, 4, 3.9);
    addEdge(g, 1, 4, 15.0);

    displayGraph(g);

    // Test multiple routes with blockchain logging
    printf("\n🚀 Testing Multiple Routes with Blockchain Logging:\n");

    findShortestPath(g, 0, 4, &tail);  // A -> E
    findShortestPath(g, 0, 3, &tail);  // A -> D
    findShortestPath(g, 1, 4, &tail);  // B -> E
    findShortestPath(g, 2, 4, &tail);  // C -> E

    // Display the blockchain ledger
    printBlockchain(blockchain);

    // Validate blockchain integrity
    printf("\n🔍 Validating Blockchain Integrity:\n");
    isValidChain(blockchain);

    // Cleanup
    freeGraph(g);
    freeBlockchain(blockchain);

    printf("\n✅ Phase 3 completed successfully!\n");
    printf("Network simulation + Blockchain integration working!\n");

    return 0;
}
