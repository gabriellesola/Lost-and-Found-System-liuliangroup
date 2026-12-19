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

// 需编写函数声明
void insertNode(Node*& head, Item& newData); //插入一条新数据到链表尾
void deleteNode(Node*& head, int id); //根据编号删除一条数据
void freeList(Node* head); //释放整条链表的内存

//需要额外用到的函数
Node* findNodeById(Node* head, int id);


// 增加一条记录，采用尾插法
void insertNode(Node*& head, Item& newData) {

    // 检查编号是否重复
    if (findNodeById(head, newData.id) != NULL) {
        cout << "编号已存在，添加失败！" << endl;
        return;
    }
    
    // 创建新节点
    Node* newNode = new Node;

    if (newNode == NULL) {
        cout << "内存分配失败！" << endl;
        return;
    }

    newNode->data = newData;
    newNode->next = NULL;

    // 找到链表最后一个节点
    Node* p = head;

    while (p->next != NULL) {
        p = p->next;
    }

    // 插入新节点
    p->next = newNode;

    cout << "添加成功！" << endl;
    return;
}

