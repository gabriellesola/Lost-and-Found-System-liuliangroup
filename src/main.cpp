//测试格式
//cd src
//g++ main.cpp list.cpp file.cpp search.cpp -o app.exe; .\app.exe


#include "file.h"
#include "list.h"
#include "search.h"
#include "item.h"
#include <limits>
#include <string>

int readInt(string prompt);
void printOneItem(const Item& item);
void inputItem(Item& item, Node* head);
void modifyItem(Node* head);

int main() {
    // 初始化带头结点的单链表
    Node* head = new Node{};
    head->data.id = -1;
    head->next = nullptr;
    string filename;

    // 启动：让用户选文件（回车默认 sample-read.txt）
    cout << "请输入初始数据文件名（直接回车默认 sample-read.txt）：";
    getline(cin, filename);
    if (filename.empty()) {
        filename = "sample-read .txt";
    }

    // 读取并切分文件
    loadFromFile(head, filename);

    int choice;
    while (true) {
        // 打印菜单
        cout << "\n========== 失物招领系统 ==========\n";
        cout << " 1. 查询信息\n";
        cout << " 2. 新增信息\n";
        cout << " 3. 删除信息\n";
        cout << " 4. 修改信息\n";
        cout << " 5. 排序与统计\n";
        cout << " 6. 失物匹配\n";
        cout << " 7. 保存并退出\n";
        cout << "==================================\n";

        choice = readInt("请输入选项（1-7）：");

        switch (choice) {
            case 1: { // 查询
                int searchChoice;
                cout << "========== 请输入要查询的数据类型 ==========\n";
                cout << " 1. 查询编号\n";
                cout << " 2. 查询名字\n";

                searchChoice = readInt("请选择查询方式：");

                if (searchChoice == 1) {
                    int id = readInt("请输入编号：");
                    Node* result = findNodeById(head, id);

                    if (result == nullptr) {
                        cout << "未找到该记录！" << endl;
                    }
                    else {
                        printOneItem(result->data);
                    }
                }
                else if (searchChoice == 2) {
                    string name;
                    cout << "请输入名字：";
                    getline(cin, name);

                    // 去除名称前后的空格
                    while (!name.empty() && (name.back() == ' ' || name.back() == '\t')) {
                        name.pop_back();
                    }
                    while (!name.empty() && (name.front() == ' ' || name.front() == '\t')) {
                        name.erase(0, 1);
                    }

                    Node* result = findNodeByName(head, name);

                    if (result == nullptr) {
                        cout << "未找到该记录！" << endl;
                    }
                    else {
                        printOneItem(result->data);
                    }
                }
                else {
                    cout << "无效的查询选项！" << endl;
                }
                break;
            }

            case 2: { // 新增
                cout << "========== 新增信息 ==========" << endl;
                Item newItem{};
                inputItem(newItem, head);
                insertNode(head, newItem);
                break;
            }

            case 3: { // 删除
                int id = readInt("请输入要删除的记录编号：");
                Node* result = findNodeById(head, id);

                if (result == nullptr) {
                    cout << "未找到该记录！" << endl;
                }
                else {
                    deleteNode(head, id);
                }
                break;
            }

            case 4: { // 修改
                modifyItem(head);
                break;
            }

            case 5: { // 排序统计（M3完成）
                cout << "该功能将在 M3 阶段完成！" << endl;
                break;
            }

            case 6: { // 失物匹配（M3完成）
                cout << "该功能将在 M3 阶段完成！" << endl;
                break;
            }

            case 7: { // 保存并退出
                saveToFile(head, filename);
                freeList(head);
                head = nullptr;
                cout << "程序已退出！" << endl;
                return 0;
            }

            default: {
                cout << "无效选项，请重新输入！" << endl;
                break;
            }
        }
    }

    return 0;
}

