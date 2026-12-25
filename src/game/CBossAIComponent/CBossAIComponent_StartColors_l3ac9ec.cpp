// CBossAIComponent's unit (tools/tu_map.py unit 549): after the base's step (fn_7100369508), when the boss's
// settings ask for it, resets the color fade and, for each of the 15 color slots the boss's model knows, sets
// that slot to white, records it and applies the cleared color.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/FixedVector.h"
#include "base/math/CVector4D.h"
#include "game/CBossAIComponent.h"
#include "game/UnkSlots.h"
#include "game/UnkTU218.h"
#include "game/UnkTU253.h"
#include "types.h"

using base::math::CVector4D;
using base::math::UnkVector4D;

struct UnkMatOwner_b0193;
void fn_7100369508(UnkMatOwner_b0193* self);

extern const u64 g_unk_7101649138[15] __attribute__((visibility("hidden")));
extern const CVector4D g_unk_71016491b0 __attribute__((visibility("hidden")));

struct UnkBossColorModel_l3ac9ec {
    u8 pad_0x0[0x138];
    UnkSlots* slots;  // 0x138
};

struct UnkBossColorLinkSub_l3ac9ec {
    u8 pad_0x0[0x50];
    UnkBossColorModel_l3ac9ec* model;  // 0x50
};

struct UnkBossColorLink_l3ac9ec {
    u8 pad_0x0[0x1b8];
    void* field_0x1b8;
    u8 pad_0x1c0[0x68];
    UnkBossColorLinkSub_l3ac9ec* field_0x228;
};

struct UnkBossColorFlags_l3ac9ec {
    u8 pad_0x0[0x50c];
    bool field_0x50c;
    u8 pad_0x50d[0x3];
    bool field_0x510;
};

// A color slot set to white: which of the 15 it is, its id in the model and its color.
struct UnkBossColorEntry_l3ac9ec {
    u32 index;
    u32 id;
    UnkVector4D color;
};

using UnkBossColorEntries_l3ac9ec = base::FixedVector<UnkBossColorEntry_l3ac9ec, 8>;

static inline void Append(UnkBossColorEntries_l3ac9ec& entries, const UnkBossColorEntry_l3ac9ec& entry) {
    u32 n = entries.count;
    new (&entries.items()[n]) UnkBossColorEntry_l3ac9ec(entry);
    entries.count = n + 1;
}

struct UnkBossColorAI_l3ac9ec {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkBossColorLink_l3ac9ec* link;  // 0x30
    u8 pad_0x38[0x147d4];
    f32 fade_value;                             // 0x1480c
    f32 fade_timer;                             // 0x14810
    UnkBossColorEntries_l3ac9ec color_entries;  // 0x14814
    u8 pad_0x148d8[0x30];
    UnkBossColorFlags_l3ac9ec* flags;  // 0x14908
};
static_assert(__builtin_offsetof(UnkBossColorAI_l3ac9ec, fade_value) == 0x1480c, "layout");
static_assert(__builtin_offsetof(UnkBossColorAI_l3ac9ec, flags) == 0x14908, "layout");

static inline bool IsReady(const UnkBossColorLink_l3ac9ec& link, const UnkBossColorModel_l3ac9ec* model) {
    return (model != nullptr) & (link.field_0x1b8 != nullptr);
}

void fn_71003ac9ec(UnkBossColorAI_l3ac9ec* self) {
    fn_7100369508(reinterpret_cast<UnkMatOwner_b0193*>(self));
    if (self->flags->field_0x50c || !self->flags->field_0x510)
        return;
    UnkBossColorLink_l3ac9ec* link = self->link;
    if (!link->field_0x228)
        return;
    UnkBossColorModel_l3ac9ec* model = link->field_0x228->model;
    if (!IsReady(*link, model))
        return;
    self->fade_value = -1.0f;
    self->fade_timer = 0.0f;
    for (u32 i = 0; i < 15; ++i) {
        u32 id = 0xffffffff;
        if (fn_7100199d88(model->slots->info, &g_unk_7101649138[i], &id)) {
            UnkBossColorEntry_l3ac9ec entry = {i, id, {1.0f, 1.0f, 1.0f, 1.0f}};
            fn_71001c287c(model->slots, entry.id, 2, &entry.color, 1);
            Append(self->color_entries, entry);
            fn_71001c2764(model->slots, entry.id, 1, &g_unk_71016491b0, 1, true);
        }
    }
}
