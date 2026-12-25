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
extern SynonymGroup synonymTable[];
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
int searchItems(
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