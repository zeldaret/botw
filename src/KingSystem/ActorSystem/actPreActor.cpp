#include "KingSystem/ActorSystem/actPreActor.h"
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actInfoData.h"
#include "KingSystem/ActorSystem/actPreActorLink.h"
#include "KingSystem/Framework/frmBaseProcMgr.h"
#include "KingSystem/Game/StagePreActorCache.h"
#include "KingSystem/GameData/gdtManager.h"
#include "KingSystem/Graphics/gfxForestRenderer.h"
#include "KingSystem/Map/mapPlacementMgr.h"
#include "KingSystem/Terrain/teraSystem.h"
#include "KingSystem/Utils/Debug.h"

namespace ksys::act {

// NON_MATCHING
PreActor::PreActor() {
    mHardModeFlags.makeAllZero();
    _b = 0xFF;
    _18 = nullptr;
    _20 = nullptr;
    mProc = nullptr;
    mLinkData = nullptr;
}

PreActor::~PreActor() {
    if (mLinkData != nullptr) {
        mLinkData->release(this, true);
        mLinkData = nullptr;
    }
}

void PreActor::free() {
    mId = 0;
    _10 = nullptr;
    _18 = nullptr;
    _20 = nullptr;

    if (mProc)
        mProc = nullptr;

    mFlags0.reset(Flag0::ResetOnFreed);
    mHardModeFlags.reset(HardModeFlag::ActorCreated);

    if (mFlags0.isOn(Flag0::_80000))
        mFlags0.set(Flag0::_40000);
    else
        mFlags0.set(Flag0::_8);

    if (mLinkData)
        mLinkData->field_57 = 0;
}

// NON_MATCHING
void PreActor::initData(map::MubinIter* iter, u8 idx, u32 actor_data_idx, PreActorInfo* data) {
    mPreActorInfoIdx = 0xFFFF;
    mFlags0.makeAllZero();
    mRevivalGameDataFlagHash = gdt::InvalidHandle;
    mId = 0;
    mActorFlags8.makeAllZero();
    mFlags.makeAllZero();
    mIdx = 0;
    mNumLinksPointingToMe = 0;
    mStaticCompoundActorId = -1;
    _18 = nullptr;
    _20 = nullptr;
    _10 = nullptr;
    _50 = nullptr;
    mTraverseDist = 0.0f;
    mTraverseDistInt = 0;
    mHashId = 0;
    mHardModeFlags.makeAllZero();
    _b = 0xFF;
    mProc = nullptr;
    mLinkData = nullptr;
    iter->tryGetFloatArrayByKey(&mTranslate.x, "Translate");
    mMubinIter = *iter;

    u32 hash = 0;
    iter->tryGetParamUIntByKey(&hash, "HashId");
    if (hash == 0)
        hash = 0xFFFFFFFF;
    mHashId = hash;

    mIdx = idx;
    mFlags0.setDirect(Flag0::_8);
    mNumLinksPointingToMe = 0;
    _10 = nullptr;
    _18 = nullptr;
    _20 = nullptr;
    mStaticCompoundActorId = -1;
    mPreActorInfoIdx = actor_data_idx;
    mProc = nullptr;
    mLinkData = nullptr;
    mActorFlags8 = data->mActorFlags8;

    auto* fr = game::StagePreActorCache::instance()->getForestRenderer();
    if (fr != nullptr) {
        if (fr->findTreeIdxByPos(mTranslate) != -1) {
            mFlags0.set(Flag0::_10);
        }
    }
    initRevivalGameDataFlagAndMiscFlags(data, false);
}

frm::BaseProc* PreActor::tryGetProc(bool force) {
    auto* bpm = frm::BaseProcMgr::instance();
    if (bpm == nullptr || !bpm->isHighPriorityThread())
        return nullptr;
    if (mProc == nullptr)
        return nullptr;

    frm::BaseProc* result = nullptr;
    if (!mProc->isDeleteOrInvalid())
        result = mProc;
    if (mProc->isDeleteOrInvalid() || force)
        return result;

    if (!mProc->isInit())
        bpm->isAccessingProcSafe(mProc, nullptr);
    return mProc;
}

act::Actor* PreActor::tryGetActor(bool force) {
    auto* proc = tryGetProc(force);
    return sead::DynamicCast<act::Actor>(proc);
}

bool PreActor::getActorWithAccessor(frm::BaseProcAccessor& accessor) {
    frm::BaseProcMgr* instance = frm::BaseProcMgr::instance();

    if (instance == nullptr || !instance->isHighPriorityThread() || mProc == nullptr)
        return accessor.acquire(nullptr);

    if (!mProc->isDeleteOrInvalid())
        return accessor.acquire(mProc);

    return accessor.acquire(nullptr);
}

act::Actor* PreActor::getActor() {
    return sead::DynamicCast<act::Actor>(mProc);
}

void PreActor::registerBaseProc(frm::BaseProc* proc) {
    static const char* sActorStateStrings[4] = {"Init", "Calc", "Sleep", "Delete"};

    if (mProc != nullptr && mProc != proc) {
        sead::FixedSafeString<1000> message;
        message.format("%p   (%s:%p:%s) → (%s:%p:%s) \n", this, mProc->getName().cstr(), mProc,
                       sActorStateStrings[static_cast<s32>(mProc->getState())],
                       proc->getName().cstr(), proc,
                       sActorStateStrings[static_cast<s32>(proc->getState())]);
        util::PrintDebug(message);
    }
    setBaseProcDirect(proc);

    mFlags0.set(Flag0::_80);
    mFlags0.reset(Flag0::_80000000);
    mHardModeFlags.set(HardModeFlag::ActorCreated);
}

void PreActor::setBaseProcDirect(frm::BaseProc* proc) {
    mProc = proc;
}

bool PreActor::checkPreActorInfoFlag(const PreActorMgr* pa, PreActorInfo::Flag flag) const {
    return pa->mPreActorInfos[mPreActorInfoIdx].mFlags.isOnBit(flag);
}

bool PreActor::isActiveOrNotMapPassive() const {
    if (mActorFlags8.isOn(ActorFlag8::EnemyOrNpcOrActiveOrAreaOrAirWall))
        return true;

    auto pa = map::PlacementMgr::instance()->mPreActorMgr;
    if (pa == nullptr)
        return false;

    return !checkPreActorInfoFlag(pa, PreActorInfo::Flag::MapPassiveOrPreBuildModel);
}

bool PreActor::isMapConstPassive() const {
    auto actFlags = mActorFlags8;
    if (isNoWorkOrAnchor())
        return true;

    auto pa = map::PlacementMgr::instance()->mPreActorMgr;
    if (pa == nullptr)
        return false;

    if (checkPreActorInfoFlag(pa, PreActorInfo::Flag::_16) ||
        actFlags.isOn(ActorFlag8::EnemyOrNpcOrActiveOrAreaOrAirWall))
        return false;

    return checkPreActorInfoFlag(pa, PreActorInfo::Flag::MapPassiveOrPreBuildModel);
}

bool PreActor::isMapConstPassive(const PreActorMgr* pa) const {
    if (isNoWorkOrAnchor())
        return true;

    if (pa == nullptr)
        return false;

    if (checkPreActorInfoFlag(pa, PreActorInfo::Flag::_16) ||
        mActorFlags8.isOn(ActorFlag8::EnemyOrNpcOrActiveOrAreaOrAirWall))
        return false;

    return checkPreActorInfoFlag(pa, PreActorInfo::Flag::MapPassiveOrPreBuildModel);
}

bool PreActor::isEnemyOrNpc(const PreActorMgr* pa) const {
    return checkPreActorInfoFlag(pa, PreActorInfo::Flag::EnemyOrNpc_DisableFlashback);
}

bool PreActor::isNoWorkOrAnchor() const {
    return mActorFlags8.isZero();
}

f32 PreActor::getDispDistance(const PreActorInfo* data, bool get_diameter, u32 unused,
                              bool ignore_radius) const {
    if (data->mFlags.isOnBit(PreActorInfo::Flag::TraverseDistReset))
        return 0.0;

    f32 dist = getTraverseDist(data, get_diameter, unused, ignore_radius);
    f32 mult = getDispDistanceMultiplier();

    if (dist > 0.0)
        return dist * mult;
    else
        return 100.0 * mult;
}

f32 PreActor::getDispDistance(const PreActorMgr* pa, bool get_diameter, bool ignore_radius) const {
    auto* dat = &pa->mPreActorInfos[mPreActorInfoIdx];
    return getDispDistance(dat, get_diameter, 0, ignore_radius);
}

f32 PreActor::getDispDistance(bool get_diameter, bool ignore_radius) const {
    auto pa = map::PlacementMgr::instance()->mPreActorMgr;
    return getDispDistance(pa, get_diameter, ignore_radius);
}

[[gnu::noinline]] f32 PreActor::getTraverseDist(const PreActorInfo* data, bool get_diameter, u32,
                                                bool ignore_radius) const {
    using DFlag = PreActorInfo::Flag;
    f32 dist = 0.0;

    if (mFlags.isOn(Flag::HasTraversePos) && !ignore_radius) {
        mMubinIter.tryGetParamFloatByKey(&dist, "TraverseRadiusXZ");
        if (get_diameter)
            dist = dist * 2;
    }

    // TODO: inline here?
    if (data->mFlags.isOnBit(DFlag::TraverseDistReset))
        return dist + 0.0;

    if (data->mFlags.isOnBit(DFlag::TraverseDist400) ||
        data->mFlags.isOnBit(DFlag::TraverseDist200) ||
        data->mFlags.isOnBit(DFlag::TraverseDist4000) ||
        data->mFlags.isOnBit(DFlag::TraverseDist800))
        return mTraverseDist + dist;

    if (data->mFlags.isOffBit(DFlag::TraverseDist2000))
        return mTraverseDist + dist;

    return mTraverseDist;
}

f32 PreActor::getTraverseDistForLOD() const {
    using DFlag = PreActorInfo::Flag;
    auto* data = &map::PlacementMgr::instance()->mPreActorMgr->mPreActorInfos[mPreActorInfoIdx];
    f32 dist = 0.0;

    if (data->mFlags.isOnBit(PreActorInfo::Flag::TraverseDistReset))
        return 0.0;
    if (data->mFlags.isOnBit(PreActorInfo::Flag::TraverseDistReset))
        dist = 0.0;
    else if (data->mFlags.isOnBit(DFlag::TraverseDist400) ||
             data->mFlags.isOnBit(DFlag::TraverseDist200) ||
             data->mFlags.isOnBit(DFlag::TraverseDist4000) ||
             data->mFlags.isOnBit(DFlag::TraverseDist800))
        dist = mTraverseDist + 0.0;
    else if (data->mFlags.isOffBit(DFlag::TraverseDist2000))
        dist = mTraverseDist + 0.0;
    else
        dist = mTraverseDist;

    f32 mult = getDispDistanceMultiplier();

    if (dist > 0.0)
        return dist * mult;
    else
        return 100.0 * mult;
}

sead::Vector3f PreActor::getScale() const {
    sead::Vector3f vec;
    mMubinIter.getScale(&vec);
    return vec;
}

const char* PreActor::getUnitConfigName() const {
    auto* mgr = map::PlacementMgr::instance();

    if (mgr != nullptr && mgr->mPreActorMgr != nullptr)
        return mgr->mPreActorMgr->mPreActorInfos[mPreActorInfoIdx].mActorName.cstr();

    return getUnitConfigNameFromByaml();
}

const char* PreActor::getUnitConfigNameFromByaml() const {
    const char* result;
    if (!mMubinIter.tryGetParamStringByKey(&result, "UnitConfigName"))
        result = "";
    return result;
}

PreActor* PreActor::findPlacementLODLinkSource(const PreActorMgr*) const {
    if (!mLinkData)
        return nullptr;

    PreActorLink* result = mLinkData->mLinksToSelf.findLinkWithType(MapLinkDefType::PlacementLOD);
    if (result)
        return result->other_obj;
    return nullptr;
}

PreActor* PreActor::findPlacementLODLinkSource_0(const PreActorMgr*) const {
    if (!mLinkData)
        return nullptr;

    PreActorLink* result = mLinkData->mLinksToSelf.findLinkWithType_0(MapLinkDefType::PlacementLOD);
    if (result)
        return result->other_obj;
    return nullptr;
}

const char* PreActor::getHashIdStringDebug() const {
    return getHashIdStringDebug_0();
}

const char* PreActor::getHashIdStringDebug_0() const {
    act::ActorDebug::HashUnused t;
    const char* terminator;

    if (mMubinIter.tryGetParamUIntByKey(&t.hash, "HashId"))
        terminator = act::ActorDebug::instance()->getNullStr(&t);
    else
        terminator = "";
    return terminator;
}

void PreActor::unlinkProc(bool force) {
    bool set = false;
    auto flag = Flag0::ResetOnUnlinkFailed;

    if (!tera::checkTeraSystemStatus()) {
        auto* thread = sead::ThreadMgr::instance()->getCurrentThread();
        thread->getPriority();
    }
    static_cast<void>(mFlags0.isZero());

    if (force || mFlags0.isOn(Flag0::ActorCreated))
        set = true;
    else if (checkPreActorInfoFlag(map::PlacementMgr::instance()->mPreActorMgr,
                                   PreActorInfo::Flag::RevivalEnable))
        set = isRevivalGameDataFlagOn();

    if (set)
        flag = Flag0::ResetOnUnlink;

    mFlags0.reset(flag);
    mProc = nullptr;
}

bool PreActor::checkRevivalFlag(PreActorInfo::Flag bit) const {
    if (bit == PreActorInfo::Flag::RevivalEnable || bit == PreActorInfo::Flag::RevivalForUsed ||
        bit == PreActorInfo::Flag::RevivalForDrop) {
        if (getPreActorInfo().mFlags.isOffBit(bit))
            return false;
        return isRevivalGameDataFlagOn();
    }
    return false;
}

bool PreActor::isRevivalGameDataFlagOn() const {
    bool x = false;
    gdt::Manager::instance()->getBool(mRevivalGameDataFlagHash, &x, true);
    return x;
}

void PreActor::setRevivalFlagValueIf(PreActorInfo::Flag bit, bool value) {
    if (bit == PreActorInfo::Flag::RevivalEnable || bit == PreActorInfo::Flag::RevivalForUsed ||
        bit == PreActorInfo::Flag::RevivalForDrop) {
        if (getPreActorInfo().mFlags.isOnBit(bit)) {
            setRevivalFlagValue(value);
        }
    }
}

void PreActor::setRevivalFlagValue(bool value) {
    gdt::Manager::instance()->setBoolNoCheck(value, mRevivalGameDataFlagHash);
}

// NON_MATCHING
bool PreActor::x_18() const {
    act::InfoData::InvalidLifeConditions info;
    const char* s;
    auto* id = act::InfoData::instance();

    if (map::PlacementMgr::instance() != nullptr &&
        map::PlacementMgr::instance()->mPreActorMgr != nullptr)
        s = map::PlacementMgr::instance()
                ->mPreActorMgr->mPreActorInfos[mPreActorInfoIdx]
                .mActorName.cstr();
    else
        s = getUnitConfigNameFromByaml();
    id->getInvalidLifeConditions(s, info);

    sead::Vector3f temp = mTranslate;
    return !id->sub_7100D30DF8(info, temp);
}

bool PreActor::setupTargetLinks(PreActor* src, PreActorLink* link, sead::Heap* heap) {
    if (mNumLinksPointingToMe == 0)
        return false;

    if (mLinkData == nullptr) {
        mLinkData = new (heap) PreActorLinkData();
        if (mLinkData == nullptr)
            return false;
    }

    if (!mLinkData->mLinksToSelf.links.isBufferReady()) {
        if (!mLinkData->allocLinksToSelf(mNumLinksPointingToMe, heap))
            return false;
    }

    return mLinkData->addTargetLinkAndReadParams(src, link, this);
}

bool PreActor::checkCreateOrDeleteLinkRevival() const {
    if (mLinkData != nullptr)
        return mLinkData->checkCreateOrDeleteLinkRevival();
    return false;
}

bool PreActor::shouldSkipSpawn() const {
    if (checkTraverseFlags() || shouldSkipSpawn_(false))
        return true;
    return checkCreateOrDeleteLinkRevival();
}

bool PreActor::checkTraverseFlags() const {
    return mFlags0.isOn(Flag0::_500400);
}

// NON_MATCHING
bool PreActor::x_20() const {
    if (getPreActorInfo().mFlags.isOffBit(PreActorInfo::Flag::RevivalEnable))
        return false;

    if (mFlags0.isOff(Flag0::_400400))
        return false;

    if (!shouldSkipSpawn_(false)) {
        return checkCreateOrDeleteLinkRevival();
    }
    return false;
}

void PreActor::onBaseProcCreated(frm::BaseProc* actor) {
    if (actor != nullptr) {
        registerBaseProc(actor);
        mFlags0.set(Flag0::ActorCreated);
    } else {
        mFlags0.reset(Flag0::_80002106);
    }
}

void PreActor::spawnGenGroupActorsIfNeeded(PreActor* obj) {
    if (mLinkData != nullptr)
        mLinkData->spawnGenGroupActors(obj);
}

void PreActor::promoteMapPassiveToActiveMaybe() {
    if (mActorFlags8.isOn(ActorFlag8::MapPassive) ||
        mActorFlags8.isOn(ActorFlag8::PreBuildModelMaybe)) {
        mActorFlags8.reset(ActorFlag8::MapPassive);
        mActorFlags8.reset(ActorFlag8::PreBuildModelMaybe);
        mActorFlags8.set(ActorFlag8::EnemyOrNpcOrActiveOrAreaOrAirWall);
    }
}

void* PreActor::getRails() const {
    return getRails_0();
}

void* PreActor::getRails_0() const {
    if (mLinkData == nullptr)
        return nullptr;
    return mLinkData->mRails;
}

bool PreActor::allocLinkData(sead::Heap* heap) {
    mLinkData = new (heap) PreActorLinkData;
    return mLinkData != nullptr;
}

bool PreActor::hasGenGroup() const {
    if (!mLinkData)
        return false;
    return mLinkData->mGenGroup != nullptr;
}

void PreActor::incrementLinkNum() {
    if (mNumLinksPointingToMe != 0xFF) {
        mNumLinksPointingToMe++;
        return;
    }

    if (sead::SafeString(getUnitConfigName()) == "LinkTagNone") {
        // More than 255 actors are specified in one generation group.
        // If it is not a test, consult the programmer.
        game::printDebugMsg(this,
                            "一つの生成グループに 255 以上のアクタが指定されています。"
                            "テストで無ければプログラマに相談",
                            nullptr);
        return;
    }

    // We have exceeded the expected number of links.
    // If it's not a test, talk to your programmer.
    game::printDebugMsg(this, "リンクの想定数を越えました。テストで無ければプログラマに相談",
                        nullptr);
}

void PreActor::decrementLinkNum() {
    if (mNumLinksPointingToMe != 0)
        --mNumLinksPointingToMe;
}

sead::Vector3f PreActor::getRotate() const {
    sead::Vector3f result;
    mMubinIter.getRotate(&result);
    return result;
}

// NON_MATCHING: Vec3f copy incorrect
void PreActor::getTraversePosAndLoadDistance(sead::Vector3f* traverse_pos, f32* load_dist) const {
    if (mFlags.isOn(Flag::HasTraversePos))
        mMubinIter.tryGetFloatArrayByKey(&traverse_pos->x, "TraversePos");
    else
        *traverse_pos = mTranslate;
    *load_dist = getLoadDistance(false);
}

void PreActor::getUniqueName(const char** out) const {
    if (mFlags.isOff(Flag::HasUniqueName) || !mMubinIter.tryGetParamStringByKey(out, "UniqueName"))
        *out = "";
}

void PreActor::setTranslate(const sead::Vector3f& translate) {
    mTranslate = translate;
}

bool isAreaOrTagProfile(const sead::SafeString name) {
    return name == "Area" || name.findIndex("AreaManagement") != -1 || name == "ComplexTag" ||
           name == "SoleTag" || name == "EvenTag" || name == "SpotSgmTag";
}

}  // namespace ksys::act
