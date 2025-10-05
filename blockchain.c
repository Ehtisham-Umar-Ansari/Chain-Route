#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "blockchain.h"

// Simple SHA-256 simulation (for demo - in real project use OpenSSL)
void simpleHash(const char* input, char output[HASH_SIZE]) {
    // This is a simplified hash for demonstration
    // In real implementation, use OpenSSL's SHA256
    unsigned long hash = 5381;
    int c;

    while ((c = *input++)) {
        hash = ((hash << 5) + hash) + c; // hash * 33 + c
    }

    snprintf(output, HASH_SIZE, "%064lx", hash);
}

char* calculateBlockHash(Block* block) {
    char input[512];
    snprintf(input, sizeof(input), "%d%ld%s%s",
             block->index, block->timestamp, block->data, block->previousHash);

    simpleHash(input, block->hash);
    return block->hash;
}

Block* createGenesisBlock() {
    Block* genesis = (Block*)malloc(sizeof(Block));
    genesis->index = 0;
    genesis->timestamp = time(NULL);
    strcpy(genesis->data, "Genesis Block - RouteChain Network Ledger");
    strcpy(genesis->previousHash, "0");
    genesis->next = NULL;

    calculateBlockHash(genesis);
    return genesis;
}

Block* addBlock(Block* tail, const char* data) {
    if (tail == NULL) {
        printf("Error: Cannot add to NULL tail\n");
        return NULL;
    }

    Block* newBlock = (Block*)malloc(sizeof(Block));
    newBlock->index = tail->index + 1;
    newBlock->timestamp = time(NULL);
    strncpy(newBlock->data, data, sizeof(newBlock->data) - 1);
    newBlock->data[sizeof(newBlock->data) - 1] = '\0';
    strcpy(newBlock->previousHash, tail->hash);
    newBlock->next = NULL;

    calculateBlockHash(newBlock);
    tail->next = newBlock;

    printf("📝 Added Block #%d to ledger: %s\n", newBlock->index, data);
    return newBlock;
}

int isValidChain(Block* head) {
    if (head == NULL) return 1;

    Block* current = head;
    char calculatedHash[HASH_SIZE];

    while (current->next != NULL) {
        Block* next = current->next;

        // Verify current block's hash
        char input[512];
        snprintf(input, sizeof(input), "%d%ld%s%s",
                 current->index, current->timestamp, current->data, current->previousHash);
        simpleHash(input, calculatedHash);

        if (strcmp(current->hash, calculatedHash) != 0) {
            printf("❌ Invalid hash in block %d!\n", current->index);
            return 0;
        }

        // Verify link to next block
        if (strcmp(next->previousHash, current->hash) != 0) {
            printf("❌ Broken chain between block %d and %d!\n", current->index, next->index);
            return 0;
        }

        current = current->next;
    }

    printf("✅ Blockchain validation passed!\n");
    return 1;
}

void printBlockchain(Block* head) {
    printf("\n=== ROUTING DECISION LEDGER ===\n");
    Block* current = head;

    while (current != NULL) {
        printf("Block #%d [%s]\n", current->index, ctime(&current->timestamp));
        printf("  Data: %s\n", current->data);
        printf("  Prev Hash: %.8s...\n", current->previousHash);
        printf("  Hash: %.8s...\n", current->hash);
        printf("  --------------------\n");
        current = current->next;
    }
}

void freeBlockchain(Block* head) {
    Block* current = head;
    while (current != NULL) {
        Block* next = current->next;
        free(current);
        current = next;
    }
}
