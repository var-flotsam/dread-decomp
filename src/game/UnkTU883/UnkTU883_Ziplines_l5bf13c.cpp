// CHydrogigaAIComponent's unit: fn_71005bf13c looks up the two "zipline_bottom_hydrogiga" entities and sets
// each one's rail to the Hydrogiga's value (+0x55c of the object at +0x149a0), then to the level of its two
// linked parts.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CWaterTriggerChangeComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU883.h"
#include "types.h"

using base::global::CStrId;

struct UnkZiplineComponent_b0080;
void fn_710091c8b8(UnkZiplineComponent_b0080* self, f32 value);
void fn_710091c8c0(UnkZiplineComponent_b0080* self, f32 value);

// What fn_71005c1008 finds: a liquid pool's component.
struct UnkHydrogigaPool_l5bf13c {
    u8 pad_0x0[0x44];
    u8 moving;  // 0x44
    u8 pad_0x45[0x178 - 0x45];
    f32 level;  // 0x178
};

struct UnkHydrogigaPartRef_l5bf13c {
    u8 pad_0x0[0x18];
    u64 id;  // 0x18
};

struct UnkHydrogigaPartLink_l5bf13c {
    u8 pad_0x0[0x10];
    UnkHydrogigaPartRef_l5bf13c* ref;  // 0x10
};

struct UnkHydrogigaValue_l5bf13c {
    u8 pad_0x0[0x55c];
    f32 value;  // 0x55c
};

struct UnkHydrogigaZiplines_l5bf13c {
    u8 pad_0x0[0x149a0];
    UnkHydrogigaValue_l5bf13c* field_0x149a0;
    UnkHydrogigaPartLink_l5bf13c* parts[2];  // 0x149a8
};

// The level of the two linked parts: that of the first flagged one, else the first part's value.
static inline f32 Level_l5bf13c(UnkHydrogigaZiplines_l5bf13c* self) {
    auto* a = reinterpret_cast<UnkHydrogigaPool_l5bf13c*>(fn_71005c1008(self->parts[0]->ref->id));
    auto* b = reinterpret_cast<UnkHydrogigaPool_l5bf13c*>(fn_71005c1008(self->parts[1]->ref->id));
    if (a->moving | b->moving)
        return fn_7100a68874(reinterpret_cast<char*>(a->moving ? a : b));
    return a->level;
}

// The entity named `name`, looked up with the flags `value`.
static inline UnkWeakTarget* FindEntity_l5bf13c(UnkGameManager* manager, const CStrId& name, u32 value) {
    u64 key = name.data->Key();
    alignas(8) u32 flags = value;
    return fn_7100debbc8(manager, &key, &flags);
}

void fn_71005bf13c(UnkHydrogigaZiplines_l5bf13c* self) {
    static CStrId s_zipline0("zipline_bottom_hydrogiga_000", true);
    static CStrId s_zipline1("zipline_bottom_hydrogiga_001", true);
    base::global::CRntVector<UnkWeakTarget*> ziplines(0xf);
    ziplines.PushBack(FindEntity_l5bf13c(g_unk_7101d47310, s_zipline0, g_unk_71727bebb8));
    ziplines.PushBack(FindEntity_l5bf13c(g_unk_7101d47310, s_zipline1, g_unk_71727bebb8));
    for (u32 i = 0; i < ziplines.count; ++i) {
        if (UnkWeakTarget* zipline = ziplines.data[i]) {
            auto* rail = reinterpret_cast<UnkZiplineComponent_b0080*>(fn_71005c3084(zipline));
            fn_710091c8b8(rail, self->field_0x149a0->value);
            fn_710091c8c0(rail, Level_l5bf13c(self));
        }
    }
    ziplines.Free();
}
