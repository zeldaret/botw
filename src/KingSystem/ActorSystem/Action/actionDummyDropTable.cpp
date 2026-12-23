#include "KingSystem/ActorSystem/Action/actionDummyDropTable.h"

namespace ksys::act::ai {

DummyDropTable::DummyDropTable(const InitArg& arg) : DummyAction(arg) {}

DummyDropTable::~DummyDropTable() = default;

bool DummyDropTable::init_(sead::Heap* heap) {
    return DummyAction::init_(heap);
}

void DummyDropTable::enter_(InlineParamPack* params) {
    DummyAction::enter_(params);
}

void DummyDropTable::leave_() {
    DummyAction::leave_();
}

void DummyDropTable::loadParams_() {
    DummyAction::loadParams_();
    getMapUnitParam(&mDropTable_m, "DropTable");
}

void DummyDropTable::calc_() {
    DummyAction::calc_();
}

}  // namespace ksys::act::ai
