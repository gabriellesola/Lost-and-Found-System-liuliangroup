#include "search.h"
#include <iostream>
#include <string>
#include <vector>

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


static bool isNewer(const string& dateA, const string& dateB)
{
    return dateA > dateB; // 字典序大小等价于时间先后
}

void sortByDate(Node* head)
{
    if (head == nullptr || head->next == nullptr)
    {
        return;
    }

    bool swapped; // 标记本轮是否有交换发生
    Node* p;
    Node* lastSorted = nullptr; // 已排好的节点不再重复比较，初始赋值nullptr

    do // 外层循环，直到没有交换发生
    {
        swapped = false;
        p = head->next; // 指向第一个节点，跳过头节点
        while (p->next != lastSorted)
        {
            if (isNewer(p->next->data.date, p->data.date))
            {
                // 只交换data结构体，禁止改动next指针
                Item temp = p->data; // 定义临时变量temp，保存当前节点p的数据
                p->data = p->next->data; // 将下一个节点的数据复制给当前节点p的data
                p->next->data = temp; // 将临时变量temp的数据复制给下一个节点的data，实现交换，且不改动节点的next指针
                swapped = true;
            }
            p = p->next; // 移动指针p到下一个节点
        }
        lastSorted = p; // 更新lastSorted为当前最后一个已排序的节点，避免重复比较
    } while (swapped);
}

void printStatistics(Node* head) // 统计打印函数，接收链表头指针，无返回
{
    int lostCnt = 0;
    int foundCnt = 0;
    if (head == nullptr) // 防护判断，若传入头指针直接是空，则输出均为0
    {
        cout << "=====记录统计=====\n";
        cout << "LOST(寻物): 0\n";
        cout << "FOUND(招领): 0\n";
        return;
    }

    Node* cur = head->next; // cur指针指向第一个有效节点，跳过头节点
    while (cur != nullptr)
    {
        if (cur->data.type == "LOST")
        {
            lostCnt++;
        }
        else if (cur->data.type == "FOUND")
        {
            foundCnt++;
        }
        cur = cur->next;
    }

    cout << "=====记录统计=====\n";
    cout << "LOST(寻物): " << lostCnt << " 条\n";
    cout << "FOUND(招领): " << foundCnt << " 条\n";
}