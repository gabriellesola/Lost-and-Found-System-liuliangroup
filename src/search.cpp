#ifndef SEARCH_H // 防止重复包含头文件(if not defined)
#define SEARCH_H // 定义头文件

#include "item.h"

// 根据id查找，找到返回节点指针，找不到返回 nullptr
Node* findNodeById(Node* head, int id);

// 根据物品名称查找，找到返回节点指针，找不到返回 nullptr
Node* findNodeByName(Node* head, std::string name);

#endif // 结束#ifndef的条件范围


#include "search.h"
#include <string>

Node* findNodeById(Node* head, int id)
{
    Node* p = head; // 定义指针p，指向链表的头节点
    while (p != nullptr) // 遍历链表，直到指针p为空
    {
        if (p->data.id == id) // 如果当前节点的id与目标id相等
        {
            return p; //只返回节点
        }
        p = p->next; // 移动指针p到下一个节点
    }
    return nullptr;
}

Node* findNodeByName(Node* head, std::string name)
{
    Node* p = head; 
    while (p != nullptr)
    {
        if (p->data.name == name)
        {
            return p; //只返回节点
        }
        p = p->next;
    }
    return nullptr;
}
