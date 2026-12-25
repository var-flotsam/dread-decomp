// CSpawnGroupComponent unit (tools/tu_map.py unit 2703): walks the group's spawn points from a start index
// (random unless the flag at +0x142 is set) and collects what each one that accepts the timer spawns into `out`,
// until enough were collected or the walk is back at its start.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdlib.h>

#include "base/CountedRef.h"
#include "base/global/CRntVector.h"
#include "game/CBatalloonAIComponent.h"
#include "game/CGameLink.h"
#include "game/UnkList_71011199cc.h"
#include "game/UnkList_71011199ccNode.h"
#include "game/UnkRef_c3.h"
#include "game/UnkSpawnHolder.h"
#include "game/UnkTU1102.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2704.h"
#include "types.h"

struct UnkSpawnGroupUpdate_ovb0065;

UnkSpawnHolder* fn_710111a968(base::global::CRntVector<UnkSpawnHolder>* self, u32 index);

struct UnkSpawnTarget_l11a708 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkActor* owner;  // 0x30

    bool vf_0x168(f32 time) {
        return reinterpret_cast<bool (*)(UnkSpawnTarget_l11a708*, f32)>(vtable[0x168 / 8])(this, time);
    }
};

struct UnkSpawnGroup_l11a708 {
    void** vtable;
    u8 pad_0x8[0x60];
    base::global::CRntVector<UnkSpawnHolder> holders;  // 0x68
    u8 pad_0x90[0x141 - 0x90];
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

// Appends `value` to the list.
static inline void Append(UnkList_71011199cc* list, u64 value) {
    auto* node = static_cast<UnkList_71011199ccNode*>(
        list->allocator->Allocate(sizeof(UnkList_71011199ccNode), 8, list->flags));
    if (node) {
        node->value = value;
        node->next = nullptr;
        list->PushBack(node);
    }
}

void fn_710111a708(UnkSpawnGroupUpdate_ovb0065* group, bool flag, UnkList_71011199cc* out) {
    UnkSpawnGroup_l11a708* self = reinterpret_cast<UnkSpawnGroup_l11a708*>(group);
    if (!self->vf_0x168())
        return;
    u32 n = self->holders.count;
    if (n == 0)
        return;
    u32 random = (u32)rand() % n;
    u32 start = self->field_0x142 ? 0 : random;
    u32 index = start;
    s32 spawned = 0;
    bool more = true;
    bool done;
    do {
        if (self->field_0x141) {
            for (u32 i = 0; i < n; ++i) {
                if (fn_7100d7bea0(Resolve(fn_710111a968(&self->holders, i))->owner, 0))
                    return;
            }
        }
        UnkSpawnTarget_l11a708* target = Resolve(fn_710111a968(&self->holders, index));
        if (target->vf_0x168(self->field_0x178)) {
            UnkObj_7101129240* entry = fn_7101129b08(reinterpret_cast<UnkObj_7101129240*>(target), false);
            Append(out, reinterpret_cast<u64>(entry));
            if (!self->vf_0x168())
                return;
            ++spawned;
            more = self->field_0x180 <= 1.1920929e-7f;
            if (!(more | !flag))
                more = spawned < self->field_0x188;
        }
        index = (index + 1) % n;
        done = index == start || !more;
    } while (!done);
}
