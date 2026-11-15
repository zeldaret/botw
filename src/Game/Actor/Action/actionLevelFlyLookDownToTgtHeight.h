#pragma once

#include "Game/Actor/Action/actionLevelFlyToTgtHeight.h"
#include "KingSystem/ActorSystem/actAiAction.h"

namespace uking::action {

class LevelFlyLookDownToTgtHeight : public LevelFlyToTgtHeight {
    SEAD_RTTI_OVERRIDE(LevelFlyLookDownToTgtHeight, LevelFlyToTgtHeight)
public:
    explicit LevelFlyLookDownToTgtHeight(const InitArg& arg);
    ~LevelFlyLookDownToTgtHeight() override;

    bool init_(sead::Heap* heap) override;
    void enter_(ksys::act::ai::InlineParamPack* params) override;
    void leave_() override;
    void loadParams_() override;

protected:
    void calc_() override;
};

}  // namespace uking::action
