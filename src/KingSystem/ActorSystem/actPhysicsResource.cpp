#include "KingSystem/ActorSystem/actPhysicsResource.h"

namespace ksys::act {

void PhysicsResource::doCreate_(u8* buffer, u32 buffer_size, sead::Heap* heap) {}

bool PhysicsResource::parse_(u8* data, size_t size, sead::Heap* heap) {
    if (!data)
        return true;

    mParamSet.parse(this, agl::utl::ResParameterArchive{data}, heap);
    return true;
}

}  // namespace ksys::act
