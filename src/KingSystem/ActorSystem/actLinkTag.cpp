
#include "KingSystem/ActorSystem/actLinkTag.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/ActorSystem/actPreActorLink.h"
#include "KingSystem/Framework/frmBaseProcMgr.h"
#include "KingSystem/GameData/gdtManager.h"

namespace ksys::act {
frm::BaseProc::InitResult LinkTag::init_() {
    if (mName == "LinkTagOr") {
        mType_1dc = LinkTagOr;
    } else if (mName == "LinkTagNOr") {
        mType_1dc = LinkTagNOr;
    } else if (mName == "LinkTagNAnd") {
        mType_1dc = LinkTagNAnd;
    } else if (mName == "LinkTagXOr") {
        mType_1dc = LinkTagXOr;
    } else if (mName == "LinkTagAnd") {
        mType_1dc = LinkTagAnd;
    } else if (mName == "LinkTagCount") {
        mType_1dc = LinkTagCount;
    } else if (mName == "LinkTagPulse") {
        mType_1dc = LinkTagPulse;
    } else if (mName == "LinkTagNone") {
        mType_1dc = LinkTagNone;
    } else {
    }
    if (mName == "LinkTagNAnd" || mName == "LinkTagNOr") {
        mFlags_1e0.set(Flag_0x4);
    }

    const auto& iter = mMubinIter;

    auto flag = false;
    if (iter.tryGetParamBoolByKey(&flag, "NoChangeSignal") && flag) {
        mFlags_1e0.set(Flag_0x40);
    }
    s32 flagType = 0;
    if (mMubinIter.tryGetParamIntByKey(&flagType, "SaveFlagOnOffType")) {
        switch (flagType) {
        case 1:
            mFlags_1e0.set(Flag_0x100_SaveFlag_Set);  // Set the Flag
            break;
        case 2:
            mFlags_1e0.set(Flag_0x200_SaveFlag_Clear);  // Clear the Flag
            break;
        }
    }
    bool value1 = false;
    isFlagSet(&value1, false, mObject);
    bool value2 = value1;
    updateIsFlagSetFlag(value2, 1, 1);

    auto flags = mFlags_1e0;
    if (value2) {
        flags.set(Flag_0x10_Result);
        mFlags_1e0 = flags;
        _1d0 = -1;
        _1d8 = -1;
        flags.set(Flag_0x20);
    } else {
        flags.reset(Flag_0x10_Result);
        _1d8 = 0;
        _1d0 = 0;
        mFlags_1e0 = flags;
        flags.reset(Flag_0x20);
    }
    mFlags_1e0 = flags;
    return InitResult::Ok;
}

// NON_MATCHING: Short function
bool LinkTag::isNAndOrNOr() const {
    return mName == "LinkTagNAnd" || mName == "LinkTagNOr";
}

inline bool LinkTag::calcInputs(bool status, void (*op)(bool* status, bool triggered),
                                s8* num_triggers) {
    s8 dummy = 0;
    if (num_triggers == nullptr)
        num_triggers = &dummy;

    if (mObject && mObject->getLinkData()) {
        auto& links = mObject->getLinkData()->mLinksToSelf.links;
        const s32 num_links = sead::Mathi::min(links.size(), 0x60);

        for (s32 idx = 0; idx < num_links; ++idx) {
            auto& link = links[idx];
            if (link.type >= MapLinkDefType::Create)
                continue;

            const bool triggered = isTriggered(&link, idx);
            (*op)(&status, triggered);
            if (triggered)
                *num_triggers += 1;
        }
    }
    return status;
}

// Helper function for LinkTag::calcInputs()
void noop(bool* status, bool triggered) {}
void andop(bool* status, bool triggered) {
    *status = *status & triggered;
}
void andor(bool* status, bool triggered) {
    *status = *status | triggered;
}
void andxor(bool* status, bool triggered) {
    *status = *status != triggered;
}

void LinkTag::calcCount(bool flag) {
    if (mFlags_1e0.isOff(Flag_0x1) || !mObject) {
        return;
    }
    s8 count = 0;
    calcInputs(true, noop, &count);
    mFlags_1e0.reset(Flag_0x10_Result);

    if (count == mNumTriggers_1e2) {
        return;
    }

    mNumTriggers_1e2 = count;
    auto gdt = ksys::gdt::Manager::instance();
    gdt->setS32NoCheck(mNumTriggers_1e2, mObject->getRevivalGameDataFlagHash());
    updateIsFlagSetFlag(mNumTriggers_1e2 > 0, 0, flag);
}

bool LinkTag::hasJobType_(frm::JobType jobType) {
    if (jobType != frm::JobType::Signal) {
        return false;
    }
    if (mFlags_1e0.isOn(Flag_0x4000)) {
        return true;
    }
    if (mObject && mObject->getRevivalGameDataFlagHash() != gdt::InvalidHandle) {
        return true;
    }
    return mType_1dc == LinkTagPulse;
}

frm::BaseProc::JobPauseState LinkTag::getJobPauseState_(frm::JobType type) {
    return JobPauseState::NotPaused;
}

bool LinkTag::shouldSkipJobPush_(frm::JobType type) {
    s32 size = frm::BaseProcMgr::instance()->getCurrentJobRequestArrayIdx();
    size = 1 << size;  // Check if size is less than 32
    if ((size & _1ec) == 0) {
        return mFlags_1e0.isOff(Flag_0x1000) && mFlags_1e0.isOff(Flag_0x2000);
    }
    return true;
}

void LinkTag::deleteLaterForDeleteAll() {
    if (mObject && deleteLater(BaseProc::DeleteReason::Default)) {
        mObject->setFlags0(PreActor::Flag0::ActorCreated);
    }
}

}  // namespace ksys::act
