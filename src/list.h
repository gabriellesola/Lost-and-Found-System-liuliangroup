#ifndef LIST_H
#define LIST_H
#include "item.h"

// 需编写函数声明
void insertNode(Node*& head, Item& newData); //插入一条新数据到链表尾
void deleteNode(Node*& head, int id); //根据编号删除一条数据
void freeList(Node* head); //释放整条链表的内存
//需要额外用到的函数
Node* findNodeById(Node* head, int id);

#endif