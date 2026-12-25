
#pragma once

#include <container/seadObjArray.h>
#include <math/seadMatrix.h>
#include <math/seadVector.h>
#include <prim/seadRuntimeTypeInfo.h>
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Types.h"

namespace ksys::awn {

class AwarenessSourceBase {
    SEAD_RTTI_BASE(AwarenessSourceBase)
public:
    AwarenessSourceBase() = default;
    virtual ~AwarenessSourceBase() = default;  // 2,3 0x10, 0x18

    virtual float getWeightedLevel(int index) = 0;                // 4  0x20
    virtual void testFlag() = 0;                                  // 5  0x28
    virtual u16* getFlags() = 0;                                  // 6  0x30
    virtual void getPosition() = 0;                               // 7  0x38
    virtual void getVelocity() = 0;                               // 8  0x40
    virtual void setLevel(float value, int index) = 0;            // 9  0x48
    virtual void setFlag() = 0;                                   // 10 0x50
    virtual void resetForCalcMaybe(u64 par);                      // 11 0x58
    virtual void emitToAwareness(u64 par);                        // 12 0x60
    virtual float getRadius();                                    // 13 0x68
    virtual bool copyFrom(const AwarenessSourceBase* other) = 0;  // 14 0x70
    virtual void resetLevels() = 0;                               // 15 0x78
    virtual void isSameSource() = 0;                              // 16 0x80

    void resetForCalc();
};

class AwarenessSource : public AwarenessSourceBase {
    SEAD_RTTI_OVERRIDE(AwarenessSource, AwarenessSourceBase)
public:
    AwarenessSource();
    virtual ~AwarenessSource() final;                // 2 0x10, 3 0x18
    float getWeightedLevel(int index) override;      // 4  0x20
    void testFlag() override;                        // 5  0x28
    u16* getFlags() override;                        // 6  0x30
    void getPosition() override;                     // 7  0x38
    void getVelocity() override;                     // 8  0x40
    void setLevel(float value, int index) override;  // 9  0x48
    void setFlag() override;                         // 10 0x50
    void resetForCalcMaybe(u64 par) override;        // 11 0x58
    void emitToAwareness(u64 par) override;          // 12 0x60
    float getRadius() override;                      // 13 0x68

    void resetLevels() override;   // 15 0x78
    void isSameSource() override;  // 16 0x80
    virtual void getLevel();       // 17 0x88
    virtual void nullsub();        // 18 0x90

    AwarenessSource(const AwarenessSource& other) {
        mMtx = other.mMtx;
        mPos = other.mPos;
        _94 = other._94;
        _a0 = other._a0;
        _ac = other._ac;
        copyFrom(&other);
    }

    // NON_MATCHING: instruction reordered BaseProcLink
    bool copyFrom(const AwarenessSourceBase* ptr) override {  // 14 0x70
        if (auto other = (AwarenessSource*)sead::DynamicCast<const AwarenessSource>(ptr)) {
            setLevel(other->getWeightedLevel(0), 0);
            setLevel(other->getWeightedLevel(1), 1);
            setLevel(other->getWeightedLevel(2), 2);
            setLevel(other->getWeightedLevel(3), 3);
            _38 = *(other->getFlags());
            _3c = other->_3c;
            _40 = other->_40;
            mBaseProcLink = other->mBaseProcLink;
            _44 = other->_44;
            _48 = other->_48;
            return true;
        }
        return false;
    }
    ksys::act::BaseProcLink mBaseProcLink{};  // 0x8
    sead::Vector3f mSource{1, 0, 0};          // 18
    float _24 = 1;
    float _28 = 1;
    float _2c = 1;
    float _30 = 1;
    float _34 = 1;
    u16 _38;
    u16 _3a;  // pad
    float _3c = 0;
    u32 _40 = 0;
    float _44 = 0;
    float _48 = 0;
    float mRadius = -1;  // 4c
    u16 _50;
    u16 _52;  // pad
    // u8 _54[0xb0 - 0x54];  // Needed to pass allocBuffer
    float _54;
    sead::Matrix34f mMtx{};
    sead::Vector3f mPos{};
    sead::Vector3f _94{};
    int _a0;
    float mTerrorLevel;  //_a4;
    float mPressBreak;   // a8 - need better name
    float _ac;
};

}  // namespace ksys::awn
