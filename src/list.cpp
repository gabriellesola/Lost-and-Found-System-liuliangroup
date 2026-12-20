#include "list.h"

// 增加一条记录，采用尾插法
void insertNode(Node*& head, Item& newData) {

    // 检查编号是否重复
    if (findNodeById(head, newData.id) != NULL) {
        cout << "编号已存在，添加失败！" << endl;
        return;
    }
    
    // 创建新节点
    Node* newNode = new Node;

    if (newNode == NULL) {
        cout << "内存分配失败！" << endl;
        return;
    }

    newNode->data = newData;
    newNode->next = NULL;

    // 找到链表最后一个节点
    Node* p = head;

    while (p->next != NULL) {
        p = p->next;
    }

    // 插入新节点
    p->next = newNode;

    cout << "添加成功！" << endl;
    return;
}

 //根据编号删除一条数据
void deleteNode(Node*& head, int id){
    Node* p = head;

    // 找到目标节点的前一个节点
    while (p->next != NULL && p->next->data.id != id) {
        p = p->next;
    }

    // 没有找到
    if (p->next == NULL) {
        cout << "没有找到该记录！" << endl;
        return;
    }

    Node* temp = p->next;    // 保存目标节点
    p->next = temp->next;    //修改指针
    delete temp;             //释放内存

    cout << "删除成功！" << endl;
    return;
}

//释放整条链表的内存
void freeList(Node* head) {
    Node* p = head;
    while (p != NULL) {
        Node* temp = p;
        p = p->next;
        delete temp;
    }
}