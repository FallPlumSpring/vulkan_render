#include "Event/AdEventDispatcher.h"
#include"spdlog/stopwatch.h"
#include "AdLog.h"

namespace ve
{
    AdEventDispatcher AdEventDispatcher::mInstance{}; // 定义静态成员变量 mInstance，类型为 AdEventDispatcher
    AdEventDispatcher::~AdEventDispatcher()
{
    mObserverHandlerMap.clear(); // 清空观察者列表，释放相关资源
}

void AdEventDispatcher::Dispatch(AdEvent &event)
{
    if(mObserverHandlerMap.find(event.GetEventType()) != mObserverHandlerMap.end())
    {
        auto &handlers = mObserverHandlerMap[event.GetEventType()];
        spdlog::stopwatch stopwatch; // 创建一个计时器对象，用于测量事件分发的时间
     
        stopwatch.reset(); // 重置计时器，开始计时
        for (const auto &handler : handlers)
        {
            handler.func(event); // 调用观察者函数处理事件，这句就是逐个执行这些观察者函数，让它们响应事件
        }
        LOG_T("EventDispatcher", "Dispatched event {} to {} handlers in {:.4f} seconds", event.GetName(), handlers.size(), stopwatch.elapsed().count());
    }
}

}

