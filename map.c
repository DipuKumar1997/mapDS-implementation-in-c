/**
 * 
 * This project  implemntat map data structure  using the linked list 
 * if the colloison happen it follow the linear probing to avoid it 
 * also i implement it usig the dj2 algorithm for hashing to avoid the same hash in any case
 * Authour Dipu Kumar <dk95074450@gmail.com>
 * 
 * TODO: implement the quadratic probing with the bianry search 
 */
#include <stdio.h>
#include <stdlib.h>
#include<string.h>
#include"map.h"
/* ====================== FOR HISTORICAL REFES ===========================
typedef struct
{
    char* key;
    int value;
}node;

typedef struct  {
  node** n;
  node ** next;
}map_node_t;

typedef struct
{
   int capacity;
   int size;
   map_node_t mapNode;
   int hash_value;// unique using the dj2 algorithm 5182
} HashTable;
====================== FOR HISTORICAL REFES ===========================*/

struct node 
{
    char *key;
    int value;
    struct node *next; // Point to the next node in case of collision
};

struct HashTable
{
    int capacity;
    node **buckets; // Array of pointers to nodes
};

unsigned long hash(char *str)
{
    unsigned long hash = 5381; // djb2
    int c;
    while ((c = *str++))
        hash = ((hash << 5) + hash) + c;
    return hash;
}
HashTable *createTable(int capacity)
{
    HashTable *h = malloc(sizeof(HashTable));
    h->capacity = capacity;
    h->buckets = malloc(capacity * sizeof(node *));
    for (int i = 0; i < capacity; i++)
        h->buckets[i] = NULL;
    return h;
}
void freeW(HashTable* h){
     if (h == NULL) return;
    for (int  i = 0; i < h->capacity; i++)
    {
       node * n = h->buckets[i];
       while (n!=NULL)
       {
        node *temp = n;    
        n = n->next;       
        free(temp); 
       }
    }
    free(h->buckets);
    free(h);
}
void addAKeyAndValueOLd(HashTable** h ,char * key , int value);
void addAKeyAndValue(HashTable *h, char *key, int value)
{
    //printf(" hash of %s is %ld \n", key, hash(key));
    int index = hash(key) % h->capacity;//fix the boundry 
    //printf(" index is %d \n", index);

    node *newNode = malloc(sizeof(node));
   // newNode->key = key; // strdup(key)
    newNode->key = strdup(key);
    newNode->value = value;
    // Insert at the beginning of the linked list
    newNode->next = h->buckets[index];
    h->buckets[index] = newNode;
}

//====================== FOR HISTOICAL REFS ============================
//        How the thought process goes to the final solution 
//=======================================================================
//     struct StructureName arrayName[arraySize];
//     HashTable* h [100] = (HashTable*)malloc(100);
//     HashTable** h = (HashTable**)malloc(100 * sizeof(HashTable*));
//     //for(int i=0; i<100; i++) h[i] = NULL;
//     //printf(h[0]);
//     h[0] = (HashTable*)malloc(sizeof(HashTable));
//     printf("%p\n", (void*)h[0]);
//     addAKeyAndValue(h,"ram",12);

void printmap(HashTable *t)
{
    for (int i = 0; i < t->capacity; i++)
    {
        if (t->buckets != NULL)
        {
            // printf("index is %d \n",i);
            //char *c = t->buckets[i]->key;
            //int actualIndex = hash(c) % t->capacity;
            node *n = t->buckets[i];
            while (n != NULL) // untill not finished with all its neighout of t->buckets[autalIndex]
            {
                printf(" {%s : %d at %d}\n", n->key, n->value,i);
                n=n->next;
            }
        }
    }
    printf("\n");
}
void main(void)
{
    //take the inital capcaity  and store in the t->capacity instance
    HashTable *myMap = createTable(10);
    addAKeyAndValue(myMap, "ram", 12);
    addAKeyAndValue(myMap, "ram", 13);
    addAKeyAndValue(myMap, "shyam", 25);
    addAKeyAndValue(myMap, "hari", 30);

    // print whole the map
    printmap(myMap);

    //=========== TESTING =====================================
    // unsigned int index = hash("ram") % myMap->capacity;
    // printf("Key 'ram' is stored at bucket: %d\n", index);

    // if (myMap->buckets[index] != NULL) {
    //  printf("Value at that bucket: %d\n", myMap->buckets[index]->value);
    //}

    //  TODO: Free memory  ->complemted 
    //  it loop through buckets and free nodes, then free the table 
    freeW(myMap);
}