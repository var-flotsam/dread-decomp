// The minimap manager's unit (CTunableMinimapManager): constructor of the tunable minimap record: three empty
// string ids, some bounds, a text block, then the unit's text style copied into the block.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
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
using unk_static_init::UnkBufferParam;

extern UnkBufferParam g_unk_71727cc610;

struct UnkStyledBlock_le8ba88 {
    u64 field_0x0;
    u64 field_0x8;
    u32 field_0x10;
    CRntString text;
    u32 field_0x48;
    f32 field_0x50;
    f32 field_0x54;
    f32 field_0x58;
    u8 pad_0x5c[4];
    UnkBufferString<0x20, g_unk_7101a1b5a0> font;
    u32 field_0xc8;
    u32 field_0xcc;
    u8 pad_0xd0[4];
    bool field_0xd4;
    bool in_use;
};
static_assert(__builtin_offsetof(UnkStyledBlock_le8ba88, font) == 0x60, "layout");
static_assert(__builtin_offsetof(UnkStyledBlock_le8ba88, in_use) == 0xd5, "layout");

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
    UnkStyledBlock_le8ba88 block;
};
static_assert(__builtin_offsetof(UnkTunableMinimap_le8ba88, block) == 0x40, "layout");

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
    self->block.field_0x8 = 0;
    self->block.field_0x10 = 0;
    self->field_0x28 = 0.0f;
    self->field_0x2c = 3.4028235e38f;
    self->field_0x30 = 3.4028235e38f;
    self->field_0x34 = -3.4028235e38f;
    self->field_0x38 = -3.4028235e38f;
    self->block.field_0x0 = 0;
    new (&self->block.text) CRntString(g_empty_text);
    self->block.field_0x48 = 0;
    self->block.field_0x50 = 1.0f;
    self->block.field_0x54 = 1.0f;
    self->block.field_0x58 = 1.0f;
    new (&self->block.font) UnkBufferString<0x20, g_unk_7101a1b5a0>();
    self->block.field_0xc8 = 0;
    self->block.field_0xcc = 0;
    self->block.field_0xd4 = true;
    self->block.in_use = false;

    const UnkBufferParam* style = &g_unk_71727cc610;
    const CRntString* font = reinterpret_cast<const CRntString*>(style->field_0x10);
    bool changed;
    if (style->field_0x4 == self->block.field_0x54 && !CRntString_KeysDiffer(font, self->block.font.Str()))
        changed = style->field_0x8 != self->block.field_0x58;
    else
        changed = true;
    self->block.field_0x50 = style->field_0x0;
    self->block.field_0x54 = style->field_0x4;
    self->block.field_0x58 = style->field_0x8;
    CRntString_Assign(self->block.font.Str(), font);
    self->block.field_0xc8 = style->field_0x78;
    if (changed && self->block.in_use)
        fn_7100eb7358(&self->block, 0, 1);
}
