#ifndef SEARCH_H // 防止重复包含头文件(if not defined)
#define SEARCH_H // 定义头文件

#include "item.h"
#include <vector>

// 根据id查找，找到存入vector中，找不到返回空向量
vector<Node*> findNodeById(Node* head, int id);

// 根据物品名称查找，找到存入vector中，找不到返回空向量
vector<Node*> findNodeByName(Node* head, string name);

#endif // 结束#ifndef的条件范围


#include "search.h"

vector<Node*> findNodeById(Node* head, int id)
{
    vector<Node*> res;
    Node* p = head; // 定义指针p，指向链表的头节点
    while (p != nullptr) // 遍历链表，直到指针p为空
    {
        if (p->data.id == id) // 如果当前节点的id与目标id相等
        {
            res.push_back(p); // 将找到的节点加入结果向量
        }
        p = p->next; // 移动指针p到下一个节点
    }
    return res;
}

vector<Node*> findNodeByName(Node* head, string name)
{
    vector<Node*> res;
    Node* p = head; 
    while (p != nullptr)
    {
        if (p->data.name == name)
        {
            res.push_back(p); // 将找到的节点加入结果向量
        }
        p = p->next;
    }
    return res;
}
