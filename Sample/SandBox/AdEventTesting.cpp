#include "AdEventTesting.h"
#include "AdLog.h"

// -> decltype(auto) 是“尾置返回类型”，意思是：

// 让函数返回类型由 return 表达式精确推导
// this->fn(std::forward<decltype(args)>(args)...)

// this
// 当前对象指针。
// 来自 lambda 的 [this] 捕获。
// this->fn
// 调用当前对象的成员函数 fn。
// -> 是“通过指针访问成员”。
// args
// lambda 参数包里每一个参数。
// 来自 (auto&&... args)。
// decltype(args)
// 取每个 args 的“声明类型”。
// 在这里用于告诉 forward 应该按左值还是右值转发。
// std::forward<decltype(args)>(args)
// 完美转发单个参数。
// 如果原来是右值，就继续当右值传下去；左值同理。
// ...（在参数后面）
// 参数包展开。
// 等价于把每个参数都做一次 forward 再传给 fn。
// 用 forward：右值继续是右值，左值继续是左值，性能和语义都更对
// 左值：有名字、能取地址、可持续存在的对象
// 右值：临时值、表达式结果、通常马上就没了
#define BIND_EVENT_FN(fn)           [this](auto&&... args) -> decltype(auto) { return this->fn(std::forward<decltype(args)>(args)...); }
#define REG_EVENT(type) mObserver->OnEvent<type>([](const type &event){ LOG_T(event.ToString()); });

static void TestStaticFunc(const ve::AdMouseButtonPressEvent &event){
    LOG_T(event.ToString());
}
namespace ve
{
void AdEventTesting::TestMemberFunc(const ve::AdMouseButtonReleaseEvent &event) {
    LOG_T(event.ToString());
}

AdEventTesting::AdEventTesting() {
    mObserver = std::make_shared<ve::AdEventObserver>();
    mObserver->OnEvent<ve::AdFrameBufferResizeEvent>([](const ve::AdFrameBufferResizeEvent &event){ LOG_T(event.ToString()); }//lamda函数
    );
    mObserver->OnEvent<ve::AdMouseButtonPressEvent>(TestStaticFunc);//静态函数
    mObserver->OnEvent<ve::AdMouseButtonReleaseEvent>(BIND_EVENT_FN(TestMemberFunc));//成员函数
    REG_EVENT(ve::AdWindowFocusEvent);
    REG_EVENT(ve::AdWindowLoseFocusEvent);
    REG_EVENT(ve::AdWindowMoveEvent);
    REG_EVENT(ve::AdWindowCloseEvent);
    REG_EVENT(ve::AdKeyPressEvent);
    REG_EVENT(ve::AdKeyReleaseEvent);
//    REG_EVENT(ve::AdMouseMovedEvent);
    REG_EVENT(ve::AdMouseScrollEvent);
}

AdEventTesting::~AdEventTesting() {
    mObserver.reset();
}
} // namespace ve