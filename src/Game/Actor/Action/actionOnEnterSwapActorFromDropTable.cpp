#include "Game/Actor/Action/actionOnEnterSwapActorFromDropTable.h"

namespace uking::action {

OnEnterSwapActorFromDropTable::OnEnterSwapActorFromDropTable(const InitArg& arg)
    : OnEnterSwapActorBase(arg) {}

OnEnterSwapActorFromDropTable::~OnEnterSwapActorFromDropTable() = default;

bool OnEnterSwapActorFromDropTable::init_(sead::Heap* heap) {
    return OnEnterSwapActorBase::init_(heap);
}

void OnEnterSwapActorFromDropTable::enter_(ksys::act::ai::InlineParamPack* params) {
    OnEnterSwapActorBase::enter_(params);
}

void OnEnterSwapActorFromDropTable::leave_() {
    OnEnterSwapActorBase::leave_();
}

void OnEnterSwapActorFromDropTable::loadParams_() {
    OnEnterSwapActorBase::loadParams_();
    getStaticParam(&mTableName_s, "TableName");
}

void OnEnterSwapActorFromDropTable::calc_() {
    OnEnterSwapActorBase::calc_();
}

}  // namespace uking::action
