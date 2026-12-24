#ifndef SMART_SEARCH_H
#define SMART_SEARCH_H
#include "item.h"
#include <sstream>
#include <limits>
#include <algorithm>

//同义词库
struct SynonymGroup {
    string standard;
    string words[4];
};
SynonymGroup synonymTable[] = {
    {"雨伞", {"伞", "折叠伞", "遮阳伞"}},
    {"蓝牙耳机", {"无线耳机", "耳机"}},
    {"钱包", {"皮夹", "钱夹"}},
    {"钥匙串", {"钥匙", "钥匙扣"}},
    {"手表",{"腕表", "电子表", "机械表", "智能手表"}},
    {"笔记本电脑", {"笔记本", "电脑", "笔电"}},
    {"水杯", {"杯子", "保温杯", "水壶"}},
    {"校园卡", {"学生卡","一卡通"}}
};
//临时结果数组
struct SearchResult {
    Item data;
    int score;
};
//日期
struct Date {
    int year;
    int month;
    int day;
};
//函数声明
bool matchName(Item& item, string name);//名称匹配函数
bool matchLocation(Item& item, string location);//地点
bool matchColor(Item& item, string color);//颜色
void searchItems(
    Node*& head,
    string name,
    string location,
    string color,
    string type,
    Date date,
    int ifdate,
    SearchResult results[]
);//搜索打分函数
int checkDay(int year, int month, int day);//日期合法性
void smartSearchItems(Node*& head);//智能搜索

#endif