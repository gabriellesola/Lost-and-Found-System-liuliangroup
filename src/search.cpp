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

Node* findNodeByName(Node* head, string name)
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
