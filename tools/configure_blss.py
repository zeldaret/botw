# This script is temporary, for the work-in-progress BOTW Label Sync System (BLSS).
# The configuration depends on the symbols. This script is committed first before
# the full system is ready so the symbols can be tracked through renames.
# When the large refactoring is done and the config format is finalized,
# the static parts of the script will become static TOML or YAML files,
# and the script will be only for the configs that need to be dynamically generated.

import json
import sys

match sys.argv[1]:
    case "dwarf.type-parser.abandon-typedefs":
        output = [
            # internal alias that conflicts for Ai factory and Action factory
            "^uking::Factory$"
        ]

    case "dwarf.type-optimizer.pick-union-member":
        output = [
            # TODO: test if IDA can handle deeply nested unions now, if so remove this
            { "regex": "^uking::ui::PouchItem::Data$", "members": ["cook", "weapon"], "pick": 0 },
        ]

    case "dwarf.type-optimizer.keep":
        # Type names matched here will not be eliminated
        output = [
            "^hkpDynamicsCpIdMgr$",
            "^hkpConstraintAtom$",

            "^ksys::game::WeaponBase", # empty class right now
            "^ksys::act::PlayerBase",  # empty class right now
            "^ksys::phys::RigidBodyDynamicInstanceParam", # remove if same thing
            "^ksys::act::AIProgram::.*Def$",
            "^uking::PlayReport", # todo: remove if same thing
            "MubinIter",
            "CFExcept$",
            "BoneControl::Bone$",
        ]

    case "dwarf.name-resolver.rules":
        output = [ # type name preference - preferred to not-preferred
            "^sead::OffsetList<",
            "^sead::Atomic<",
            "^sead::Vector..$",
            "^sead::Vector.<[^>:]*>$",
            "^sead::Quatf",
            "^sead::Quat",
            "^sead::Matrix",
            "^sead::BoundBox.f",

            # Prefer non templatized strings
            "SafeString$",
            "StringBuilder$",

            "^sead::ListImpl$",
            "^sead::Thread",

            "^agl::utl::Parameter<",

            "^hkMatrix.f",
            "^hkMatrix",
            "^hkArrayBase",
            "^hk.*f$", # f ones are more specific
            "^hkpShape$", # f ones are more specific

            # fine tunes
            "^sead::TaskBase::CreateArg$",
            "^sead::Stream$",
            "^sead::IDelegateR<sead::SafeString\\*>$",
            "^nn::gfx::ResUserData$",
            "^nn::gfx::CommandBuffer$",
            "^nn::gfx::MemoryPool$",
            "^nn::gfx::.*ImplData<",
            "^agl::utl::ParameterType$",
            "^xlink2::ResContainerParam$",
            "^xlink2::Handle$",
            "^evfl::VariablePack::VariableType$",

            "^uking::ui::PouchItem::Data$",
            "^ksys::phys::SystemData::LayerMatrix$",

            "^ksys",


            "<default>", # matches anything not listed

            # disliked names (less-disliked to more-disliked)
            "^ksys::.*::CollisionMasks$",
            "^ksys::.*::KeyType$",
            "^ksys::.*::ConfigType$",
            "^ksys::.*::type$",
            "^ksys::act::.*Parser::Value$",
            "^ksys::gdt::Flag<", # use non-templatized flag types

            "^agl::GPUMemAddrBase$",
            "^agl::GPUMemBlockT",
            "^agl::ResArrayData<",
            "^agl::utl::AtomicPtrArray<",
            "^ore::TStringView",
            "^ore::SelfDestructingArray<",
            "^evfl::.*::FlowchartRange$",
            "^evfl::.*::FloatRange$",

            "^hk.*::Allocator$",
            "^hk.*::Stack$",
            "^hk.*::ShapeType$",
            "^hk.*::ShapeTypeEnum$",

            "^sead::.*::Vector\\d$",
            "^sead::Vector.<",
            "^sead::BaseVec.<",
            "^sead::BoundBox.<.*::Vector",
            "^sead::PtrArray<",
            # sead generic containers - these don't depend on the concrete type T
            "^sead::TList",
            # use more specific callback/event type if available
            "^sead::IDelegate",
            "^sead::DelegateEvent<",
            "^sead::Policies",

            # nn detail vs api types
            "^nn::os.*Type$",
            "^nn::gfx.*Data$",
            "^nn::gfx.*InfoType$",
            "^nn::g3d.*Data$",
            "^nn::util.*Data$",

            "remove_const_t",
            "::value_type$",
            # nvn C struct/enum internal names
            "_enum$",
            "_rec$",
        ]

    case "dwarf.name-resolver.test":
        output = [ # [ preferred , not preferred ]
            ["sead::Heap", "std::remove_const_t<sead::Heap>"],
            ["sead::SafeString", "sead::SafeStringBase<u8>"],
            ["sead::ListImpl", "sead::TList<Whatever>"],
            ["sead::ListImpl", "sead::ThreadList"],
            ["sead::BufferedSafeString", "sead::BufferedSafeStringBase<u8>"],
            ["sead::PtrArrayImpl", "sead::PtrArray<Whatever>"],

            ["sead::Vector2f", "sead::Vector2<f32>"],
            ["sead::Vector2f", "sead::BoundBox2f::Vector2"],
            ["sead::Vector2f", "sead::BaseVec2<f32>"],
            ["sead::Vector2i", "sead::Vector2<i32>"],
            ["sead::Vector2i", "sead::BoundBox2<i32>::Vector2"],
            ["sead::Vector2i", "sead::BaseVec2<i32>"],
            ["sead::BoundBox2f", "sead::BoundBox2<f32>"],
            ["sead::Quatf", "sead::Quat<f32>"],
            ["sead::Quatf", "sead::BaseQuat<f32>"],
            ["sead::Quatf", "sead::Vector3CalcCommon<f32>::Quat"],
            ["sead::Quat", "sead::Matrix33CalcCommon<f32>::Quat"],
            ["sead::Vector3f", "sead::Vector3<f32>"],
            ["sead::Vector3f", "sead::BoundBox3f::Vector3"],
            ["sead::Vector3f", "sead::BaseVec3<f32>"],
            ["sead::Vector3f", "sead::QuatCalcCommon<f32>::Vec3"],
            ["sead::Vector3<u32>", "sead::BoundBox3<u32>::Vector3"],
            ["sead::Vector3<u32>", "sead::BaseVec3<u32>"],

            ["sead::ThreadListNode", "sead::TListNode<sead::Thread*>"],

            ["agl::utl::Parameter<i32>", "ksys::act::ASIntArrayParser::Value"],
            ["agl::ResShaderVariationArrayData", "agl::ResArrayData<agl::ResShaderVariationData>"],

            ["ksys::res::GameSaveData::Flag", "std:__1::__iterator_traits_impl<struct83ecadea, 1>"],

            ["GLSLCspecializationBatch", "GLSLCspecializationBatch_rec"],
            ["GLSLCoptLevel", "GLSLCoptLevel_enum"],
            ["hkSweptTransformf", "hkSweptTransform"],
            ["hkMatrix3f", "hkMatrix3"],
        ]

    case other:
        raise Exception("not a valid input to configure_blss.py: " + other) # noqa: TRY002

print(json.dumps(output))
