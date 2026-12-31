#include "search.h"
#include <string>

void sortByDate(Node* head)
{
    // 如果链表为空，或者只有头结点没有数据节点，直接返回，不用排序
    if (head == nullptr || head->next == nullptr)
    {
        return;
    }

    bool swapped;       //标记：本轮循环有没有发生过交换data
    Node* p;            //遍历用的指针，用来扫描链表
    Node* last = nullptr; //标记已经排好序的尾部，后面不用再比较

    //外层 do‑while
    do
    {
        swapped = false;   //每新的一轮开始，先重置：假设本轮不会交换
        p = head->next;    //p跳到第一个真实数据节点，跳过头哨兵头结点

        //内层while：这一轮，从头到尾扫描还没排好的节点
        while (p->next != last)   // 没走到已经排好的末尾last就继续循环
        {
            // 比较相邻两个节点的日期
            // YYYY‑MM‑DD字符串可以直接>比较；日期字符串更大 = 更新，要放前面
            if (p->next->data.date > p->data.date)
            {
                // 题目硬性要求：只交换结构体data，不动next指针
                Item temp = p->data;          //把p的数据先存到临时变量temp
                p->data = p->next->data;     //把后一个节点数据复制给p
                p->next->data = temp;        //temp给后一个节点，完成交换

                swapped = true; //标记置true，表示链表还没完全有序
            }
            p = p->next; //p向后移动，比较下一对相邻节点
        }
        last = p; //本轮结束

    } while (swapped); 
}
