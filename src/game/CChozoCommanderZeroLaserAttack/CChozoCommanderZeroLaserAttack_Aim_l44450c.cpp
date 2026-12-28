// CChozoCommanderZeroLaserAttack's unit: keeps the target's position, pushes its x out by the laser's reach
// over the tangent of its angle and sends the owner's navigation object (+0x298) a go-to-point request for that
// point.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CAnimationComponent.h"
#include "game/UnkActor.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::reflection::CType;
using base::reflection::UnkReflValue;

extern "C" f32 tanf(f32 x);

extern void* g_unk_7101a25b60[];

struct UnkLaserPoint_l44450c {
    f32 x;
    f32 y;
    f32 z;
};

struct UnkLaserVec2_l44450c {
    f32 x;
    f32 y;
};

// A direction in the plane with its depth.
struct UnkLaserDir_l44450c {
    UnkLaserVec2_l44450c plane;
    f32 depth;

    void Set(const UnkLaserDir_l44450c& other) {
        plane = other.plane;
        depth = other.depth;
    }
};

// The two directions the request starts with, picked by the animation's state.
__attribute__((visibility("hidden"))) extern const UnkLaserDir_l44450c g_unk_7101649670;
__attribute__((visibility("hidden"))) extern const UnkLaserDir_l44450c g_unk_7101649688;

// A point target (CAIGotoPointNavigationState::SPointTarget's layout).
struct UnkLaserPointTarget_l44450c {
    void** vtable;
    f32 x;
    f32 y;
    f32 z;

    UnkLaserPointTarget_l44450c(f32 x_, f32 y_, f32 z_) : vtable(g_unk_7101a25b60 + 2), x(x_), y(y_), z(z_) {}
};

struct UnkLaserGotoParams_l44450c {
    void** vtable;
    UnkLaserDir_l44450c dir;  // 0x8
    bool field_0x14;
    u8 pad_0x15[0x3];
    f32 field_0x18;
    bool field_0x1c;
    u8 pad_0x1d[0x3];
    void* context;            // 0x20
    void (*callback)(void*);  // 0x28
    bool has_callback;        // 0x30
    u8 pad_0x31[0x3];
    u32 field_0x34;
    f32 field_0x38;
    bool field_0x3c;
    bool field_0x3d;
    bool field_0x3e;
    bool field_0x3f;
    bool field_0x40;
    u8 pad_0x41[0x7];
    u64 field_0x48[2];
    bool field_0x58;
    u8 pad_0x59[0xf];
    bool field_0x68;
    u8 pad_0x69;
    bool field_0x6a;
    u8 pad_0x6b[0x5];
    UnkReflValue value;  // 0x70
    bool field_0x88;

    UnkLaserGotoParams_l44450c() {
        context = nullptr;
        callback = nullptr;
        has_callback = false;
        vtable = g_unk_7101a25b38 + 2;
        field_0x68 = false;
        value = base::reflection::refl_EmptyValue();
        field_0x48[0] = 0;
        field_0x48[1] = 0;
        field_0x6a = false;
        field_0x58 = false;
        field_0x88 = false;
        field_0x34 = 1;
        field_0x3d = false;
        field_0x3e = true;
    }
    ~UnkLaserGotoParams_l44450c() {
        vtable = g_unk_7101a25b38 + 2;
        fn_71000a1c60(&value);
    }

    void SetValue(const CType* type, const void* object) {
        fn_71000a1c60(&value);
        fn_71000a18d4(&value, type, object, false);
    }
};

struct UnkLaserTunable_l44450c {
    u8 pad_0x0[0xf0];
    f32 reach;  // 0xf0
    f32 angle;  // 0xf4
};

struct UnkZeroLaserAttack_l44450c {
    u8 pad_0x0[0x8];
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x40];
    UnkLaserTunable_l44450c* tunable;  // 0x50
    u8 pad_0x58[0x4];
    f32 scale;  // 0x5c
    u8 pad_0x60[0x34];
    UnkLaserPoint_l44450c target;  // 0x94
};

struct UnkZeroLaserAttack_l443eac;

void fn_710044450c(UnkZeroLaserAttack_l443eac* attack) {
    UnkZeroLaserAttack_l44450c* self = reinterpret_cast<UnkZeroLaserAttack_l44450c*>(attack);
    UnkActor* target = fn_7100d7c990(self->owner);
    f32 x = target->field_0x44;
    f32 y = target->field_0x54;
    f32 z = target->field_0x64;
    self->target.x = x;
    self->target.y = y;
    self->target.z = z;

    UnkLaserGotoParams_l44450c params;
    params.field_0x1c = true;
    params.field_0x18 = 1.2f;
    bool flipped = fn_7101178e6c(static_cast<UnkTakumakuComponent*>(self->owner->field_0x220), 4);
    params.field_0x14 = true;
    params.dir.Set(flipped ? g_unk_7101649688 : g_unk_7101649670);
    params.field_0x3f = false;
    params.field_0x40 = true;
    params.field_0x38 = 20.0f;
    params.field_0x3c = true;

    f32 reach = self->scale * self->tunable->reach;
    self->target.x += reach / tanf(self->tunable->angle * 3.141592653589793 / 180.0);

    UnkLaserPointTarget_l44450c point(self->target.x, self->target.y + self->tunable->reach, self->target.z);
    params.field_0x88 = true;
    params.SetValue(fn_7100701c54(), &point);
    fn_71006f4b0c(self->owner->field_0x298, &params, 1);
}
