
#pragma once

// All of this should be replaced by PR #254 (Actor: match uking::act::MessageSender methods)

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actBaseProcLink.h"
#include "KingSystem/Utils/Thread/ActorMessageTransceiver.h"

namespace uking::act {

class MessageSender {
public:
    MessageSender(int id, ksys::act::Actor* actor);

    virtual ~MessageSender() = default;

    virtual void* getUserData() = 0;

    bool sendMessage(const ksys::MesTransceiverId* msgId, bool ackMaybe);
    bool sendMessageToProcLink(ksys::act::BaseProcLink* link, bool ack);

    ksys::ActorMessageTransceiver* mMsgTransceiver;  // 8
    int mMsgId;                                      // 10
    bool sent = false;                               // 14
};  // Size 0x18 (24)

class MessageSenderPullOut : public MessageSender {
public:
    MessageSenderPullOut(ksys::act::Actor* actor);
    virtual ~MessageSenderPullOut() = default;

    void* getUserData() override;

    ksys::act::BaseProcLink mBaseProcLink;  // 18
    int _28 = 0;                            // 28
};

class MessageSenderEnemyNotice : public MessageSender {
public:
    MessageSenderEnemyNotice(ksys::act::Actor* actor) : MessageSender(0x8000006, actor) {}

    virtual ~MessageSenderEnemyNotice() {}

    void* getUserData() override;

    ksys::act::BaseProcLink mBaseProcLink1;  // 18
    ksys::act::BaseProcLink mBaseProcLink2;  // 28
    u32 _38 = 0x7fffffff;                    // 90 8
    u32 _3c;                                 // 94
    u32 _40 = 0;                             // 98 8
    u32 _44 = 0;                             // 9c
    int _48;                                 // a0 4
    bool _4c;                                // a4 1
    int _50;                                 // a8 4
};

}  // namespace uking::act
