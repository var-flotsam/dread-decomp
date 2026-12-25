// CEntity (tools/tu_map.py unit 2523, fn_7100d70c1c to fn_7100d8b794): the entity's factor and the
// position of its +0x1f0 object. The point on the ground below an entity (fn_7100d7b540) is a draft.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

// The object at the entity's +0x240; its vf_0x188 gives a factor (negative when it has none).
struct UnkEntityFactorSource {
    void** vtable;

    f32 GetFactor() { return reinterpret_cast<f32 (*)(UnkEntityFactorSource*)>(vtable[0x188 / 8])(this); }
};

struct UnkFactorEntity {
    u8 pad_0x0[0x240];
    UnkEntityFactorSource* field_0x240;
};

// The entity's factor: what its +0x240 gives, or 1 when there is none or it is negative.
f32 fn_7100d7ce40(UnkFactorEntity* self) {
    f32 f = self->field_0x240 ? self->field_0x240->GetFactor() : -1.0f;
    return f >= 0.0f ? f : 1.0f;
}

// ---- fn_7100d7be08: the position of the entity's +0x1f0 object ----

// A vector returned in memory, copied word by word (its copy constructor is user-written).
typedef u32 UnkEntityWord;
struct UnkEntityVec3 {
    f32 x, y, z;
    UnkEntityVec3(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    UnkEntityVec3(const UnkEntityVec3& o) {
        reinterpret_cast<UnkEntityWord*>(this)[0] = reinterpret_cast<const UnkEntityWord*>(&o)[0];
        reinterpret_cast<UnkEntityWord*>(this)[1] = reinterpret_cast<const UnkEntityWord*>(&o)[1];
        reinterpret_cast<UnkEntityWord*>(this)[2] = reinterpret_cast<const UnkEntityWord*>(&o)[2];
    }
};

struct UnkEntityPlaced {
    u8 pad_0x0[0x10c];
    UnkEntityVec3 position;
};

struct UnkEntityWithPlaced {
    u8 pad_0x0[0x1f0];
    UnkEntityPlaced* field_0x1f0;
};

// The position (+0x10c) of the object at +0x1f0, or zero when there is none.
UnkEntityVec3 fn_7100d7be08(UnkEntityWithPlaced* self) {
    if (UnkEntityPlaced* p = self->field_0x1f0)
        return p->position;
    return UnkEntityVec3(0.0f, 0.0f, 0.0f);
}
