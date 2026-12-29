// CCharClassWaterPoolComponent (unit 1396), the counterpart of fn_7100909cdc
// (CCharClassWaterPoolComponent_Reset_b51.cpp): when the two words at +0xcf8/+0xcfc differ, sets one of the
// pool's two timeline ids (by `second`) to the mask of all timeline layers, resolves every entry's lazily
// resolved handle and passes what each names to fn_71007e6778, then raises +0xd48.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s2/UnkSpitSend.h"
#include "base/CountedRef.h"
#include "game/CCharClassSteamJetComponent.h"
#include "game/UnkTU437.h"
#include "game/UnkTimelineCalls.h"
#include "game/UnkCountedWater_b51.h"
#include "game/UnkWaterPool.h"
#include "game/UnkTimelineComponent.h"
#include "base/UnkDestructors.h"
#include "types.h"

using UnkRef = base::UnkRefPtrMember;

struct UnkWaterTarget;
void fn_71007e6778(UnkWaterTarget* target, f32 value);

extern u64 g_unk_710164b1e8;
extern u64 g_unk_710164b1f0;

struct UnkWaterPool_A5_b63;

// Takes the handle's value from the source (state 1 -> 2).
static inline void Resolve_A5_b63(UnkWaterSet* entry) {
    UnkRef fresh = fn_7100353be8(&entry->path);
    fn_710031d208(&entry->handle, reinterpret_cast<const base::CountedRef*>(&fresh));
}

void fn_7100909f84(UnkWaterPool_A5_b63* pool, bool second) {
    UnkWaterPool* self = reinterpret_cast<UnkWaterPool*>(pool);
    if (self->field_0xcfc == self->field_0xcf8)
        return;
    if (self->owner) {
        if (UnkTimelineComponent* timeline = self->owner->timeline) {
            const u64* key = second ? &g_unk_710164b1f0 : &g_unk_710164b1e8;
            goto start;  // the mask gets no lifetime markers and keeps its own slot
            base::reflection::UnkReflTypeIdArg mask;
        start:
            mask.id = base::global::timeline::AllLayers().bits;
            fn_7100a2cb7c(timeline, key, &mask.id, false, -1.0f);
        }
    }
    for (u64 i = 0; i < self->entries.count; ++i) {
        UnkWaterSet* entry = &self->entries.data[i].set;
        if (entry->state == 1) {
            Resolve_A5_b63(entry);
            entry->state = 2;
        }
        auto* c = static_cast<UnkCountedWater_b51*>(entry->handle.ptr);
        if (UnkWaterTarget* target = fn_710089a1b0(c ? c->field_0x10 : nullptr))
            fn_71007e6778(target, -1.0f);
    }
    self->field_0xd48 = true;
}
