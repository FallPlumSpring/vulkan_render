#ifndef ADNODE_H
#define ADNODE_H
#include "AdUUID.h"
namespace ve
{
    class AdNode
    {
    public:
        AdNode() = default;
        virtual ~AdNode() = default;
        AdUUID GetId() const { return mId; }
        void SetId(AdUUID id) { mId = id; }
        const std::string &GetName() const { return mName; }
        void SetName(const std::string &name) { mName = name; }

        bool HasParent() const { return mParent != nullptr; }

        AdNode *GetParent() const { return mParent; }
        void SetParent(AdNode *node);
        bool HasChildren() const { return !mChildren.empty(); }
        const std::vector<AdNode *> &GetChildren() const { return mChildren; }
        void AddChild(AdNode *child);

        void RemoveChild(AdNode *child);

    private:
        AdUUID mId = 0;
        std::string mName;
        AdNode *mParent = nullptr; // 存指针
        std::vector<AdNode *> mChildren;
    };
}
#endif