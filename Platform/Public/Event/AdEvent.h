#ifndef AD_EVENT_H
#define AD_EVENT_H
#include "AdEngine.h"
namespace ve
{
      enum AdEventType{

            //window
            EVENT_TYPE_WINDOW_CLOSE,
            EVENT_TYPE_FRAME_BUFFER_RESIZE,
            EVENT_TYPE_WINDOW_FOCUS,
            EVENT_TYPE_WINDOW_LOST_FOCUS,
            EVENT_TYPE_WINDOW_MOVE,
            //KEY
            EVENT_TYPE_KEY_PRESS,
            EVENT_TYPE_KEY_RELEASE,
            //MOUSE
            EVENT_TYPE_MOUSE_PRESS,
            EVENT_TYPE_MOUSE_RELEASE,
            EVENT_TYPE_MOUSE_MOVED,
            EVENT_TYPE_MOUSE_SCROLLED,



      };
      #define EVENT_CLASS_TYPE(type) static AdEventType GetStaticType() { return type; }\
                                      virtual AdEventType GetEventType() const override { return GetStaticType(); }\
                                      virtual const char* GetName() const override { return #type; }
    class AdEvent
    {  
    public:
        AdEvent() = default;
        virtual ~AdEvent() = default;
        virtual AdEventType GetEventType() const = 0; // 纯虚函数，要求所有派生类必须实现该函数，返回事件类型
        virtual const char* GetName() const = 0; // 纯虚函数，要求所有派生类必须实现该函数，返回事件名称，方便调试和日志记录
        virtual std::string ToString() const { return GetName(); } // 虚函数，提供事件的字符串表示，默认实现返回事件名称，可以被派生类重写以提供更详细的信息






     };
}
#endif // AD_EVENT_H