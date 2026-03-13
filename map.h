#ifndef MAP_MH
#define MAP_MH
//=============FORWARD DECLAREATIONS=========
typedef struct node node;
typedef struct HashTable HashTable;
//=============FORWARD DECLAREATIONS=========
unsigned long hash(char *str);
HashTable *createTable(int capacity);
void freeW(HashTable* h);
void addAKeyAndValueOLd(HashTable** h ,char * key , int value);//not decalred in the mai.c file 
void addAKeyAndValue(HashTable *h, char *key, int value);
void printmap(HashTable *t);
#endif