// CEntity (tools/tu_map.py unit 2523, fn_7100d70c1c to fn_7100d8b794): the entity's factor and the
// position of its +0x1f0 object. The point on the ground below an entity (fn_7100d7b540) is a draft.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Vector3.h"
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

struct UnkEntityPlaced {
    u8 pad_0x0[0x10c];
    base::math::Vector3 position;
};

struct UnkEntityWithPlaced {
    u8 pad_0x0[0x1f0];
    UnkEntityPlaced* field_0x1f0;
};

// The position (+0x10c) of the object at +0x1f0, or zero when there is none.
// The vector is returned in memory, copied word by word (its copy constructor is user-written).
base::math::Vector3 fn_7100d7be08(UnkEntityWithPlaced* self) {
    if (UnkEntityPlaced* p = self->field_0x1f0)
        return p->position;
    return base::math::Vector3(0.0f, 0.0f, 0.0f);
}
