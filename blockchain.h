#ifndef BLOCKCHAIN_H
#define BLOCKCHAIN_H

#include <time.h>

#define HASH_SIZE 65 // 64 hex chars + null terminator

typedef struct Block {
    int index;
    long timestamp;
    char data[256];        // Routing decision: "0->2->4 cost=9.20"
    char previousHash[HASH_SIZE];
    char hash[HASH_SIZE];
    struct Block* next;
} Block;


// ===== Blockchain Function Prototypes =====
Block* createGenesisBlock();
Block* addBlock(Block* tail, const char* data);
int isValidChain(Block* head);
void printBlockchain(Block* head);
void freeBlockchain(Block* head);
char* calculateBlockHash(Block* block);

#endif
