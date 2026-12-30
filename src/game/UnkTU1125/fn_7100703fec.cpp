// Unit 1125: the vector fn_7100703dd4 scales by the step's time and adds to its own: the direction to a target times
// fn_71010d0c64's value, less fn_7100d7be08's vector, normalized, times that value and a scale; zero without a
// movement.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "game/CMovementComponent.h"
#include "game/Unk2_7100703fec.h"
#include "game/UnkKraidCreatureVec.h"
#include "game/UnkTU2523.h"
#include "types.h"

// The owner's movement component (+0x218) and its speed (as src/game/UnkTU1118/fn_71006fe9d4.cpp declares it).
struct UnkMovement_l6fe9d4;

struct Unk0_7100703fec {
    u8 pad_0x0[0x44];
    f32 field_0x44;  // 0x44
    u8 pad_0x48[0xc];
    f32 field_0x54;  // 0x54
    u8 pad_0x58[0xc];
    f32 field_0x64;  // 0x64
    u8 pad_0x68[0x1b0];
    UnkMovement_l6fe9d4* field_0x218;  // 0x218
};

struct Unk1_7100703fec {
    void** vtable;
    u8 pad_0x8[0x28];
    Unk0_7100703fec* field_0x30;  // 0x30
    u8 pad_0x38[0xb0];
    f32 field_0xe8;
    bool field_0xec;
    Unk2_7100703fec field_0xf0;
    bool field_0xfc;
};
static_assert(__builtin_offsetof(Unk1_7100703fec, field_0xf0) == 0xf0, "layout");

static inline Unk2_7100703fec OwnerPosition_7100703fec(const Unk0_7100703fec* owner) {
    return Unk2_7100703fec(owner->field_0x44, owner->field_0x54, owner->field_0x64);
}

template <class T>
inline Unk2_7100703fec Sub_7100703fec(const Unk2_7100703fec& a, const T& b) {
    return Unk2_7100703fec(a.x - b.x, a.y - b.y, a.z - b.z);
}

static inline Unk2_7100703fec Scaled_7100703fec(const Unk2_7100703fec& v, f32 s) {
    return Unk2_7100703fec(s * v.x, s * v.y, s * v.z);
}

static inline Unk2_7100703fec Normalized_7100703fec(const Unk2_7100703fec& v) {
    return Scaled_7100703fec(v, 1.0f / (sqrtf(v.x * v.x + v.y * v.y + v.z * v.z) + 0.0001f));
}

Unk2_7100703fec fn_7100703fec(Unk1_7100703fec* self) {
    Unk2_7100703fec result(0.0f, 0.0f, 0.0f);
    Unk0_7100703fec* owner = self->field_0x30;
    UnkMovement_l6fe9d4* sink = owner->field_0x218;
    if (sink) {
        f32 scale = self->field_0xec ? self->field_0xe8 : 1.0f;
        Unk2_7100703fec target = OwnerPosition_7100703fec(owner);
        if (self->field_0xfc)
            target = self->field_0xf0;
        UnkKraidCreatureVec vel = fn_7100d7be08(owner);
        Unk2_7100703fec dir =
            Normalized_7100703fec(Sub_7100703fec(target, OwnerPosition_7100703fec(self->field_0x30)));
        Unk2_7100703fec want = Scaled_7100703fec(dir, fn_71010d0c64(sink));
        Unk2_7100703fec rel = Normalized_7100703fec(Sub_7100703fec(want, vel));
        result = Scaled_7100703fec(Scaled_7100703fec(rel, fn_71010d0c64(sink)), scale);
    }
    return result;
}
