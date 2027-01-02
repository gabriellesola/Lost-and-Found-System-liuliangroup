#ifndef FILE_H
#define FILE_H
#include "item.h"

void loadFromFile(Node*& head, string filename);
void saveToFile(Node* head, string filename);

//辅助函数声明
void clearList(Node* &head);//清空链表，释放内存并将头指针置为空

#endif