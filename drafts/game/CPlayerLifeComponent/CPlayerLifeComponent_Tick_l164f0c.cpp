// CPlayerLifeComponent's unit (tools/tu_map.py unit 2716): counts down the hit flash and the grace
// period, and switches the low-life timeline ids on the model updater. Names and layouts are placeholders.
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU39.h"
#include "game/UnkTimelineComponent.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;
using base::reflection::ReflectedObject;

struct UnkInventory;
struct UnkLifeMessage_ovb0049;

extern const u64 g_unk_710164d050;
extern const u64 g_unk_710164d058;
extern const u64 g_unk_710164d060;

struct UnkLifeTarget_ovb0049 {
    void** vtable;
    void vf_0x1e8(bool value) {
        reinterpret_cast<void (*)(UnkLifeTarget_ovb0049*, bool)>(vtable[0x1e8 / 8])(this, value);
    }
};

struct UnkPlayerLifeActor_ovb0049 {
    u8 pad_0x0[0x200];
    UnkLifeTarget_ovb0049* field_0x200;
    u8 pad_0x208[0x20];
    ReflectedObject* model_updater;  // 0x228
    u8 pad_0x230[0x40];
    UnkInventory* inventory;  // 0x270
};

struct UnkPlayerLifeOwner_ovb0049 {
    u8 pad_0x0[0xa4];
    f32 field_0xa4;
};

struct UnkPlayerLife_ovb0049 {
    char* vtable;
    u8 pad_0x8[0x28];
    UnkPlayerLifeActor_ovb0049* actor;  // 0x30
    u8 pad_0x38[0x18];
    f32 max_life;  // 0x50
    f32 life;      // 0x54
    u8 pad_0x58[0xc];
    bool field_0x64;
    u8 pad_0x65[0x7];
    bool field_0x6c;
    u8 pad_0x6d[0x3];
    s32 state;  // 0x70
    u8 pad_0x74[0x1d4];
    u8 timer_0x248[0xb8];
    CStrId id_0x300;
    f32 field_0x308;
    f32 field_0x30c;
    f32 field_0x310;
    s32 field_0x314;
    f32 shards;  // 0x318
    bool field_0x31c;
    u8 pad_0x31d[0x3];
    f32 field_0x320;
    bool field_0x324;
    u8 pad_0x325[0x3];
    CFilePathStrId id_0x328;
    bool field_0x330;
    u8 pad_0x331[0x3];
    f32 field_0x334;
    f32 field_0x338;
    f32 field_0x33c;
    s32 field_0x340;
    s32 field_0x344;
    bool flag_0x348;
    bool field_0x349;
    u8 pad_0x34a[0x6];
    u8 message_0x350[0x100];
    bool field_0x450;
    u8 pad_0x451[0x7];
    UnkPlayerLifeOwner_ovb0049* owner;  // 0x458
    f32 field_0x460;
    u8 pad_0x464[0x4];
    u8 timer_0x468[0xb0];
    bool field_0x518;
    bool field_0x519;
    bool field_0x51a;

    UnkActor* Actor() { return reinterpret_cast<UnkActor*>(actor); }

    void vf_0x168(bool flag, f32 value) {
        reinterpret_cast<void (*)(UnkPlayerLife_ovb0049*, bool, f32)>(
            reinterpret_cast<void**>(vtable)[0x168 / 8])(this, flag, value);
    }
    void vf_0x170(f32 value) {
        reinterpret_cast<void (*)(UnkPlayerLife_ovb0049*, f32)>(reinterpret_cast<void**>(vtable)[0x170 / 8])(
            this, value);
    }
    void vf_0x1d0(s32 kind, UnkLifeMessage_ovb0049* message) {
        reinterpret_cast<void (*)(UnkPlayerLife_ovb0049*, s32, UnkLifeMessage_ovb0049*)>(
            reinterpret_cast<void**>(vtable)[0x1d0 / 8])(this, kind, message);
    }
};
static_assert(__builtin_offsetof(UnkPlayerLife_ovb0049, id_0x328) == 0x328, "layout");
static_assert(__builtin_offsetof(UnkPlayerLife_ovb0049, message_0x350) == 0x350, "layout");
static_assert(__builtin_offsetof(UnkPlayerLife_ovb0049, owner) == 0x458, "layout");
static_assert(__builtin_offsetof(UnkPlayerLife_ovb0049, field_0x51a) == 0x51a, "layout");

// Ends the grace period and clears the timeline ids it set.
static inline void ClearGrace(UnkPlayerLife_ovb0049* self) {
    self->field_0x334 = 0.0f;
    self->field_0x340 = 0;
    self->field_0x344 = 0;
    fn_7100d7c94c(self->Actor(), &g_unk_710164d058);
    fn_7100d7c94c(self->Actor(), &g_unk_710164d060);
    if (!self->flag_0x348)
        fn_7100d7c94c(self->Actor(), &g_unk_710164d050);
}

// Turns the hit flash on unless it is on already or the player is dead.
static inline void ShowFlash(UnkPlayerLife_ovb0049* self) {
    if (self->flag_0x348 != true && self->state != 2) {
        self->flag_0x348 = true;
        fn_7100d7c828(self->Actor(), &g_unk_710164d050, false);
    }
}

void fn_7101164f0c(UnkPlayerLife_ovb0049* self, f32 dt) {
    // The hit flash.
    if (self->field_0x338 > 0.0f) {
        self->field_0x338 -= dt;
        if (self->field_0x338 <= 0.0f) {
            if (fn_710002fb70(self->timer_0x248))
                fn_710002fa90(self->timer_0x248);
            self->field_0x338 = 0.0f;
            if (self->flag_0x348) {
                self->flag_0x348 = false;
                fn_7100d7c94c(self->Actor(), &g_unk_710164d050);
                self->field_0x338 = 0.0f;
            }
        }
    }

    // The grace period.
    if (!(self->field_0x334 > 0.0f))
        return;
    self->field_0x334 -= dt;
    if (self->field_0x334 <= 0.0f) {
        self->field_0x334 = 0.0f;
        self->field_0x340 = 0;
    }
    self->field_0x33c += dt;

    ReflectedObject* updater = self->actor->model_updater;
    if (!updater || !fn_710009d50c(updater->refl_GetDynamicClass(), fn_7100939af4()))
        return;

    if (self->field_0x334 <= 0.0f) {
        ClearGrace(self);
        if (self->field_0x338 > 0.0f) {
            self->field_0x338 += 0.1f;
            ShowFlash(self);
        }
        return;
    }

    s32 mode;
    switch (self->field_0x340) {
    case 1:
        mode = self->field_0x334 <= self->owner->field_0xa4 - self->field_0x308 ? 1 : 2;
        break;
    case 2:
        mode = 1;
        break;
    default:
        mode = 0;
        break;
    }
    if (self->field_0x344 == mode)
        return;
    self->field_0x344 = mode;
    switch (mode) {
    case 0:
        fn_7100d7c94c(self->Actor(), &g_unk_710164d058);
        fn_7100d7c94c(self->Actor(), &g_unk_710164d060);
        break;
    case 1:
        fn_7100d7c94c(self->Actor(), &g_unk_710164d058);
        fn_7100d7c828(self->Actor(), &g_unk_710164d060, false);
        break;
    case 2:
        fn_7100d7c94c(self->Actor(), &g_unk_710164d060);
        fn_7100d7c828(self->Actor(), &g_unk_710164d058, false);
        break;
    }
}
