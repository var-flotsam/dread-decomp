// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CMovementComponent.h"
#include "types.h"
#include "game/UnkTU2523.h"
#include "game/UnkKraidCreatureVec.h"

// The owner's movement component (+0x218) and its speed (as src/game/UnkTU1118/fn_71006fe9d4.cpp declares it).
struct UnkMovement_l6fe9d4;

struct Unk2_7100703fec {
    f32 x;
    f32 y;
    f32 z;
    Unk2_7100703fec(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    Unk2_7100703fec(const Unk2_7100703fec& other) : x(other.x), y(other.y), z(other.z) {}
    Unk2_7100703fec& operator=(const Unk2_7100703fec& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        return *this;
    }
};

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
    f32 field_0xe8;  // 0xe8
    bool field_0xec;  // 0xec
    f32 field_0xf0;  // 0xf0
    f32 field_0xf4;  // 0xf4
    f32 field_0xf8;  // 0xf8
    bool field_0xfc;  // 0xfc
};

static inline Unk2_7100703fec OwnerPosition_7100703fec(const Unk0_7100703fec* owner) {
    return Unk2_7100703fec(owner->field_0x44, owner->field_0x54, owner->field_0x64);
}

// NON_MATCHING(functional): Operations differ from the original; behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
Unk2_7100703fec fn_7100703fec(Unk1_7100703fec* self) {
    Unk2_7100703fec result(0.0f, 0.0f, 0.0f);
    Unk0_7100703fec* owner = self->field_0x30;
    UnkMovement_l6fe9d4* sink = owner->field_0x218;
    if (sink) {
        f32 scale = self->field_0xec ? self->field_0xe8 : 1.0f;
        Unk2_7100703fec target = self->field_0xfc
                                        ? Unk2_7100703fec(self->field_0xf0, self->field_0xf4, self->field_0xf8)
                                        : OwnerPosition_7100703fec(owner);
        UnkKraidCreatureVec vel = fn_7100d7be08(owner);
        Unk2_7100703fec pos = OwnerPosition_7100703fec(self->field_0x30);
        Unk2_7100703fec dir(target.x - pos.x, target.y - pos.y, target.z - pos.z);
        f32 inv = 1.0f / (__builtin_sqrtf(dir.x * dir.x + dir.y * dir.y + dir.z * dir.z) + 0.0001f);
        dir = Unk2_7100703fec(dir.x * inv, dir.y * inv, dir.z * inv);
        f32 speed = fn_71010d0c64(sink);
        Unk2_7100703fec rel(speed * dir.x - vel.x, speed * dir.y - vel.y, speed * dir.z - vel.z);
        f32 inv2 = 1.0f / (__builtin_sqrtf(rel.z * rel.z + (rel.x * rel.x + rel.y * rel.y)) + 0.0001f);
        rel = Unk2_7100703fec(rel.x * inv2, rel.y * inv2, rel.z * inv2);
        f32 speed2 = fn_71010d0c64(sink);
        result.x = scale * (speed2 * rel.x);
        result.y = scale * (speed2 * rel.y);
        result.z = scale * (speed2 * rel.z);
    }
    return result;
}
