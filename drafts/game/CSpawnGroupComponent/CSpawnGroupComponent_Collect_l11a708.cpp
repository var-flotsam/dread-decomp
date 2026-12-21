// CSpawnGroupComponent unit (tools/tu_map.py unit 2703): walks the group's holders from a start index (random
// unless the flag at +0x142 is set), and for each whose actor accepts the timer collects its entry into `out`.
// Names and layouts are placeholders.
#include <stdlib.h>

#include "base/CountedRef.h"
#include "game/CBatalloonAIComponent.h"
#include "game/CGameLink.h"
#include "game/UnkList_71011199cc.h"
#include "game/UnkList_71011199ccNode.h"
#include "game/UnkRef_c3.h"
#include "game/UnkSpawnHolder.h"
#include "game/UnkTU1102.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2704.h"
#include "base/global/CRntVector.h"
#include "types.h"

UnkSpawnHolder* fn_710111a968(base::global::CRntVector<UnkSpawnHolder>* self, u32 index);

struct UnkSpawnTarget_l11a708 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkActor* owner;  // 0x30
};

struct UnkSpawnGroup_l11a708 {
    void** vtable;
    u8 pad_0x8[0x60];
    base::global::CRntVector<UnkSpawnHolder> holders;  // 0x68
    u8 pad_0x88[0x141 - 0x68 - sizeof(base::global::CRntVector<UnkSpawnHolder>)];
    bool field_0x141;
    bool field_0x142;
    u8 pad_0x143[0x35];
    f32 field_0x178;
    u8 pad_0x17c[4];
    f32 field_0x180;
    u8 pad_0x184[4];
    s32 field_0x188;

    bool vf_0x168() { return reinterpret_cast<bool (*)(UnkSpawnGroup_l11a708*)>(vtable[0x168 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkSpawnGroup_l11a708, field_0x141) == 0x141, "layout");
static_assert(__builtin_offsetof(UnkSpawnGroup_l11a708, field_0x178) == 0x178, "layout");

// Resolves the holder's link on first use and returns its target.
static UnkSpawnTarget_l11a708* Resolve(UnkSpawnHolder* holder) {
    if (holder->state == 1) {
        {
            UnkRef_c3 ref = fn_71003df480(&holder->callbacks);
            fn_71006eb8cc(&holder->handle, reinterpret_cast<const base::CountedRef*>(&ref));
        }
        holder->state = 2;
    }
    return static_cast<CGameLinkHandle<UnkSpawnTarget_l11a708>*>(holder->handle.ptr)->target;
}

void fn_710111a708(UnkSpawnGroup_l11a708* self, bool flag, UnkList_71011199cc* out) {
    if (!self->vf_0x168())
        return;
    u32 n = self->holders.count;
    if (n == 0)
        return;
    u32 random = (u32)rand() % n;
    u32 start = self->field_0x142 ? 0 : random;
    u32 idx = start;
    u32 spawned = 0;
    bool keep = true;
    do {
        if (self->field_0x141) {
            for (u32 i = 0; i < n; ++i) {
                if (fn_7100d7bea0(Resolve(fn_710111a968(&self->holders, i))->owner, 0))
                    return;
            }
        }
        UnkSpawnTarget_l11a708* target = Resolve(fn_710111a968(&self->holders, idx));
        if (reinterpret_cast<bool (*)(UnkSpawnTarget_l11a708*, f32)>(target->vtable[0x168 / 8])(target, self->field_0x178)) {
            void* entry = reinterpret_cast<void* (*)(UnkObj_7101129240*, bool)>(&fn_7101129b08)(
                reinterpret_cast<UnkObj_7101129240*>(target), false);
            auto* node = static_cast<UnkList_71011199ccNode*>(out->allocator->Allocate(sizeof(UnkList_71011199ccNode), 8, out->flags));
            if (node) {
                node->value = reinterpret_cast<u64>(entry);
                node->next = nullptr;
                out->PushBack(node);
            }
            if (!self->vf_0x168())
                return;
            ++spawned;
            keep = self->field_0x180 <= 1.1920929e-7f;
            if (!(keep | !flag))
                keep = (s32)spawned < self->field_0x188;
        }
        idx = (idx + 1) % n;
    } while (idx != start && keep);
}
