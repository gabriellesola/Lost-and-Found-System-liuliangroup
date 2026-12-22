#ifndef SMART_SEARCH_H
#define SMART_SEARCH_H
#include "item.h"

//同义词库
struct SynonymGroup {
    string standard;
    string words[4];
};
SynonymGroup synonymTable[] = {
    {"伞", {"雨伞", "折叠伞", "遮阳伞"}},
    {"蓝牙耳机", {"无线耳机", "耳机"}},
    {"钱包", {"皮夹", "钱夹"}},
    {"钥匙串", {"钥匙", "钥匙扣"}},
    {"手表",{"腕表", "电子表", "机械表", "智能手表"}},
    {"手机", {"智能手机", "移动电话", "电话"}},
    {"笔记本电脑", {"笔记本", "电脑", "笔电"}},
    {"水杯", {"杯子", "保温杯", "水壶"}},
    {"书籍", {"书本", "教材", "小说", "课本"}}
};
//临时结果数组
struct SearchResult {
    Item data;
    int score;
};
//函数声明
bool matchName(Item& item, string name);//名称匹配函数
bool matchLocation(Item& item, string location);//地点
bool matchColor(Item& item, string color);//颜色
void searchItems(
    Node* head,
    string name,
    string location,
    string color
);//搜索函数

#endif