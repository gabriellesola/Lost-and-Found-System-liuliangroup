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

## M3 完整实现阶段
**阶段总任务**：file.cpp 和 file.h，完善文件读取、保存和异常处理

- **2026-12-30**
  - 今日任务：迭代优化 file.cpp，增加数据校验、异常防护
  - 完成情况：重构文件读写模块，新增辅助分割函数与多条校验逻辑。
  - 备注：新增 `splitTab` 按 Tab 分割一行文本，替代逐次 find 拆分
  `saveToFile` 增加链表头判空、写入过程错误检测；
  `loadFromFile` 读取前先调用 `clearList` 清空原有链表，避免新旧数据叠加；
  增加行号报错提示、空行跳过、字段数量校验；
  增加 id 整数合法性校验、type（LOST/FOUND）、status（ACTIVE/RESOLVED）枚举校验、日期 YYYY-MM-DD 格式校验；格式非法的行打印提示并跳过，不会直接崩溃；
  全部校验通过后再调用 `insertNode` 插入链表，保证加载进来的数据符合项目规范。
  - 对应 Issue：`#13`