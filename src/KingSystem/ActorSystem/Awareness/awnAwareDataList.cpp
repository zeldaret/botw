
#include "KingSystem/ActorSystem/Awareness/awnAwareDataList.h"
#include "KingSystem/ActorSystem/Awareness/actAwarenessInstance.h"

namespace ksys::awn {

AwareDataList::AwareDataList() = default;

AwareDataList::~AwareDataList() {
    mArray.freeBuffer();
};

void AwareDataList::freeBuffer() {
    mArray.freeBuffer();
}

bool AwareDataList::allocBuffer(int count, sead::Heap* heap) {
    mArray.allocBuffer(count, heap);
    return mArray.data() != nullptr;
}

void AwareDataList::resetMaybe() {}

AwarenessSource* AwareDataList::at(int index) {
    return mArray.at(index);
}

// NON_MATCHING: Unimplemented, will do later
void AwareDataList::add() {}

// NON_MATCHING: Looks like an inline of sead::ObjArray insert
void AwareDataList::insert(s32 index, const AwarenessSource& item) {
    return mArray.insert(index, item);
}

AwarenessFilter::~AwarenessFilter() {
    if (mAwarenessInstance) {
        mAwarenessInstance->unlinkListNode(this);
    }
}

}  // namespace ksys::awn
