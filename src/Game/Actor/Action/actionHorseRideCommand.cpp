#include "Game/Actor/Action/actionHorseRideCommand.h"

namespace uking::action {

HorseRideCommand::HorseRideCommand(const InitArg& arg) : HorseRideOneTimeLookASPlay(arg) {}

HorseRideCommand::~HorseRideCommand() = default;

bool HorseRideCommand::init_(sead::Heap* heap) {
    return HorseRideOneTimeLookASPlay::init_(heap);
}

void HorseRideCommand::enter_(ksys::act::ai::InlineParamPack* params) {
    HorseRideOneTimeLookASPlay::enter_(params);
}

void HorseRideCommand::leave_() {
    HorseRideOneTimeLookASPlay::leave_();
}

void HorseRideCommand::loadParams_() {
    HorseRideOneTimeLookASPlay::loadParams_();
    getStaticParam(&mCommandTiming_s, "CommandTiming");
}

void HorseRideCommand::calc_() {
    HorseRideOneTimeLookASPlay::calc_();
}

}  // namespace uking::action
