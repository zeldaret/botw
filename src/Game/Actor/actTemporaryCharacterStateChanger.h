#pragma once

#include <basis/seadTypes.h>
#include "KingSystem/Physics/CharacterController/physCharacterController.h"

namespace ksys::act {
class Actor;
}

namespace uking::act {

class TemporaryCharacterStateChanger {
public:
    TemporaryCharacterStateChanger();
    ~TemporaryCharacterStateChanger();

    void changeCharacterState(ksys::phys::CharacterController* cc,
                              ksys::phys::CharacterController::State state);
    void resetRigidBodyMotion(ksys::act::Actor* actor);
    void resetCharacterState(ksys::phys::CharacterController* cc);
    void saveFlags(ksys::phys::CharacterController* cc);
    void restoreSavedFlags(ksys::phys::CharacterController* cc);

private:
    ksys::phys::CharacterController::State mSavedCharacterState{};
    u8 mSavedFlagMask{};
    u8 mSavedFlags{};
};

}  // namespace uking::act
