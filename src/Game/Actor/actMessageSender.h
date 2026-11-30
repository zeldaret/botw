#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Utils/Thread/Message.h"
#include "KingSystem/Utils/Types.h"

namespace ksys {
class MessageAck;
class MessageTransceiverBase;
struct MesTransceiverId;
}  // namespace ksys

namespace ksys::act {
class Actor;
class ActorLinkConstDataAccess;
}  // namespace ksys::act

namespace ksys::frm {
class BaseProcLink;
}  // namespace ksys::frm

namespace uking::act {

class MessageSender {
public:
    MessageSender() = default;
    MessageSender(ksys::MessageTransceiverBase* transceiver, const ksys::MessageType& type)
        : mTransceiver(transceiver), mMessageType(type) {}
    virtual ~MessageSender() = default;

    virtual void* getUserData() = 0;

    bool sendMessage(const ksys::MesTransceiverId& dest, bool ack);
    bool sendMessageToActor(const ksys::act::Actor& actor, bool ack);
    bool sendMessageToProcLink(ksys::frm::BaseProcLink* link, bool ack);
    bool sendMessageToAccessor(const ksys::act::ActorLinkConstDataAccess& accessor, bool ack);

    bool sendMessageOnProcessingThread(const ksys::MesTransceiverId& dest, bool ack);
    bool sendMessageToActorOnProcessingThread(const ksys::act::Actor& actor, bool ack);
    bool sendMessageToProcLinkOnProcessingThread(ksys::frm::BaseProcLink* link, bool ack);
    bool
    sendMessageToAccessorOnProcessingThread(const ksys::act::ActorLinkConstDataAccess& accessor,
                                            bool ack);

    bool handleAck(const ksys::MessageAck& ack);

protected:
    ksys::MessageTransceiverBase* mTransceiver{};
    ksys::MessageType mMessageType{};
    bool mAckSuccess{false};
};
KSYS_CHECK_SIZE_NX150(MessageSender, 0x18);

}  // namespace uking::act
