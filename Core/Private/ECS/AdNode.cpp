#include "ECS/AdNode.h"
namespace ve
{
    void AdNode::SetParent(AdNode *node)
    {
        mParent = node;
        if (node)
        {
            node->AddChild(this);
        }
    }

void AdNode::AddChild(AdNode *child)
{
    if(child->HasParent())
    {
        child->GetParent()->RemoveChild(child);
    }
    child->mParent = this;
    mChildren.push_back(child);
}

void AdNode::RemoveChild(AdNode *child)
{
    if(!HasChildren()){
        return;
    }
    for( auto it=mChildren.begin();it!=mChildren.end();it++){//end 不是最后一个元素的位置，而是最后一个元素后面那个“哨兵位置”
        if(*it ==child){
            mChildren.erase(it);
            break;
        }
    }
}
}