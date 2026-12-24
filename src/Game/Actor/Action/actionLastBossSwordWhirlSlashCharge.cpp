#include "Game/Actor/Action/actionLastBossSwordWhirlSlashCharge.h"

namespace uking::action {

LastBossSwordWhirlSlashCharge::LastBossSwordWhirlSlashCharge(const InitArg& arg)
    : ksys::act::ai::Action(arg) {}

LastBossSwordWhirlSlashCharge::~LastBossSwordWhirlSlashCharge() = default;

bool LastBossSwordWhirlSlashCharge::init_(sead::Heap* heap) {
    return ksys::act::ai::Action::init_(heap);
}

void LastBossSwordWhirlSlashCharge::enter_(ksys::act::ai::InlineParamPack* params) {
    ksys::act::ai::Action::enter_(params);
}

void LastBossSwordWhirlSlashCharge::leave_() {
    ksys::act::ai::Action::leave_();
}

void LastBossSwordWhirlSlashCharge::loadParams_() {
    getStaticParam(&mChargeTime_s, "ChargeTime");
    getStaticParam(&mInitSpeed_s, "InitSpeed");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void LastBossSwordWhirlSlashCharge::calc_() {
    ksys::act::ai::Action::calc_();
}

}  // namespace uking::action
