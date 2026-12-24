// The minimap manager's unit (CTunableMinimapManager): constructor of the tunable minimap record: three empty
// string ids, some bounds, a timed curve, then the unit's parameters for it copied in. Names and layouts are
// placeholders.
#include <new>

#include "../../../src/game_s7/UnkStaticInitS7.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkTU2567.h"
#include "../../../src/game_aca57c/UnkBufferString.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;
using unk_static_init::UnkTimedCurveParams;

extern UnkTimedCurveParams g_unk_71727cc610;

// A timed curve that runs between an off and an on value (as fn_7100eb7358 drives it): the curve itself, then
// its parameters at +0x50.
struct UnkCurve_le8ba88 {
    u64 field_0x0;
    u64 field_0x8;
    u32 field_0x10;
    CRntString running_modifiers;  // 0x18: the letters of the run in progress
    u32 field_0x48;
    f32 off_value;  // 0x50
    f32 on_value;   // 0x54
    f32 duration;   // 0x58
    u8 pad_0x5c[4];
    UnkBufferString<0x20, g_unk_7101a1b5a0> modifiers;
    u32 repeat_mode;  // 0xc8
    u32 field_0xcc;
    u8 pad_0xd0[4];
    bool field_0xd4;
    bool on;
};
static_assert(__builtin_offsetof(UnkCurve_le8ba88, modifiers) == 0x60, "layout");
static_assert(__builtin_offsetof(UnkCurve_le8ba88, on) == 0xd5, "layout");

struct UnkTunableMinimap_le8ba88 {
    u32 field_0x0;
    s32 field_0x4;
    CStrId ids[3];
    u64 field_0x20;
    f32 field_0x28;
    f32 field_0x2c;
    f32 field_0x30;
    f32 field_0x34;
    f32 field_0x38;
    u8 pad_0x3c[4];
    UnkCurve_le8ba88 curve;
};
static_assert(__builtin_offsetof(UnkTunableMinimap_le8ba88, curve) == 0x40, "layout");

// An empty id, creating the pool first when there is none.
static inline void MakeEmpty(CStrId* id) {
    id->data = nullptr;
    if (!g_string_pool)
        base::global::EnsureStringPool();
    id->data = &g_string_pool->empty;
}

void fn_7100e8ba88(UnkTunableMinimap_le8ba88* self) {
    self->field_0x4 = -1;
    MakeEmpty(&self->ids[0]);
    MakeEmpty(&self->ids[1]);
    MakeEmpty(&self->ids[2]);
    self->field_0x20 = 0;
    self->curve.field_0x8 = 0;
    self->curve.field_0x10 = 0;
    self->field_0x28 = 0.0f;
    self->field_0x2c = 3.4028235e38f;
    self->field_0x30 = 3.4028235e38f;
    self->field_0x34 = -3.4028235e38f;
    self->field_0x38 = -3.4028235e38f;
    self->curve.field_0x0 = 0;
    new (&self->curve.running_modifiers) CRntString(g_empty_text);
    self->curve.field_0x48 = 0;
    self->curve.off_value = 1.0f;
    self->curve.on_value = 1.0f;
    self->curve.duration = 1.0f;
    new (&self->curve.modifiers) UnkBufferString<0x20, g_unk_7101a1b5a0>();
    self->curve.repeat_mode = 0;
    self->curve.field_0xcc = 0;
    self->curve.field_0xd4 = true;
    self->curve.on = false;

    const UnkTimedCurveParams* params = &g_unk_71727cc610;
    const CRntString* modifiers = reinterpret_cast<const CRntString*>(params->field_0x10);
    bool changed;
    if (params->field_0x4 == self->curve.on_value && !CRntString_KeysDiffer(modifiers, self->curve.modifiers.Str()))
        changed = params->field_0x8 != self->curve.duration;
    else
        changed = true;
    self->curve.off_value = params->field_0x0;
    self->curve.on_value = params->field_0x4;
    self->curve.duration = params->field_0x8;
    CRntString_Assign(self->curve.modifiers.Str(), modifiers);
    self->curve.repeat_mode = params->field_0x78;
    if (changed && self->curve.on)
        fn_7100eb7358(&self->curve, 0, 1);
}
