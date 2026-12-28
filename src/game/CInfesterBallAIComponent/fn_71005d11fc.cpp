// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/math/CVector.h"
#include "base/math/UnkSegment2D.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CInfesterBallAIComponent.h"
#include "game/CSpawnerActorBlueprint.h"
#include "game/UnkActor.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU365.h"
#include "base/reflection/CClass.h"
#include "game/logic/collision/UnkBvhTree.h"

struct UnkInfesterMover_71005d11fc {
    virtual void vf_0x0(); virtual void vf_0x8(); virtual void vf_0x10(); virtual void vf_0x18();
    virtual void vf_0x20(); virtual void vf_0x28(); virtual void vf_0x30(); virtual void vf_0x38();
    virtual void vf_0x40(); virtual void vf_0x48(); virtual void vf_0x50(); virtual void vf_0x58();
    virtual void vf_0x60(); virtual void vf_0x68(); virtual void vf_0x70(); virtual void vf_0x78();
    virtual void vf_0x80(); virtual void vf_0x88(); virtual void vf_0x90(); virtual void vf_0x98();
    virtual void vf_0xa0(); virtual void vf_0xa8(); virtual void vf_0xb0(); virtual void vf_0xb8();
    virtual void vf_0xc0(); virtual void vf_0xc8(); virtual void vf_0xd0(); virtual void vf_0xd8();
    virtual void vf_0xe0(); virtual void vf_0xe8(); virtual void vf_0xf0(); virtual void vf_0xf8();
    virtual void vf_0x100(); virtual void vf_0x108(); virtual void vf_0x110(); virtual void vf_0x118();
    virtual void vf_0x120(); virtual void vf_0x128(); virtual void vf_0x130(); virtual void vf_0x138();
    virtual void vf_0x140(); virtual void vf_0x148(); virtual void vf_0x150(); virtual void vf_0x158();
    virtual void vf_0x160(); virtual void vf_0x168(); virtual void vf_0x170(); virtual void vf_0x178();
    virtual void vf_0x180(); virtual void vf_0x188(); virtual void vf_0x190(); virtual void vf_0x198();
    virtual void vf_0x1a0(); virtual void vf_0x1a8(); virtual void vf_0x1b0(); virtual void vf_0x1b8();
    virtual void vf_0x1c0(); virtual void vf_0x1c8(); virtual void vf_0x1d0(); virtual void vf_0x1d8();
    virtual void vf_0x1e0(); virtual void vf_0x1e8(); virtual void vf_0x1f0(); virtual void vf_0x1f8();
    virtual void vf_0x200(); virtual void vf_0x208(); virtual void vf_0x210(); virtual void vf_0x218();
    virtual void vf_0x220(); virtual void vf_0x228(); virtual void vf_0x230(); virtual void vf_0x238();
    virtual void vf_0x240(); virtual void vf_0x248(); virtual void vf_0x250(); virtual void vf_0x258();
    virtual void vf_0x260();
    u8 pad_0x8[0xf1];
    bool field_0xf9;  // 0xf9
    u8 pad_0xfa[0x22];
    base::math::CVector3D field_0x11c;  // 0x11c
};

struct UnkInfesterSpeed_71005d11fc {
    virtual void vf_0x0(); virtual void vf_0x8(); virtual void vf_0x10(); virtual void vf_0x18();
    virtual void vf_0x20(); virtual void vf_0x28(); virtual void vf_0x30(); virtual void vf_0x38();
    virtual void vf_0x40(); virtual void vf_0x48(); virtual void vf_0x50(); virtual void vf_0x58();
    virtual void vf_0x60(); virtual void vf_0x68(); virtual void vf_0x70(); virtual void vf_0x78();
    virtual void vf_0x80(); virtual void vf_0x88(); virtual void vf_0x90(); virtual void vf_0x98();
    virtual void vf_0xa0(); virtual void vf_0xa8();
    virtual f32 vf_0xb0(UnkActor* owner);
    u8 pad_0x8[0x538];
    f32 field_0x540;  // 0x540
};

