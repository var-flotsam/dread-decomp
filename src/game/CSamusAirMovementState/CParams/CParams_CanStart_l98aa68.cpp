// CSamusAirMovementState::CParams unit (tools/tu_map.py, unit 1455): checks whether the air state may start
// its move (not kind 6, the owner has its +0x2b0 object, moving sideways and falling, none of the movement's
// blocking checks holds) and then hands on to fn_710098afb0.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkGameManager.h"
#include "game/UnkTU1501.h"
#include "game/UnkTU437.h"
#include "types.h"

struct UnkSamusMovementB47;

struct UnkAirLink_l98aa68 {
    u8 pad_0x0[0x70];
    s32 state;  // 0x70
};

struct UnkAirOwner_l98aa68 {
    u8 pad_0x0[0x1b8];
    UnkAirLink_l98aa68* link;  // 0x1b8
    u8 pad_0x1c0[0x2b0 - 0x1c0];
    char* field_0x2b0;
};

struct UnkAirMovement_l98aa68 {
    u8 pad_0x0[0x40];
    f32 speed_x;  // 0x40
    u8 pad_0x44[0xf9 - 0x44];
    bool field_0xf9;
    u8 pad_0xfa[0x1dc - 0xfa];
    f32 speed_y;  // 0x1dc
};

struct UnkAirState_l98aa68 {
    void* vtable;
    u8 pad_0x8[0x8];
    s32 kind;  // 0x10
    u8 pad_0x14[0x30 - 0x14];
    UnkAirOwner_l98aa68* owner;  // 0x30
    UnkAirMovement_l98aa68* movement;  // 0x38
};

bool fn_710098afb0(UnkAirState_l98aa68* self, void* a, f32* speed, void* b);

static inline bool IsNonZero(f32 v) {
    const f32 eps = 0.001f;
    return !(v + eps >= 0.0f) || !(v - eps <= 0.0f);
}

bool fn_710098aa68(UnkAirState_l98aa68* self, void* a, void* b) {
    if (self->kind == 6)
        return false;
    UnkAirOwner_l98aa68* owner = self->owner;
    if (!owner)
        return false;
    char* object = owner->field_0x2b0;
    if (!object)
        return false;
    UnkAirLink_l98aa68* link = owner->link;
    UnkGameManager* manager = g_unk_7101d47310;
    UnkAirMovement_l98aa68* movement = self->movement;
    if (!IsNonZero(movement->speed_x) || !movement->field_0xf9)
        return false;
    const f32 eps = 0.001f;
    f32 vy = movement->speed_y;
    if (!((!(vy - eps <= 0.0f) || !(vy + eps >= 0.0f)) && vy < 0.0f))
        return false;
    if (fn_71009e12d0(movement))
        return false;
    if (fn_71009e6f9c(reinterpret_cast<UnkHelper*>(self->movement)))
        return false;
    if (fn_71009ebe04(reinterpret_cast<UnkSamusMovementB47*>(self->movement)))
        return false;
    if (manager->pad_0x10d[0x13c - 0x10d])
        return false;
    if (link && link->state == 2)
        return false;
    if (fn_710034f544(object) == 5)
        return false;
    return fn_710098afb0(self, a, &self->movement->speed_x, b);
}
