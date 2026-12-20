#ifndef FILE_H
#define FILE_H
#include "item.h"

void loadFromFile(Node*& head, string filename);
void saveToFile(Node* head, string filename);

#endif