// The rolling state at +0x146c8.
struct UnkInfesterRoll_71005d11fc {
    UnkInfesterMover_71005d11fc* field_0x0;  // 0x0
    UnkInfesterSpeed_71005d11fc* field_0x8;  // 0x8
    u8 pad_0x10[0x3a];
    bool field_0x4a;  // 0x4a
    u8 pad_0x4b[0x51];
    base::math::CVector3D field_0x9c;  // 0x9c
    u8 pad_0xa8[0x8];
    f32 field_0xb0;  // 0xb0
};

struct UnkInfesterBallAI_71005d11fc {
    u8 pad_0x0[0x30];
    UnkActor* field_0x30;  // 0x30
    u8 pad_0x38[0x146c8 - 0x38];
    UnkInfesterRoll_71005d11fc field_0x146c8;  // 0x146c8
};

struct UnkInfesterBallArg_71005d11fc {
    u8 pad_0x0[0x2c];
    f32 field_0x2c;  // 0x2c
    f32 field_0x30;  // 0x30
};

// The vector scaled to unit length (a small epsilon keeps a zero vector from dividing by zero).
static inline base::math::CVector3D NormalizedSafe(const base::math::CVector3D& v) {
    f32 x = v.x;
    f32 y = v.y;
    f32 z = v.z;
    f32 inv = 1.0f / (__builtin_sqrtf(x * x + y * y + z * z) + 0.0001f);
    base::math::CVector3D r;
    r.x = x * inv;
    r.y = y * inv;
    r.z = z * inv;
    return r;
}

// Sets the roll's velocity from the mover's normal and the speed object, starts the mover, and sends
// one of six events by the argument's two values.
void fn_71005d11fc(UnkInfesterBallAI_71005d11fc* self, UnkInfesterBallArg_71005d11fc* arg) {
    UnkInfesterRoll_71005d11fc& roll = self->field_0x146c8;
    base::math::CVector3D n = NormalizedSafe(roll.field_0x0->field_0x11c);
    f32 speed = roll.field_0x8->vf_0xb0(self->field_0x30);
    f32 d = roll.field_0xb0;
    roll.field_0x9c.x = __builtin_fabsf(speed) * (f32)((d > 0.0f) - (d < 0.0f));
    f32 climb = roll.field_0x8->vf_0xb0(self->field_0x30);
    roll.field_0x9c.y = __builtin_fabsf(climb) * roll.field_0x8->field_0x540;
    base::math::CVector3D push;
    push.x = n.x * roll.field_0x9c.x;
    push.y = n.y * roll.field_0x9c.y;
    push.z = n.z * roll.field_0x9c.z;
    roll.field_0x9c.x += push.x;
    roll.field_0x9c.y -= push.y;
    roll.field_0x9c.z += push.z;
    UnkInfesterMover_71005d11fc* mover = roll.field_0x0;
    if (mover->field_0xf9 != true) {
        mover->field_0xf9 = true;
        mover->vf_0x260();
    }
    roll.field_0x4a = true;
    UnkInfesterBallAI_ovb0128* ai = reinterpret_cast<UnkInfesterBallAI_ovb0128*>(self);
    if (arg->field_0x2c > 0.0f) {
        if (arg->field_0x30 < 0.0f) {
            fn_71005d1be4(ai, 0xfd810e81ce3a7e94ull);
            return;
        }
        fn_71005d1be4(ai, arg->field_0x30 < 0.6f ? 0xdea71a672e14ba6cull : 0xed12d32ff93b949full);
        return;
    }
    if (arg->field_0x30 < 0.0f) {
        fn_71005d1be4(ai, 0xa0ff685e4561000cull);
        return;
    }
    fn_71005d1be4(ai, arg->field_0x30 < 0.6f ? 0x7c0b5654938eb096ull : 0x10e40663bfaf42b4ull);
}
