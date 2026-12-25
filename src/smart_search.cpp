#include "smart_search.h"
//名称匹配函数
bool matchName(Item& item, string name){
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
    if (name.empty())
        return true;

    // 1. 先检查搜索名称和物品名称是否匹配
    if (item.name == name){
        return true;
    }
    
    // 2. 再寻找对应标准词
    for (const auto& group : synonymTable){
        if (group.standard == item.name){           
            for (const auto& word : group.words){    // 3. 检查同义词
                if (name == word){
                    name = item.name;           // 4. 将名称从同义词转换为标准词
                    return true;
                }
            }
        }
    }
    
    // 5. 没有找到，返回 false
    return false;
}

// 这里的 find() 可以用于判断字符串是否包含关键词：
// item.name.find(name) != string::npos
// string::npos 表示没有找到。


//地点
bool matchLocation(Item& item, string location){
    if (location.empty())
        return true;

    return item.location.find(location) != string::npos;
}

//颜色
bool matchColor(Item& item, string color){
    if (color.empty())
        return true;

    return item.description.find(color) != string::npos;
}



//搜索打分函数
int searchItems(
    Node*& head,
    string name,
    string location,
    string color,
    string type,
    Date date,
    bool ifdate,
    SearchResult results[]
){

    Node* p = head;
    int i=0, year, month, day;

while (p != NULL){
    // 1. 只搜索指定日期以后的，且链表按日期从近到远顺序排序
    if(ifdate){
        stringstream ss(p->data.date);
        char dash;
        ss >> year >> dash >> month >> dash >> day;
        if (date.year > year) {
        break;
        }
        else if (date.year == year && date.month > month){
            break;
        }
        else if (date.year == year && date.month == month && date.day > day){
            break;
    }
    }
    // 2. 只搜索待办且名称匹配的记录
    if (p->data.status != "ACTIVE" || p->data.type != type || !matchName(p->data, name)){
        p = p->next;
        continue;
    }

    // 3. 计算辅助条件
    int score = 60;

    if (location.empty() || matchLocation(p->data, location)){
        score += 15;
    }

    if (color.empty() || matchColor(p->data, color)){
        score += 25;
    }

    // 5. 保存记录及其匹配分数
    if(score >= 75){
        results[i].data = p->data;
        results[i].score = score;
        i++;
    }
    // 6. 继续遍历
    if (i>=100) break;
    p = p->next;
}
    return i;
}

//日期合法性
int checkDay(int year, int month, int day){
    if (month < 1 || month > 12){   // 月份小于1或者大于12，无效
        cout << "无效日期！请重新输入正常日期" << endl;
        return 0;  // 直接退出函数
    }

    int maxDay;  // 保存该月份最大天数，用于日期校验

    // 判断当月最大天数
    if (month == 2){
        // 闰年判断：能被4整除但不能被100整除，或者能被400整除
        if ((year % 100 != 0 && year % 4 == 0) || (year % 400 == 0)){
            maxDay = 29;
        }
        else{
            maxDay = 28;
        }
    }
    else if (month == 4 || month == 6 || month == 9 || month == 11){
        maxDay = 30;
    }
    else{
        maxDay = 31;
    }

    // 判断日期是否超出当月最大天数，或者day小于1
    if (day < 1 || day > maxDay){
        cout << "无效日期！请重新输入正常日期" << endl;
        return 0;
    }

    return 1;
}

//智能搜索
void smartSearchItems(Node*& head){
    //声明变量
    int tychoose, i;
    string type;
    string name;
    string location;
    string color;
    Date date;
    int ifdate;
    SearchResult results[100];//只保存100条搜索结果
    string dateInput;
    //输入类型
    cout << "\n======== 搜索窗口 ========" << "\n";
    cout << "请输入搜索类型(1-lost 2-found)：";
    while (!(cin >> tychoose) || (tychoose != 1 && tychoose != 2) || !(cin.peek() == '\n'))
    {
        cout << "类型输入错误，请重新输入1或2。" << endl;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    } 
    if (tychoose == 1) type = "LOST";
    else type = "FOUND";
    cin.ignore();
    
    //输入名称
    cout << "请输入物品名称：";
    getline(cin,name);

    //输入颜色
    cout << "请输入物品颜色(选填，不填直接回车跳过)：";
    getline(cin,color);

    //输入地点
    cout << "请输入地点信息(选填，不填直接回车跳过)：";
    getline(cin,location);

    //输入日期  
    cout << "请输入最远查询日期(选填, 输入(年 月 日), 不填直接回车跳过)：";
    while(1){
        getline(cin, dateInput);

        if (dateInput.empty()) {
            date.year = 0;
            date.month = 0;
            date.day = 0;
            ifdate = 0;
            break;
        }
        else {
            ifdate = 1;
            stringstream ss(dateInput);
            char extra;

            if (!(ss >> date.year >> date.month >> date.day) || (ss >> extra)) {
                ss.clear();
                ss.str(dateInput);
                cout << "日期格式错误，请重新输入（年 月 日）：";
            }
            else{
                if(!checkDay(date.year, date.month, date.day)){
                    cout << "输入日期错误，请重新输入合法日期（年 月 日）："; 
                }
                else break;
            }
        }
    }

    //搜索打分,并且传回搜索结果数据量
    int len = searchItems(head,name,location,color,type,date,ifdate,results);
    
    //按匹配度和日期排序
    stable_sort(results, results + len, [](const SearchResult &a, const SearchResult &b) {
    return a.score > b.score;   // 匹配度分数降序
    });
    
    //输出
    cout << "\n======== 搜索结果 ========" << "\n";
    cout << "第几个 编号 名称 描述 地点 时间 联系方式 备注\n";
    for(i=0; i<len; i++){
        cout << i+1 << "\t";
        cout << results[i].data.name << "\t";
        cout << results[i].data.description << "\t";
        cout << results[i].data.location << "\t";
        cout << results[i].data.date << "\t";
        cout << results[i].data.contact << "\t";
        cout << results[i].data.remark << "\n";
    }
}
