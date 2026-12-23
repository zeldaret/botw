#pragma once

#include "KingSystem/ActorSystem/actQuery.h"

namespace uking::query {

class CheckGiveReward : public ksys::act::ai::Query {
    SEAD_RTTI_OVERRIDE(CheckGiveReward, Query)
public:
    explicit CheckGiveReward(const InitArg& arg);
    ~CheckGiveReward() override;
    int doQuery() override;
};

}  // namespace uking::query
