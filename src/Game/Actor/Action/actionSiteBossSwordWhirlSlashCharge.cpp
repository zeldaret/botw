#include "Game/Actor/Action/actionSiteBossSwordWhirlSlashCharge.h"

namespace uking::action {

SiteBossSwordWhirlSlashCharge::SiteBossSwordWhirlSlashCharge(const InitArg& arg)
    : LastBossSwordWhirlSlashCharge(arg) {}

SiteBossSwordWhirlSlashCharge::~SiteBossSwordWhirlSlashCharge() = default;

bool SiteBossSwordWhirlSlashCharge::init_(sead::Heap* heap) {
    return LastBossSwordWhirlSlashCharge::init_(heap);
}

void SiteBossSwordWhirlSlashCharge::enter_(ksys::act::ai::InlineParamPack* params) {
    LastBossSwordWhirlSlashCharge::enter_(params);
}

void SiteBossSwordWhirlSlashCharge::leave_() {
    LastBossSwordWhirlSlashCharge::leave_();
}

void SiteBossSwordWhirlSlashCharge::loadParams_() {
    LastBossSwordWhirlSlashCharge::loadParams_();
}

void SiteBossSwordWhirlSlashCharge::calc_() {
    LastBossSwordWhirlSlashCharge::calc_();
}

}  // namespace uking::action
