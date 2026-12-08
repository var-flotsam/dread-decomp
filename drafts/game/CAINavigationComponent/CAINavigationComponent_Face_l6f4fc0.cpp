// CAINavigationComponent unit. fn_71006f4fc0: hands itself a kind-5 parameter block whose direction points
// from the owner (+0x30) at the actor fn_7100d7c990 picks: only its side along x (one of two fixed directions)
// when `sideOnly`, otherwise the normalised direction to it. Names and layouts are placeholders.
#include <math.h>

#include "game/UnkActor.h"
#include "game_s2/UnkParams.h"
#include "types.h"

struct UnkDir_l6f4fc0 {
    f32 x;
    f32 y;
    f32 z;
};

__attribute__((visibility("hidden"))) extern const UnkDir_l6f4fc0 g_unk_710164a8a8;
__attribute__((visibility("hidden"))) extern const UnkDir_l6f4fc0 g_unk_710164a8b4;

// A direction that may be unset; constructed zeroed and unset.
struct UnkOptionalDir_l6f4fc0 {
    UnkDir_l6f4fc0 value;
    bool isSet;
    UnkOptionalDir_l6f4fc0() : value(), isSet(false) {}
};

struct UnkDirParams_l6f4fc0 {
    void** vtable;
    UnkOptionalDir_l6f4fc0 dir;  // 0x8
    u32 field_0x18;
    u8 field_0x1c;
    u8 pad_0x1d[3];
    u64 field_0x20;
    u64 field_0x28;
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;
    u8 pad_0x38;
    u8 field_0x39;
    u8 pad_0x3a;
    u8 field_0x3b;
    u8 pad_0x3c;
    u8 field_0x3d;
};

struct UnkNavigation_l6f4fc0 {
    u8 pad_0x0[0x30];
    UnkActor* owner;  // 0x30
};

void fn_71006f4fc0(UnkNavigation_l6f4fc0* self, bool sideOnly) {
    UnkDirParams_l6f4fc0 params;
    params.field_0x20 = 0;
    params.field_0x28 = 0;
    params.vtable = g_unk_7101a25b10 + 2;
    params.field_0x34 = 5;
    params.field_0x30 = 0;
    params.field_0x39 = 0;
    params.field_0x3b = 0;
    params.field_0x3d = 0;
    params.field_0x18 = 0;
    params.field_0x1c = 1;

    UnkActor* target = fn_7100d7c990(self->owner);
    UnkActor* owner = self->owner;
    f32 dx = target->field_0x44 - owner->field_0x44;
    if (sideOnly) {
        params.dir.value = dx > 0.0f ? g_unk_710164a8a8 : g_unk_710164a8b4;
    } else {
        f32 dy = target->field_0x54 - owner->field_0x54;
        f32 dz = target->field_0x64 - owner->field_0x64;
        f32 inv = 1.0f / (sqrtf(dx * dx + dy * dy + dz * dz) + 0.0001f);
        params.dir.value.x = dx * inv;
        params.dir.value.y = dy * inv;
        params.dir.value.z = dz * inv;
    }
    params.dir.isSet = true;
    fn_71006f4b0c(self, &params, 1);
}
