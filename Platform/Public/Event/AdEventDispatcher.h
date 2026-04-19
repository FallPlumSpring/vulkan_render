#ifndef AD_EVENT_DISPATCHER_H
#define AD_EVENT_DISPATCHER_H
#include "AdMouseEvent.h"
#include "AdKeyEvent.h"
#include "AdWindowEvent.h"
namespace ve
{
    class AdEventObserver;
            using Func_EventHandle = std::function<void(AdEvent &e)>;

    struct EventHandler
    {
        AdEventObserver *observer;
        Func_EventHandle func;

    };
    class AdEventDispatcher
    {
        // DISPATCHER
        // OBSEVRE

    public:
 
        AdEventDispatcher(const AdEventDispatcher &) = delete;            // 禁止复制构造函数，防止意外复制导致事件处理混乱
        AdEventDispatcher &operator=(const AdEventDispatcher &) = delete; // 禁止复制赋值运算符，防止意外复制导致事件处理混乱
        ~AdEventDispatcher() ;
         template<typename T>
        void AddObserverHandler(AdEventObserver *observer, const std::function<void(const T &)> &func){
            if(!observer || !func){
                return;
            }

            auto eventFunc = [func](const AdEvent &e){
                const T &event = static_cast<const T&>(e);
                return func(event);
            };

            EventHandler handler {
                .observer = observer,
                .func = eventFunc
            };
            mObserverHandlerMap[T::GetStaticType()].emplace_back(handler);
        }
        void DestroyObserveHandler(AdEventObserver *observer)
        {
            for (auto &[eventType, handlers] : mObserverHandlerMap)
            {
                handlers.erase(std::remove_if(handlers.begin(), handlers.end(),
                                              [observer](const EventHandler &handler)
                                              {
                                                  return handler.observer == observer;
                                              }),
                               handlers.end());
            }
        }
      
        void Dispatch(AdEvent &event);

        static AdEventDispatcher *GetInstance()
        {
            return &mInstance;
        }

    private:
        AdEventDispatcher() = default;

        static AdEventDispatcher mInstance;//实例对象
        std::unordered_map<AdEventType, std::vector<EventHandler>> mObserverHandlerMap; // 观察者列表，按事件类型分类存储，每个事件类型对应一个观察者列表
    };
}
#endif // AD_EVENT_DISPATCHER_H
