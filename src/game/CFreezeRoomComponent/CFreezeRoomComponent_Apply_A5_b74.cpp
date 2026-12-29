// fn_7100a23ae8 (CFreezeRoomComponent unit 1537) and its copy fn_7100a27380 (CHeatRoomComponent unit 1538):
// the owner's object at +0x28 is cast to the class of fn_71011abbd4 (null when it is not one), then
// fn_7100f0e4e4 runs on the game manager's +0x38, the cast object's +0x98, the owner's +0x30 and the
// argument's +0x30.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkReflCast.h"
#include "game/CPlayerInfo.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "reflected/CCharClass.h"
#include "types.h"

#include "base/reflection/UnkClassGetters.h"

struct UnkRoomOwner_A5_b74 {
    u8 pad_0x0[0x28];
    base::reflection::ReflectedObject* object;
    u8 field_0x30[8];
};

struct UnkRoomComponent_A5_b74 {
    u8 pad_0x0[0x30];
    UnkRoomOwner_A5_b74* owner;
};

static inline void RoomApply_A5_b74(UnkRoomComponent_A5_b74* self, char* arg) {
    u8* manager = g_unk_7101d47310->field_0x38;
    base::reflection::ReflectedObject* obj = self->owner->object;
    if (obj && !fn_710009d50c(obj->refl_GetDynamicClass(), fn_71011abbd4()))
        obj = nullptr;
    fn_7100f0e4e4(manager, &reinterpret_cast<CCharClass*>(obj)->name,
                  self->owner->field_0x30, reinterpret_cast<UnkActor*>(arg)->field_0x30);
}

void fn_7100a23ae8(UnkRoomComponent_A5_b74* self, char* arg) {
    RoomApply_A5_b74(self, arg);
}

void fn_7100a27380(UnkRoomComponent_A5_b74* self, char* arg) {
    RoomApply_A5_b74(self, arg);
}
