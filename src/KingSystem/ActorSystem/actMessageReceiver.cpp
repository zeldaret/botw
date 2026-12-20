
#include "KingSystem/ActorSystem/actMessageReceiver.h"

namespace uking::act {

#define isType(msg) ((msg)->getType().value == ksys::MessageType(Type).value)

bool MessageReceiverUnsetParentActor::receive(ksys::Message* msg) {
    if (isType(msg)) {
        _30 = 1;
        copyMessageSource(msg);
        return true;
    }
    return false;
}
bool MessageReceiverSetActorFlag::receive(ksys::Message* msg) {
    if (isType(msg)) {
        _30 = 1;

        copyMessageSource(msg);
        return true;
    }
    return false;
}

// NON_MATCHING: Reordered statements
bool MessageReceiverSetParentActor::receive(ksys::Message* msg) {
    void* userData;
    if (isType(msg) && (userData = msg->getUserData())) {
        auto data = static_cast<TBox<ksys::act::BaseProcLink>*>(userData);

        data->lock();
        mBaseProcLink_38 = data->mValue;
        data->unlock();

        _30 = 1;
        copyMessageSource(msg);
        return true;
    }
    return false;
}

bool MessageReceiverOnBoard::receive(ksys::Message* msg) {
    void* userData;
    if (isType(msg) && (userData = msg->getUserData())) {
        auto data = static_cast<TBox<bool>*>(userData);

        data->lock();
        _34 = data->mValue;
        data->unlock();
        _30 = 1;
        copyMessageSource(msg);
        return true;
    }
    return false;
}

}  // namespace uking::act
