// CCharClassWaterPoolComponent (unit 1396): dropping the pool's two timeline ids, resolving every
// lazily resolved handle of its 0x48-byte entries (the shape of CTutoExitLogicAction_b47.cpp) and
// passing what each names to fn_71007e670c, before the shared reset fn_7100901260.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "game/CCharClassLiquidPoolComponent.h"
#include "game/CCharClassSteamJetComponent.h"
#include "game/UnkCountedWater_b51.h"
#include "game/UnkTU437.h"
#include "game/UnkWaterPool.h"
#include "game/UnkTimelineComponent.h"

using UnkRef = base::UnkRefPtrMember;

struct UnkWaterTarget;
void fn_71007e670c(UnkWaterTarget* target, f32 value);

struct UnkLavaPool_b48;

extern u64 g_unk_710164b1e8;
extern u64 g_unk_710164b1f0;

void fn_7100909cdc(UnkWaterPool* self) {
    if (self->owner) {
        if (UnkTimelineComponent* timeline = self->owner->timeline) {
            fn_7100a2b7b8(timeline, &g_unk_710164b1e8);
            fn_7100a2b7b8(timeline, &g_unk_710164b1f0);
        }
    }
    for (u64 i = 0; i < self->entries.count; ++i) {
        UnkWaterSet* entry = &self->entries.data[i].set;
        if (entry->state == 1) {
            {
                UnkRef fresh = fn_7100353be8(&entry->path);
                fn_710031d208(&entry->handle, reinterpret_cast<const base::CountedRef*>(&fresh));
            }
            entry->state = 2;
        }
        auto* c = static_cast<UnkCountedWater_b51*>(entry->handle.ptr);
        if (UnkWaterTarget* target = fn_710089a1b0(c ? c->field_0x10 : nullptr))
            fn_71007e670c(target, -1.0f);
    }
    self->field_0xd48 = false;
    fn_7100901260(reinterpret_cast<UnkLavaPool_b48*>(self));
}
