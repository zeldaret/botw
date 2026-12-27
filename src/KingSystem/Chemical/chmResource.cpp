#include "KingSystem/Chemical/chmResource.h"

namespace ksys::chm {

SEAD_SINGLETON_DISPOSER_IMPL(Resource)

Resource::~Resource() {
    mMaterials.freeBuffer();
    mWorlds.freeBuffer();
}

void Resource::init(sead::Heap* heap) {
    mMaterials.allocBufferAssert(128, heap);
    mElements.allocBufferAssert(128, heap);
    mWorlds.allocBufferAssert(8, heap);

    addList(&mWorldList, "world");
    addList(&mMaterialList, "material");
    addList(&mElementList, "element");

    for (auto it = mWorlds.begin(), end = mWorlds.end(); it != end; ++it)
        mWorldList.addObj(&*it, sead::FormatFixedSafeString<1024>("%d", it.getIndex()));
    for (auto it = mMaterials.begin(), end = mMaterials.end(); it != end; ++it)
        mMaterialList.addObj(&*it, sead::FormatFixedSafeString<1024>("%d", it.getIndex()));
    for (auto it = mElements.begin(), end = mElements.end(); it != end; ++it)
        mElementList.addObj(&*it, sead::FormatFixedSafeString<1024>("%d", it.getIndex()));
}

const Resource::World& Resource::getWorld(const sead::SafeString& name) const {
    for (auto it = mWorlds.begin(), end = mWorlds.end(); it != end; ++it) {
        if (name == it->id.ref())
            return *it;
    }
    return mDummyWorld;
}

const Resource::Material& Resource::getMaterial(const sead::SafeString& name) const {
    for (auto it = mMaterials.begin(), end = mMaterials.end(); it != end; ++it) {
        if (name == it->id.ref())
            return *it;
    }
    return mDummyMaterial;
}

const Resource::Element& Resource::getElement(const sead::SafeString& name) const {
    for (auto it = mElements.begin(), end = mElements.end(); it != end; ++it) {
        if (name == it->name.ref())
            return *it;
    }
    return mDummyElement;
}

}  // namespace ksys::chm
