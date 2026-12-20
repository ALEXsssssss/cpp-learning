# 读懂一次延迟回调

[返回实验](README.md)

## 谁拥有屏幕？

```cpp
auto owner = std::make_shared<int>(1);
std::weak_ptr<int> weak = owner;
auto task = [weak] {
    if (auto p = weak.lock()) ++*p;
};
task();          // 1 → 2
owner.reset();   // 最后一个强引用释放
task();          // lock 返回空，跳过
```

把捕获改成 [owner]，函数体改成 ++*owner。外部 reset 后，闭包里的副本仍让对象存活。若对象还保存这个闭包，就可能形成循环引用。

## 为什么复制回调？

std::function<void()> 可以保存无参数、无返回值的可调用对象。复制它会复制这里的闭包，清空原监听器不会清空副本。按值捕获 id 能保存注册时的编号。若执行时才从屏幕读取编号再与当前编号比较，两者总相等。

|事件|当前编号|回调编号|开启编号检查后的路线|
|---|---|---|---|
|A 入队|1|1|空|
|断开|2|—|空|
|B 执行|2|2|B|
|A 晚到|2|1|B|

## 延伸阅读

- [shared_ptr 的创建和使用](https://learn.microsoft.com/zh-cn/cpp/cpp/how-to-create-and-use-shared-ptr-instances?view=msvc-170)
- [weak_ptr 与循环引用](https://learn.microsoft.com/zh-cn/cpp/cpp/how-to-create-and-use-weak-ptr-instances?view=msvc-170)
- [Lambda 捕获列表](https://learn.microsoft.com/zh-cn/cpp/cpp/lambda-expressions-in-cpp?view=msvc-170)
- [std::function](https://en.cppreference.com/w/cpp/utility/functional/function.html)
