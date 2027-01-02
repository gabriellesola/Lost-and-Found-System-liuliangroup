#ifndef SEARCH_H // 防止重复包含头文件(if not defined)
#define SEARCH_H // 定义头文件

#include "item.h"
#include <vector>
#include <string>

// 根据id查找，找到存入vector中，找不到返回空向量
vector<Node*> findNodeById(Node* head, int id);

// 根据物品名称查找，找到存入vector中，找不到返回空向量
vector<Node*> findNodeByName(Node* head, string name);

// 按日期从近到远排序；仅交换节点内data，不动节点指针；同日期保持原有顺序
void sortByDate(Node* head);

// 统计并打印LOST / FOUND数量，不修改原链表
void printStatistics(Node* head);

#endif // 结束#ifndef的条件范围

