// item.h
#ifndef ITEM_H
#define ITEM_H
#include <iostream>
#include <string>
using namespace std;
// 失物招领记录
struct Item {
    int id;
    string type; //
    string name;
    string category;
    string description;
    string location;
    string date;
    string status;
    string contact;
    string remark;
};
// 单链表节点
struct Node {
    Item data;
    Node *next;
};
#endif