// 输入整数，避免输入错误影响后续操作
int readInt(string prompt) {
    int number;
    string input;

    while (true) {
        cout << prompt;
        getline(cin, input);

        try {
            size_t pos;
            number = stoi(input, &pos);

            if (pos != input.size()) {
                cout << "输入无效，请重新输入！" << endl;
                continue;
            }

            return number;
        }
        catch (...) {
            cout << "请输入有效的整数！" << endl;
        }
    }
}

// 输入一条新记录
// 输入一条新记录
void inputItem(Item& item, Node* head) {
    while (true) {
        item.id = readInt("请输入编号：");

        if (findNodeById(head, item.id) != nullptr) {
            cout << "该编号已存在，请重新输入！" << endl;
        }
        else {
            break;
        }
    }

    cout << "请输入物品类型（LOST/FOUND）：";
    getline(cin, item.type);

    cout << "请输入物品名称：";
    getline(cin, item.name);

    cout << "请输入物品类别：";
    getline(cin, item.category);

    cout << "请输入物品描述：";
    getline(cin, item.description);

    cout << "请输入地点：";
    getline(cin, item.location);

    cout << "请输入日期：";
    getline(cin, item.date);

    cout << "请输入状态：";
    getline(cin, item.status);

    cout << "请输入联系方式：";
    getline(cin, item.contact);

    cout << "请输入备注：";
    getline(cin, item.remark);
}

// 修改一条记录

void modifyItem(Node* head) {
    int id = readInt("请输入要修改的记录编号：");
    Node* result = findNodeById(head, id);

    if (result == nullptr) {
        cout << "未找到该记录！" << endl;
        return;
    }

    cout << "当前记录信息：" << endl;
    printOneItem(result->data);

    cout << "请输入修改后的信息（输入 / 保持原内容）：" << endl;

    string input;

    cout << "当前物品类型：" << result->data.type << endl;
    cout << "请输入新的物品类型：";
    getline(cin, input);
    if (input != "/") result->data.type = input;

    cout << "当前物品名称：" << result->data.name << endl;
    cout << "请输入新的物品名称：";
    getline(cin, input);
    if (input != "/") result->data.name = input;

    cout << "当前物品类别：" << result->data.category << endl;
    cout << "请输入新的物品类别：";
    getline(cin, input);
    if (input != "/") result->data.category = input;

    cout << "当前物品描述：" << result->data.description << endl;
    cout << "请输入新的物品描述：";
    getline(cin, input);
    if (input != "/") result->data.description = input;

    cout << "当前地点：" << result->data.location << endl;
    cout << "请输入新的地点：";
    getline(cin, input);
    if (input != "/") result->data.location = input;

    cout << "当前日期：" << result->data.date << endl;
    cout << "请输入新的日期：";
    getline(cin, input);
    if (input != "/") result->data.date = input;

    cout << "当前状态：" << result->data.status << endl;
    cout << "请输入新的状态：";
    getline(cin, input);
    if (input != "/") result->data.status = input;

    cout << "当前联系方式：" << result->data.contact << endl;
    cout << "请输入新的联系方式：";
    getline(cin, input);
    if (input != "/") result->data.contact = input;

    cout << "当前备注：" << result->data.remark << endl;
    cout << "请输入新的备注：";
    getline(cin, input);
    if (input != "/") result->data.remark = input;

    cout << "修改成功！" << endl;
}


// 打印函数
void printOneItem(const Item& item) {
    cout << "========== 记录详情 ==========" << endl;
    cout << "编号：" << item.id << endl;
    cout << "类型：" << item.type << endl;
    cout << "物品名称：" << item.name << endl;
    cout << "物品类别：" << item.category << endl;
    cout << "物品描述：" << item.description << endl;
    cout << "地点：" << item.location << endl;
    cout << "日期：" << item.date << endl;
    cout << "状态：" << item.status << endl;
    cout << "联系方式：" << item.contact << endl;
    cout << "备注：" << item.remark << endl;
    cout << "==============================" << endl;
}
