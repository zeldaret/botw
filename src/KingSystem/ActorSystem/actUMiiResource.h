#pragma once

#include <utility/aglResParameter.h>
#include "KingSystem/Resource/resResource.h"
#include "KingSystem/Utils/ParamIO.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::act {

class UMiiResource : public ParamIO, public res::Resource {
    SEAD_RTTI_OVERRIDE(UMiiResource, res::Resource)
public:
    UMiiResource();
    ~UMiiResource() override;

    agl::utl::ResParameterArchive getArchive() const { return mArchive; }

    bool needsParse() const override { return true; }
    bool m2_() override { return mArchive.isValid(); }
    void doCreate_(u8*, u32, sead::Heap*) override {}
    bool parse_(u8* data, size_t size, sead::Heap* heap) override;

private:
    agl::utl::ResParameterArchive mArchive{};
};
KSYS_CHECK_SIZE_NX150(UMiiResource, 0x2b8);

}  // namespace ksys::act
