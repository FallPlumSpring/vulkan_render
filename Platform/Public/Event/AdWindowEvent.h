#ifndef AD_WINDOW_EVENT_H
#define AD_WINDOW_EVENT_H

#include "Event/AdEvent.h"

namespace ve
{
    class AdWindowEvent : public AdEvent
    {
    public:
        AdWindowEvent(int width, int height) : m_Width(width), m_Height(height) {}
        virtual ~AdWindowEvent() = default;

        int GetWidth() const { return m_Width; }
        int GetHeight() const { return m_Height; }

    private:
        int m_Width;
        int m_Height;
    };
    class AdFrameBufferResizeEvent : public AdEvent{
    public:
        AdFrameBufferResizeEvent(uint32_t width,uint32_t height):mWidth(width),mHeight(height){}
        ~AdFrameBufferResizeEvent()=default;

         uint32_t GetWidth() const { return mWidth; }
         uint32_t GetHeight() const { return mHeight; }
         std::string ToString() const override{
             return std::string(GetName()) + ": " + std::to_string(mWidth) + "x" + std::to_string(mHeight);
         }


    public:
     
    uint32_t mWidth;
    uint32_t mHeight;
        EVENT_CLASS_TYPE(EVENT_TYPE_FRAME_BUFFER_RESIZE);
    };
    class AdWindowCloseEvent : public AdEvent
    {
    public:
        AdWindowCloseEvent()=default;
        ~AdWindowCloseEvent()=default;
        EVENT_CLASS_TYPE(EVENT_TYPE_WINDOW_CLOSE);

    };
    class AdWindowFocusEvent : public AdEvent
    {
    public:
        AdWindowFocusEvent()=default;
        ~AdWindowFocusEvent()=default;
        EVENT_CLASS_TYPE(EVENT_TYPE_WINDOW_FOCUS);

    };
    class AdWindowLoseFocusEvent:public AdEvent
    {
    public:
        AdWindowLoseFocusEvent()=default;
        ~AdWindowLoseFocusEvent()=default;
        EVENT_CLASS_TYPE(EVENT_TYPE_WINDOW_LOST_FOCUS);

    };
    class AdWindowMoveEvent:public AdEvent
    {
    public:
        AdWindowMoveEvent(int x,int y):mXPos(x),mYPos(y){}
        ~AdWindowMoveEvent()=default;
        int GetX() const { return mXPos; }
        int GetY() const { return mYPos; }
        std::string ToString() const override{
             return std::string(GetName()) + ": (XPOS: " + std::to_string(mXPos) + ", YPOS: " + std::to_string(mYPos) + ")";
         }
         private:
            uint32_t mXPos;//移动后的新位置
             uint32_t mYPos;
    
    public:
        EVENT_CLASS_TYPE(EVENT_TYPE_WINDOW_MOVE);
    };

    
}

#endif // AD_WINDOW_EVENT_H