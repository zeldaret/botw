#include "KingSystem/ActorSystem/actUMiiResource.h"

namespace ksys::act {

UMiiResource::UMiiResource() : ParamIO("umii", 0) {}

UMiiResource::~UMiiResource() = default;

bool UMiiResource::parse_(u8* data, size_t, sead::Heap*) {
    agl::utl::ResParameterArchive archive{data + mAllocSize};
    mArchive = archive;
    return true;
}

}  // namespace ksys::act
