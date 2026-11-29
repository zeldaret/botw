#pragma once

#include <prim/seadTypedBitFlag.h>
#include "KingSystem/ActorSystem/actPreActor.h"
#include "KingSystem/Framework/frmBaseProc.h"
#include "KingSystem/Map/mapMubinIter.h"

namespace ksys::act {

// Similar to CheckType
// https://zeldamods.org/wiki/AIDef:Action/LinkTagBaseAction#StaticInstParams
enum LinkTagType : u8 {
    LinkTagAnd = 0,
    LinkTagOr = 1,
    LinkTagNAnd = 2,
    LinkTagNOr = 3,
    LinkTagXOr = 4,
    LinkTagCount = 5,
    LinkTagPulse = 6,
    LinkTagNone = 7,
};

enum LinkTagFlags : u16 {
    Flag_0x0 = 0x0,
    Flag_0x1 = 0x1,  // Init?
    Flag_0x2 = 0x2,  // Found?
    Flag_0x4 = 0x4,
    Flag_0x8 = 0x8,           // Needs Calc
    Flag_0x10_Result = 0x10,  // Counted1
    Flag_0x20 = 0x20,         // Counted2
    Flag_0x40 = 0x40,         //
    Flag_0x80 = 0x80,         // Counted4
    Flag_0x100_SaveFlag_Set = 0x100,
    Flag_0x200_SaveFlag_Clear = 0x200,
    Flag_0x400 = 0x400,
    Flag_0x800 = 0x800,
    Flag_0x1000 = 0x1000,  // CalcRelated
    Flag_0x2000 = 0x2000,  // Changed
    Flag_0x4000 = 0x4000,  // Pulse
    Flag_0x8000 = 0x8000,
};
// https://zeldamods.org/wiki/AIDef:Action/LinkTagBaseAction#MapUnitInstParams
// enum SaveFlagOnOffType : u32 { SetOrClear = 0, SetFlag = 1, ClearFlag = 2 };

enum SaveFlagOnOffBits {
    _unk010 = 0x10,
    _unk030 = 0x30,
    NoChangeSignal = 0x40,
    SetFlag = 0x100,
    ClearFlag = 0x200,

};
template <int s>
struct Wow;
class LinkTag : public frm::BaseProc, public frm::BaseProcJobHandler {
    LinkTag() = default;
    ~LinkTag() = default;

    void* vtable_1b0;  // Missing something here
    void* this_1b8;    // Assigned to base LinkTag instance
    void* calc_1c0;    // Assigned to LinkTag::calc
    s32 _1c8;          // Uncertain, used in init2
    s64 _1d0;          // Uncertain, used in init2
    s32 _1d8;          // Uncertain, used in init2
    LinkTagType mType_1dc;
    u8 _1dd;  // MCMgr Related
    u8 _1de;
    u8 mIndex_1df;
    sead::TypedBitFlag<LinkTagFlags, u16> mFlags_1e0;
    s8 mNumTriggers_1e2;
    bool mBool_1e3;  //
    int mFrame_1e4;  // used in LinkTag::calc
    int mFrame_1e8;  // used in LinkTag::updateIsFlagSetFlag
    sead::Atomic<int> _1ec;
    int _1f0;
    int _1f4;
    map::MubinIter mMubinIter;
    PreActor* mObject;

    void calc();
    InitResult init_() override;
    static bool isFlagSet(bool* flag, bool debug, PreActor* object);
    bool isNAndOrNOr() const;
    void calcCount(bool flag);
    void calcPulse(bool flag);
    void calcOther(bool flag);

    void finalizeInit();
    void prepareForPreDelete();
    void onEnterCalc();
    bool hasJobType_(frm::JobType jobType) override;
    void queueExtraJobPush();
    JobPauseState getJobPauseState_(frm::JobType type) override;
    void canWakeUp();
    bool shouldSkipJobPush_(frm::JobType type) override;
    void prePushJob2();
    void updateIsFlagSetFlag(bool flag, bool flag2, bool flag3);

    void deleteLaterForDeleteAll();
    inline s32 countTriggeredLinksToSelf();

    bool isTriggered(const PreActorLink* object, int index);

    inline bool calcInputs(bool status, void (*op)(bool* status, bool triggered), s8* num_triggers);
};
// Wow<sizeof(frm::BaseProc)> wow1;            // 384
// Wow<sizeof(frm::BaseProcJobHandler)> wow2;  //  48
// Wow<sizeof(LinkTag)> wow3;  // 528

KSYS_CHECK_SIZE_NX150(LinkTag, 0x210);  // 528

bool isLinkTagNAndOrNor();
}  // namespace ksys::act
