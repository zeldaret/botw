#include "Game/Actor/Action/actionOnEnterSwapDropTableActor.h"

namespace uking::action {

OnEnterSwapDropTableActor::OnEnterSwapDropTableActor(const InitArg& arg)
    : OnEnterSwapActorFromDropTable(arg) {}

OnEnterSwapDropTableActor::~OnEnterSwapDropTableActor() = default;

bool OnEnterSwapDropTableActor::init_(sead::Heap* heap) {
    return OnEnterSwapActorFromDropTable::init_(heap);
}

void OnEnterSwapDropTableActor::enter_(ksys::act::ai::InlineParamPack* params) {
    OnEnterSwapActorFromDropTable::enter_(params);
}

void OnEnterSwapDropTableActor::leave_() {
    OnEnterSwapActorFromDropTable::leave_();
}

void OnEnterSwapDropTableActor::loadParams_() {
    OnEnterSwapActorFromDropTable::loadParams_();
    getStaticParam(&mDieType_s, "DieType");
}

void OnEnterSwapDropTableActor::calc_() {
    OnEnterSwapActorFromDropTable::calc_();
}

}  // namespace uking::action
