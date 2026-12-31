// CAIGotoPointNavigationState::STarget unit: constructor of the target object (vtable 0x7101a6bb48), on its base
// (fn_7100703814), with the embedded parameter block (its own vtable) at +0xb0, cleared state and the path query at
// +0x140.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/reflection/UnkReflValue.h"
#include "game/CAIGotoPointNavigationState/STarget.h"
#include "game/UnkTU1124.h"
#include "game/UnkTU1130.h"
#include "game_s2/UnkParams.h"
#include "types.h"

// The embedded parameter block (its first part laid out as game_s2/UnkParams.h).
struct UnkGotoTargetParams {
    void** vtable;
    base::math::CVector3D field_0x8;
    bool field_0x14;
    u8 pad_0x15[7];
    bool field_0x1c;
    u8 pad_0x1d[3];
    void* field_0x20;
    void* field_0x28;
    bool field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;
    u8 pad_0x38[4];
    bool field_0x3c;
    u8 pad_0x3d;
    bool field_0x3e;
    u8 pad_0x3f;
    bool field_0x40;
    u8 pad_0x41[7];
    u64 field_0x48;
    u64 field_0x50;
    bool field_0x58;
    u8 pad_0x59[0xf];
    bool field_0x68;
    u8 pad_0x69;
    bool field_0x6a;
    u8 pad_0x6b[5];
    base::reflection::UnkReflValue field_0x70;
    bool field_0x88;
};

struct UnkGotoTargetNew {
    void** vtable;
    u8 pad_0x8[0xa8];
    UnkGotoTargetParams params;  // 0xb0
    u8 query[0x38180 - 0x140];   // 0x140
    bool field_0x38180;
};
static_assert(__builtin_offsetof(UnkGotoTargetNew, query) == 0x140, "UnkGotoTargetNew layout");
static_assert(__builtin_offsetof(UnkGotoTargetNew, field_0x38180) == 0x38180, "UnkGotoTargetNew layout");

void fn_7100702140(UnkGotoTargetNew* self, u32 id) {
    fn_7100703814(reinterpret_cast<UnkUnit1124Object*>(self), id);
    self->vtable = g_unk_7101a6bb48 + 2;
    self->params.field_0x8 = {};
    self->params.field_0x14 = false;
    self->params.field_0x1c = false;
    self->params.field_0x20 = nullptr;
    self->params.field_0x28 = nullptr;
    self->params.field_0x30 = false;
    self->params.vtable = g_unk_7101a25b38 + 2;
    self->params.field_0x3c = false;
    self->params.field_0x3e = false;
    self->params.field_0x40 = false;
    self->params.field_0x68 = false;
    self->params.field_0x6a = false;
    self->params.field_0x48 = 0;
    self->params.field_0x58 = false;
    self->params.field_0x70 = base::reflection::refl_EmptyValue();
    self->params.field_0x88 = false;
    self->params.field_0x34 = 1;
    self->params.field_0x50 = 0;
    fn_7100706818(reinterpret_cast<UnkSelf_nq41*>(self->query), self);
    self->field_0x38180 = false;
}
