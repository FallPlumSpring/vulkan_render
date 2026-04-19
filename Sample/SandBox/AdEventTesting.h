#ifndef AD_EVENT_TESTING_H
#define AD_EVENT_TESTING_H

#include "Event/AdEventObserver.h"
namespace ve
{
class AdEventTesting{
public:
    AdEventTesting();
    ~AdEventTesting();
private:
    void TestMemberFunc(const ve::AdMouseButtonReleaseEvent &event);

    std::shared_ptr<ve::AdEventObserver> mObserver;
};
}


#endif