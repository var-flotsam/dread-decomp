// CAccessPointComponent unit: for each linked door entry of the access point (array at +0x898, count at
// +0x8a0) it resolves the door, binds the access point's callback to the user's weak target once, and
// unlocks or re-ids the door. Names and layouts are placeholders.
#include "base/CountedRef.h"
#include "base/global/CStrId.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/CCharClassEventScenarioComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU1376.h"
#include "game/UnkTU367.h"
#include "game/UnkTU437.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkWeakTarget;
struct UnkDoorLock;

bool fn_71008d5e28(UnkDoorLock* door);
u8 fn_71008d1e10(UnkDoorLock* door);
u32 fn_7100a74590(void* a, void* b);

struct UnkApHandle_la6e05c {
    void** vtable;
    s32 refs;
    u8 pad_0xc[4];
    UnkWeakTarget* target;  // 0x10
};

struct UnkApEntry_la6e05c {
    u8 pad_0x0[8];
    u8 source[0x28];  // 0x8
    s32 state;        // 0x30
    u8 pad_0x34[4];
    UnkApHandle_la6e05c* handle;  // 0x38
};

struct UnkApDoor_la6e05c {
    u8 pad_0x0[0x40c];
    u32 field_0x40c;
};

struct UnkApOwner_la6e05c {
    u8 pad_0x0[0x30];
    u64 field_0x30;
};

struct UnkAp_la6e05c {
    u8 pad_0x0[0x30];
    UnkApOwner_la6e05c* owner;  // 0x30
    u8 pad_0x38[0x840];
    UnkAp_la6e05c* field_0x878_pad[0];
    u8 link[8];  // 0x878
    UnkAp_la6e05c* self_ref;  // 0x880
    u32 (*callback)(void*, void*);  // 0x888
    UnkApHandle_la6e05c* bound;  // 0x890
    u8 pad_0x898[0];
    u8 entries[8];  // 0x898
    u8 pad_0x8a0[0];
    u32 count;  // 0x8a0
};

UnkApEntry_la6e05c* fn_71007b0e04(void* array, u32 index);

static inline void ReleaseHandle(UnkApHandle_la6e05c* h) {
    if (h && --h->refs == 0)
        reinterpret_cast<void (*)(UnkApHandle_la6e05c*)>(h->vtable[2])(h);
}

s32 fn_7100a6e05c(UnkAp_la6e05c* self, const u64* who) {
    if (self->owner->field_0x30 != *who || self->count == 0)
        return 0;
    bool bound = false;
    for (u32 i = 0; i < self->count; i++) {
        UnkApEntry_la6e05c* entry = fn_71007b0e04(self->entries, i);
        if (entry->state == 1) {
            base::UnkRefPtrMember ref = fn_7100353be8(entry->source);
            fn_710031d208(reinterpret_cast<base::CountedRef*>(&entry->handle), reinterpret_cast<const base::CountedRef*>(&ref));
            entry->state = 2;
        }
        UnkWeakTarget* target = entry->handle ? entry->handle->target : nullptr;
        UnkDoorLock* door = fn_71002af860(target);
        if (!door)
            continue;
        UnkWeakTarget* weak = fn_71007e4924(target);
        if (weak && !fn_71008d5e28(door)) {
            bool playing = fn_710117ae38(reinterpret_cast<UnkAnimationComponent*>(weak), GameManagerIdTable().field_0xb10.data->Key(), false);
            if (!(bound | playing)) {
                self->self_ref = self;
                self->callback = fn_7100a74590;
                UnkApHandle_la6e05c* old = self->bound;
                if (old) {
                    if (old->target)
                        fn_710117b3f0(old->target, self->link);
                    ReleaseHandle(old);
                    self->bound = nullptr;
                }
                fn_7100316018(reinterpret_cast<UnkWeakTarget*>(weak), reinterpret_cast<UnkWeakRef*>(&self->bound));
                fn_710117b3e8(self->bound ? self->bound->target : nullptr, self->link);
                bound = true;
            }
        }
        if (fn_71008d1e10(door)) {
            fn_71008d498c(reinterpret_cast<UnkDoorLife_b44a2*>(door), 1, 0, 0);
            reinterpret_cast<UnkApDoor_la6e05c*>(door)->field_0x40c = 2;
        } else {
            base::global::CStrId id = g_empty_str_id;
            fn_71008d586c(door, true, false, &id);
        }
    }
    return 0;
}
