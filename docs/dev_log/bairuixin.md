# 个人开发日志 - 白睿昕

## M2 基础实现阶段
**阶段总任务**：写 file.cpp，实现 `loadFromFile`（读）和 `saveToFile`（存），完成文件读写，读取数据后调用链表插入函数建立单链表。

- **2026-12-22**
  - 今日任务：完成 `saveToFile`基础版本。
  - 完成情况：`saveToFile`函数主体代码完成
  - 备注：`saveToFile` 使用 ofstream 遍历链表，按约定格式输出。
  - 对应 Issue：`#6`

- **2026-12-23**
  - 今日任务：完成`loadFromFile`基础版本，按 `  ` 分割字段，对接 B 的 `insertNode`。
  - 完成情况：`loadFromFile`函数主体代码完成
  - 备注：`loadFromFile` 使用 ifstream 逐行读取、分割文本并组装 Item，调用 `insertNode`；`loadFromFile` 使用 `Node*&` 引用。
  - 对应 Issue：`#6`