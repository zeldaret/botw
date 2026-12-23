
#include "KingSystem/ActorSystem/actMessageSender.h"

namespace uking::act {

MessageSender::MessageSender(int id, ksys::act::Actor* actor)
    : mMsgTransceiver(actor->getMesTransceiver()), mMsgId(id) {}

MessageSenderPullOut::MessageSenderPullOut(ksys::act::Actor* actor)
    : MessageSender(0x800001b, actor) {}

void* MessageSenderPullOut::getUserData() {
    return &mBaseProcLink;
}

// MessageSenderEnemyNotice::MessageSenderEnemyNotice(ksys::act::Actor* actor)
//  : MessageSender(0x8000006, actor) {}

void* MessageSenderEnemyNotice::getUserData() {
    return &mBaseProcLink1;
}
}  // namespace uking::act
