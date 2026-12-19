#pragma once

#include <mc/seadJobQueue.h>
#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/Utils/Thread/Message.h"
#include "KingSystem/Utils/Types.h"

namespace uking::act {

template <typename T>
class TBox {
public:
    T mValue;
    sead::JobQueueLock mLock;  // This does what we need

    inline void lock() { mLock.lock(); }
    inline void unlock() { mLock.unlock(); }
};

class MessageReceiverLink {
public:
    static inline constexpr u32 Type = 0xffffffff;
    MessageReceiverLink() = default;
    virtual ~MessageReceiverLink() = default;

    virtual bool receive(ksys::Message* msg) = 0;
    virtual void resetPayload() {}

    ksys::act::BaseProcLink mBaseProcLink;
    ksys::MesTransceiverId mTransceiverId;

    inline void copyMessageSource(ksys::Message* msg) {
        auto& src = msg->getSource();
        mTransceiverId.queue_id = src.queue_id;
        mTransceiverId.id = src.id;
        mTransceiverId.receiver = src.receiver;
        mTransceiverId.self_ref = src.self_ref;
    }
};
KSYS_CHECK_SIZE_NX150(MessageReceiverLink, 0x30);

class MessageReceiverSetParentActor : public MessageReceiverLink {
public:
    static inline constexpr u32 Type = 0x80000cc;
    MessageReceiverSetParentActor() = default;
    virtual ~MessageReceiverSetParentActor() = default;

    virtual bool receive(ksys::Message* msg) override;

    bool _30;
    int _34;
    ksys::act::BaseProcLink mBaseProcLink_38;
    int _40;
};

// CLASS_SIZE_TEMPLATE
// CLASS_SIZE_IMPL(MessageReceiverSetParentActor)
KSYS_CHECK_SIZE_NX150(MessageReceiverSetParentActor, 0x50);  // 80

class MessageReceiverUnsetParentActor : public MessageReceiverLink {
public:
    static inline constexpr u32 Type = 0x80000cd;

    MessageReceiverUnsetParentActor() = default;
    virtual ~MessageReceiverUnsetParentActor() = default;

    virtual bool receive(ksys::Message* msg) override;

    bool _30;
    int _34;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverUnsetParentActor, 0x38);  // 56

class MessageReceiverSetActorFlag : public MessageReceiverLink {
public:
    static inline constexpr u32 Type = 0x80000ce;
    MessageReceiverSetActorFlag() = default;
    virtual ~MessageReceiverSetActorFlag() = default;

    virtual bool receive(ksys::Message* msg) override;

    bool _30;
    bool _34;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverSetActorFlag, 0x38);  // 56

class MessageReceiverOnBoard : public MessageReceiverLink {
public:
    static inline constexpr u32 Type = 0x80000cf;
    MessageReceiverOnBoard() = default;
    virtual ~MessageReceiverOnBoard() = default;

    virtual bool receive(ksys::Message* msg) override;

    bool _30;
    u8 _31[3];
    bool _34;
    int _38;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverOnBoard, 0x40);  // 64 could be 0x3c(60)

class MessageReceiverDamageField : public MessageReceiverLink {
public:
    static inline constexpr u32 Type = 0x8000084;
    MessageReceiverDamageField() = default;
    virtual ~MessageReceiverDamageField() = default;

    virtual bool receive(ksys::Message* msg) override;

    bool _30;
    bool _34;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverDamageField, 0x38);  // 56

class MessageReceiverGerudoHeroSoulGift : public MessageReceiverLink {
public:
    static inline constexpr u32 Type = 0x8000084;
    MessageReceiverGerudoHeroSoulGift() = default;
    virtual ~MessageReceiverGerudoHeroSoulGift() = default;

    virtual bool receive(ksys::Message* msg) override;

    bool _30;
    bool _34;
};
KSYS_CHECK_SIZE_NX150(MessageReceiverGerudoHeroSoulGift, 0x38);  // 56

}  // namespace uking::act
