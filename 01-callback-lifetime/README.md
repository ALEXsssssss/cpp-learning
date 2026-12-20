# 实验 01｜断线重连后，为什么导航又跳回旧路线？

90 分钟，单线程模拟。只用虚构路线 A、B。无需联网、安装工具或访问公司代码。

## 0–15 分钟｜先预测
车机屏幕保持开启。第一轮连接收到 A，回调已入队但尚未执行。断开时注销监听，第二轮连接收到 B 并立即显示。此时旧回调才执行。
画四列：事件、当前连接编号、回调携带编号、屏幕路线。分别预测只检查对象存活和额外检查连接编号的结果。

## 15–35 分钟｜自己写
1. Screen 保存 session 和 route。用 make_shared 创建屏幕。
2. 用 std::function<void()> 保存监听器。写 auto queued = listener; 再写 listener = {}; 模拟注销前已复制回调。
3. Lambda 按值捕获 weak_ptr、注册时的编号和路线。先调用 lock()，为空就返回。第一版直接写路线。
4. 断开时递增 session，注册 B，先执行 B 再执行 queued。打印结果。

## 35–60 分钟｜修复和验证
在写路线前比较注册时编号和当前编号，过期就返回。然后再测一次，执行回调前先 screen.reset()。有 g++ 时可将下方代码保存为 callback.cpp，在该目录 PowerShell 运行：

    g++ -std=c++17 -Wall -Wextra callback.cpp -o callback.exe
    .\callback.exe

## 60–75 分钟｜独立挑战
把旧回调连续执行 100 次，确认 B 不变。再让 A 和 B 使用同一个连接编号，想想连接编号能否阻止同一次连接内消息乱序。

## 75–90 分钟｜对答案
- 只检查存活：先 B 后 A，最终 A。注销没有撤回队列里的副本。
- 再检查编号：旧 A 被丢弃，最终 B。断开时就应让旧编号失效。
- 屏幕销毁：lock() 返回空，直接退出。捕获裸 this 不会延长对象寿命，销毁后通过它访问成员会产生未定义行为。按值捕获 shared_ptr 则可能让屏幕一直活到回调释放。
- 同一连接内乱序：需要额外的路线版本号，按业务规则拒绝旧版本。此示例没有多线程同步，真实并发下应串行处理或同步保护检查和更新。
- 自测：合上答案，用一分钟解释“对象还活着，为什么消息仍然不能用？”

## 中文资料（可选）
- [Lambda 捕获列表](https://learn.microsoft.com/zh-cn/cpp/cpp/lambda-expressions-in-cpp?view=msvc-170)
- [weak_ptr 和 lock](https://learn.microsoft.com/zh-cn/cpp/cpp/how-to-create-and-use-weak-ptr-instances?view=msvc-170)

[知识点](knowledge.md) · [参考代码](callback.cpp) · [自测](interview.md)
