#ifndef SEARCH_H
#define SEARCH_H
#include "item.h"

Node* findNodeById(Node* head, int id);
Node* findNodeByName(Node* head, string name);
void printOneItem(Item item);

#endif