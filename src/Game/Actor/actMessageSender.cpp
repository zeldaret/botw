#include "actMessageSender.h"

#include "KingSystem/ActorSystem/actActor.h"
#include "KingSystem/ActorSystem/actActorLinkConstDataAccess.h"
#include "KingSystem/Utils/Thread/MessageAck.h"
#include "KingSystem/Utils/Thread/MessageTransceiverBase.h"

namespace uking::act {

bool MessageSender::sendMessage(const ksys::MesTransceiverId& dest, bool ack) {
    mAckSuccess = false;
    if (!mTransceiver)
        return false;
    return mTransceiver->sendMessage(dest, mMessageType, getUserData(), ack);
}

bool MessageSender::sendMessageToActor(const ksys::act::Actor& actor, bool ack) {
    auto* const id = actor.getMesTransceiverId();
    mAckSuccess = false;
    if (!mTransceiver)
        return false;

    return mTransceiver->sendMessage(*id, mMessageType, getUserData(), ack);
}

bool MessageSender::sendMessageToProcLink(ksys::frm::BaseProcLink* link, bool ack) {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(link, &accessor);
    auto* const id = accessor.getMessageTransceiverId();

    mAckSuccess = false;
    if (mTransceiver) {
        return mTransceiver->sendMessage(*id, mMessageType, getUserData(), ack);
    }
    return false;
}

bool MessageSender::sendMessageToAccessor(const ksys::act::ActorLinkConstDataAccess& accessor,
                                          bool ack) {
    auto* const id = accessor.getMessageTransceiverId();

    mAckSuccess = false;
    if (mTransceiver) {
        return mTransceiver->sendMessage(*id, mMessageType, getUserData(), ack);
    }
    return false;
}

bool MessageSender::sendMessageOnProcessingThread(const ksys::MesTransceiverId& dest, bool ack) {
    mAckSuccess = false;
    if (!mTransceiver)
        return false;
    return mTransceiver->sendMessageOnProcessingThread(dest, mMessageType, getUserData(), ack);
}

bool MessageSender::sendMessageToActorOnProcessingThread(const ksys::act::Actor& actor, bool ack) {
    auto* const id = actor.getMesTransceiverId();
    mAckSuccess = false;
    if (!mTransceiver)
        return false;
    return mTransceiver->sendMessageOnProcessingThread(*id, mMessageType, getUserData(), ack);
}

bool MessageSender::sendMessageToProcLinkOnProcessingThread(ksys::frm::BaseProcLink* link,
                                                            bool ack) {
    ksys::act::ActorLinkConstDataAccess accessor;
    ksys::act::acquireActor(link, &accessor);
    auto* const id = accessor.getMessageTransceiverId();

    mAckSuccess = false;
    if (mTransceiver) {
        return mTransceiver->sendMessageOnProcessingThread(*id, mMessageType, getUserData(), ack);
    }
    return false;
}

bool MessageSender::sendMessageToAccessorOnProcessingThread(
    const ksys::act::ActorLinkConstDataAccess& accessor, bool ack) {
    auto* const id = accessor.getMessageTransceiverId();

    mAckSuccess = false;
    if (mTransceiver) {
        return mTransceiver->sendMessageOnProcessingThread(*id, mMessageType, getUserData(), ack);
    }
    return false;
}

bool MessageSender::handleAck(const ksys::MessageAck& ack) {
    if (ack.getType().value != mMessageType.value)
        return false;
    if (ack.getUserData() != getUserData())
        return false;
    mAckSuccess = ack.isDestinationValid() && ack.isSuccess();
    return true;
}

}  // namespace uking::act
