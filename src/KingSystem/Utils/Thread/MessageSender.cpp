#include "KingSystem/Utils/Thread/MessageSender.h"
#include "KingSystem/Utils/Thread/MessageTransceiverCommon.h"

namespace ksys {

MessageSender::MessageSender(IHandler& handler) : mReceiver(handler) {
    registerReceiver(mReceiver);
}

MessageSender::~MessageSender() {
    deregisterReceiver(mReceiver);
}

MessageReceiverEx* MessageSender::getReceiver() {
    return &mReceiver;
}

bool MessageSender::sendMessage(const MesTransceiverId& dest, const MessageType& type,
                                void* user_data, bool ack) {
    return sendMessageImpl(this, dest, type, user_data, ack);
}

bool MessageSender::sendMessageOnProcessingThread(const MesTransceiverId& dest,
                                                  const MessageType& type, void* user_data,
                                                  bool ack) {
    return sendMessageOnProcessingThreadImpl(this, dest, type, user_data, ack);
}

bool MessageSender::sendMessage(IMessageBroker& broker, const MessageType& type, void* user_data,
                                bool ack) {
    return sendMessageImpl(this, broker, type, user_data, ack);
}

bool MessageSender::sendMessageOnProcessingThread(IMessageBroker& broker, const MessageType& type,
                                                  void* user_data, bool ack) {
    return sendMessageOnProcessingThreadImpl(this, broker, type, user_data, ack);
}

MessageSender::Receiver::~Receiver() = default;

void MessageSender::Receiver::handleAck(const MessageAck& ack) {
    mHandler.handleAck(ack);
}

}  // namespace ksys
