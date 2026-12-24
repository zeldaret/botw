#include "Game/Actor/Action/actionDragonFollow.h"

namespace uking::action {

DragonFollow::DragonFollow(const InitArg& arg) : AoCChallengeRing(arg) {}

DragonFollow::~DragonFollow() = default;

bool DragonFollow::init_(sead::Heap* heap) {
    return AoCChallengeRing::init_(heap);
}

void DragonFollow::enter_(ksys::act::ai::InlineParamPack* params) {
    AoCChallengeRing::enter_(params);
}

void DragonFollow::leave_() {
    AoCChallengeRing::leave_();
}

void DragonFollow::loadParams_() {
    AoCChallengeRing::loadParams_();
    getStaticParam(&mDungeonName_s, "DungeonName");
}

void DragonFollow::calc_() {
    AoCChallengeRing::calc_();
}

}  // namespace uking::action
