#ifndef AD_EVENT_OBSERVER_H
#define AD_EVENT_OBSERVER_H
#include"AdEventDispatcher.h"
namespace ve
{
    class AdEventObserver
    {
  public:
        AdEventObserver() = default;
        ~AdEventObserver(){
            AdEventDispatcher::GetInstance()->DestroyObserveHandler(this);
        }

        template<typename T>
        void OnEvent(const std::function<void(const T &)> &func){
 AdEventDispatcher::GetInstance()->AddObserverHandler(this, func);
            
        }
    };
}
#endif // AD_EVENT_OBSERVER_H