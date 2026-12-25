// CSaveStationUsableComponent's unit (tools/tu_map.py): the save station's start step with its user. Places
// the user at the owner's anchor, keeps a weak handle to it (+0xe8), asks the user's movement for the interact
// state, starts the use (fn_7100aa0b04) and requests state 6.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CGrabComponent.h"
#include "game/CUsableComponent.h"
#include "game/UnkInteractRequest.h"
#include "game/UnkMatrix4_b0233.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU341.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

extern const u8 g_unk_710164b5d0[] __attribute__((visibility("hidden")));

struct UnkTeleporterActor_b0233;
struct UnkTeleporterObject_b0233;

struct UnkSaveUser_la8a670 {
    u8 pad_0x0[0x208];
    UnkInteractMovement* movement;  // 0x208
    u8 pad_0x210[0x3b0 - 0x210];
    bool field_0x3b0;
    u8 pad_0x3b1[0xf];
    bool field_0x3c0;
};

struct UnkSaveOwner_la8a670 {
    u8 pad_0x0[0x260];
    void* field_0x260;
};

struct UnkSave_la8a670 {
    u8 pad_0x0[0x30];
    UnkSaveOwner_la8a670* owner;  // 0x30
    u8 pad_0x38[0xe8 - 0x38];
    WeakHandle* user;  // 0xe8
    u8 pad_0xf0[0x100 - 0xf0];
    UnkUsableStateMachine machine;  // 0x100
};
static_assert(__builtin_offsetof(UnkSave_la8a670, machine) == 0x100, "layout");

bool fn_7100a8a670(UnkSave_la8a670* self, UnkSaveUser_la8a670* user) {
    if (!user)
        return false;
    UnkSaveOwner_la8a670* owner = self->owner;
    if (void* component = owner->field_0x260) {
        UnkMatrix4_b0233 matrix = {};
        matrix.m[15] = 1.0f;
        matrix.m[10] = 1.0f;
        matrix.m[5] = 1.0f;
        matrix.m[0] = 1.0f;
        fn_710113cb74(component, reinterpret_cast<UnkTeleporterActor_b0233*>(owner), nullptr, &matrix);
        fn_7100233f84(reinterpret_cast<UnkTeleporterObject_b0233*>(user), &matrix, true);
        user->field_0x3c0 = true;
        user->field_0x3b0 = true;
    }
    AssignRef(&self->user, fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(user)));
    if (UnkInteractMovement* movement = user->movement) {
        UnkInteractParams params;
        RequestInteract(movement, &params);
    }
    u64 a = fn_7100aa1f50(reinterpret_cast<UnkShipRecharge_A5_b73*>(self), 6);
    u64 b = fn_7100aa1888(reinterpret_cast<UnkShipRecharge_A5_b73*>(self), 6);
    fn_7100aa0b04(reinterpret_cast<UnkUsableVirt_A6_b62*>(self), a, b, g_unk_710164b5d0);
    self->machine.Request(6);
    return true;
}
