#include "file.h"
#include "list.h"
#include <fstream>
#include <iostream>
#include <sstream>   // stringstream，用来分割字符串
#include <cctype>    // isdigit 判断字符是不是数字
#include <vector>    // vector 存分割出来的字段

// 辅助函数：按 Tab '\t' 把一行切成多个字段，放进 vector
static vector<string> splitTab(const string &line)
{
    vector<string> parts;   // 用来存放切出来的每一小段
    stringstream ss(line);  // 把字符串变成“流”，方便按分隔符读取
    string token;
    // 一直读，遇到 Tab 就停下，取出一段
    while (getline(ss, token, '\t'))
    {
        parts.push_back(token);
    }
    return parts;
}

// 辅助函数：简单校验日期格式是不是 YYYY-MM-DD
static bool checkDate(const string &d)
{
    // 长度必须是 10，例如 2026-12-30
    if (d.size() != 10)
        return false;
    // 第 5 位、第 8 位必须是 '-'
    if (d[4] != '-' || d[7] != '-')
        return false;
    // 其余位置必须是数字
    for (int i = 0; i < 10; ++i)
    {
        if (i == 4 || i == 7)
            continue;
        if (!isdigit(d[i]))
            return false;
    }
    return true;
}

// 辅助函数：安全把字符串转成编号 id
// 比如 "123" 成功；"12abc" 失败
static bool parseId(const string &s, int &outId)
{
    size_t pos;
    // stoi 转换，pos 记录转换到第几个字符
    outId = stoi(s, &pos);
    // 如果转换完刚好到字符串末尾，代表全部都是数字
    return pos == s.size();
}

void saveToFile(Node* head, string filename)
{
    // 如果头指针是空，直接退出，防止崩溃
    if (head == NULL)
    {
        cout << "链表头为空，无法保存！" << endl;
        return;
    }
    // 创建输出文件流
    ofstream outFile(filename);
    // 判断打开失败（权限不足、路径错误）
    if (!outFile)
    {
        cout << "无法打开文件！" << endl;
        return;
    }
    // 带头结点，从第一个有效节点开始
    Node* p = head->next;
    // 遍历链表，直到节点为空
    while (p != NULL)
    {
        // 按顺序用tab分隔全部 10 个字段
        outFile << p->data.id << "\t"
                << p->data.type << "\t"
                << p->data.name << "\t"
                << p->data.category << "\t"
                << p->data.description << "\t"
                << p->data.location << "\t"
                << p->data.date << "\t"
                << p->data.status << "\t"
                << p->data.contact << "\t"
                << p->data.remark << endl;
        // 写完一行之后检查有没有写入失败
        if (!outFile)
        {
            cout << "写入文件发生错误！" << endl;
            outFile.close();
            return;
        }
        p = p->next;
    }
    // 关闭文件流
    outFile.close();
    cout << "数据已保存到文件：" << filename << endl;
}


void loadFromFile(Node*& head, string filename)
{
    // 第一步：先清空旧链表，防止上次残留数据
    clearList(head);

    // ifstream：输入文件流，用来读文件
    ifstream inFile(filename);
    // 文件打不开：不存在、权限不够
    if (!inFile)
    {
        cout << "文件打开失败：" << filename << endl;
        return;
    }

    string line;   // 保存读到的一整行
    int lineNo = 0;// 记录当前是第几行，报错提示用
    // getline 循环，一行一行读，读到文件末尾停止
    while (getline(inFile, line))
    {
        lineNo++;

        // 如果是空行，直接跳过，不处理
        if (line.empty())
            continue;

        // 把这一行按 Tab 切分成各个字段
        vector<string> fields = splitTab(line);
        // 必须正好 10 个字段，多了少了都格式错误
        if (fields.size() != 10)
        {
            cout << "第 " << lineNo << " 行：字段数量不对，跳过" << endl;
            continue;
        }

        Item temp;   // 临时存放本条记录
        int id;
        // 校验编号是不是合法整数
        if (!parseId(fields[0], id))
        {
            cout << "第 " << lineNo << " 行：编号不是合法整数，跳过" << endl;
            continue;
        }
        temp.id = id;

        string type = fields[1];
        // type 只能是 LOST 或者 FOUND
        if (type != "LOST" && type != "FOUND")
        {
            cout << "第 " << lineNo << " 行：type 只能是 LOST / FOUND，跳过" << endl;
            continue;
        }
        temp.type = type;

        // 普通文本字段直接赋值，不做额外校验
        temp.name = fields[2];
        temp.category = fields[3];
        temp.description = fields[4];
        temp.location = fields[5];

        // 校验日期格式
        if (!checkDate(fields[6]))
        {
            cout << "第 " << lineNo << " 行：日期格式错误，要求 YYYY-MM-DD，跳过" << endl;
            continue;
        }
        temp.date = fields[6];

        string status = fields[7];
        // status 只能是 ACTIVE 或者 RESOLVED
        if (status != "ACTIVE" && status != "RESOLVED")
        {
            cout << "第 " << lineNo << " 行：status 只能是 ACTIVE / RESOLVED，跳过" << endl;
            continue;
        }
        temp.status = status;

        temp.contact = fields[8];
        temp.remark = fields[9];

        // 全部校验通过，调用你链表的插入函数放进链表
        insertNode(head, temp);
    }

    inFile.close();  // 关闭读文件流
    cout << "文件读取完成" << endl;
}

void clearList(Node* &head)
{
    // 头结点保留，删除后面所有数据节点
    Node* p = head->next;
    while (p != nullptr)
    {
        Node* del = p;   // 保存要删的节点
        p = p->next;     // 先走到下一个，不然找不到了
        delete del;      // 释放内存
    }
    head->next = nullptr; // 头结点后面置空，链表清空
}
