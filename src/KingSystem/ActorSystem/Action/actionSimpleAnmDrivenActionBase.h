#pragma once

#include "KingSystem/ActorSystem/actAiAction.h"

namespace ksys::act::ai {

class SimpleAnmDrivenActionBase : public Action {
    SEAD_RTTI_OVERRIDE(SimpleAnmDrivenActionBase, Action)
public:
    explicit SimpleAnmDrivenActionBase(const InitArg& arg);
    ~SimpleAnmDrivenActionBase() override;

    bool init_(sead::Heap* heap) override;
    void enter_(InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
};

}  // namespace ksys::act::ai
