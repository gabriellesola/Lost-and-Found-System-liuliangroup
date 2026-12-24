#include"file.h"
#include"item.h"
#include"list.h"
#include<fstream>
#include<string>
#include<iostream>
using namespace std;

void saveToFile(Node* head, const string& filename)
{
    // 创建输出文件流
    ofstream outFile(filename);
    // 判断打开失败
    if (!outFile)
    {
        cout << "无法打开文件进行写入！" << endl;
        return;
    }
    // 带头结点，从第一个有效节点开始
    Node* p = head->next;
    // 遍历链表，直到节点为空
    while (p != NULL)
    {
        // 按顺序用tab分隔全部 10 个字段
        outFile << p->data.id << "    "
                << p->data.type << "    "
                << p->data.name << "    "
                << p->data.category << "    "
                << p->data.description << "    "
                << p->data.location << "    "
                << p->data.date << "    "
                << p->data.status << "    "
                << p->data.contact << "    "
                << p->data.remark << endl;
        p = p->next;
    }
    // 关闭文件流
    outFile.close();
    cout << "数据已保存到文件：" << filename << endl;
}


void loadFromFile(Node*& head, string filename)
{
    // 定义输入文件流并打开指定文件
    ifstream inFile(filename);
    // 判断文件是否打开失败（不存在/权限问题）
    if (!inFile)
    {
        cout << "文件打开失败：" << filename << endl;
        return;
    }

    // 用来保存读取到的一整行文本
    string line;
    // 循环：只要还能读到一行，就继续
    while (getline(inFile, line))
    {
        // 跳过空行
        if (line.empty())
        {
            continue;
        }

        // 准备临时物品结构体，存放拆分出来的一条记录
        Item tempItem;
        // 记录当前分割位置
        size_t pos = 0;
        // 用来保存每次找到tab的下标
        size_t nextPos;

        // 1. 拆分 id
        nextPos = line.find('   ', pos);
        tempItem.id = stoi(line.substr(pos, nextPos - pos));
        pos = nextPos + 1;

        // 2. 拆分 type
        nextPos = line.find('   ', pos);
        tempItem.type = line.substr(pos, nextPos - pos);
        pos = nextPos + 1;

        // 3. 拆分 name
        nextPos = line.find('   ', pos);
        tempItem.name = line.substr(pos, nextPos - pos);
        pos = nextPos + 1;

        // 4. 拆分 category
        nextPos = line.find('   ', pos);
        tempItem.category = line.substr(pos, nextPos - pos);
        pos = nextPos + 1;

        // 5. 拆分 description
        nextPos = line.find('   ', pos);
        tempItem.description = line.substr(pos, nextPos - pos);
        pos = nextPos + 1;

        // 6. 拆分 location
        nextPos = line.find('   ', pos);
        tempItem.location = line.substr(pos, nextPos - pos);
        pos = nextPos + 1;

        // 7. 拆分 date
        nextPos = line.find('   ', pos);
        tempItem.date = line.substr(pos, nextPos - pos);
        pos = nextPos + 1;

        // 8. 拆分 status
        nextPos = line.find('   ', pos);
        tempItem.status = line.substr(pos, nextPos - pos);
        pos = nextPos + 1;

        // 9. 拆分 contact
        nextPos = line.find('   ', pos);
        tempItem.contact = line.substr(pos, nextPos - pos);
        pos = nextPos + 1;

        // 10. 最后一段 remark，后面没有tab直接取到末尾
        tempItem.remark = line.substr(pos);

        // 调用 B 写好的插入函数，把这条记录放进链表
        insertNode(head, tempItem);
    }
    // 关闭文件流
    inFile.close();
}
