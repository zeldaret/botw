#include "Game/Actor/Query/queryIsOnEnterDungeonFlag.h"
#include <evfl/Query.h>
#include "Game/Framework/gameStageInfo.h"
#include "Game/gdtCommonFlags.h"

namespace uking::query {

IsOnEnterDungeonFlag::IsOnEnterDungeonFlag(const InitArg& arg) : ksys::act::ai::Query(arg) {}

IsOnEnterDungeonFlag::~IsOnEnterDungeonFlag() = default;

int IsOnEnterDungeonFlag::doQuery() {
    return isDungeonEntered(StageInfo::getCurrentMapName(), false);
}

void IsOnEnterDungeonFlag::loadParams(const evfl::QueryArg& arg) {}

void IsOnEnterDungeonFlag::loadParams() {}

}  // namespace uking::query
