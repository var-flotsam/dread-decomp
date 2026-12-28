// CBillboardComponent's unit (tools/tu_map.py unit 1152): starts the billboard's groups over. After the
// base reset, every group and both of the billboard's entries are cleared and the owner leaves the scene's
// list of billboard owners; then each group gets its slot and a random transition, and the members of the
// first entry are dealt out to the groups, a random number to each, with a random effect and transition.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdlib.h>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/StringPool.h"
#include "game/CDizzeanSwarmControllerComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU1159.h"
#include "game/UnkTU1160.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2560.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;

struct UnkTransition;
struct UnkTransitionTarget;
struct UnkRecord_A5_b65;
struct UnkTU1161Holder;
struct UnkUnit2560;
struct UnkBillboardCallbacks_b54;
struct UnkBillboard_l728df0;
void* fn_7100e1cbdc(void* self_, u64* outer, void* inner_);
void fn_7100745bdc(UnkTU1161Holder* self);
void fn_7100745bc4(UnkRecord_A5_b65* self, u32 id, void* a, void* b, void* c);
void fn_7100e1bc3c(UnkUnit2560* self);
bool fn_710072b554(UnkBillboardCallbacks_b54* self, void* a, void* b);
bool fn_710072b56c(UnkBillboardCallbacks_b54* self, void* a, void* b);
void fn_7100728df0(UnkBillboard_l728df0* self);

// A fixed-capacity list of owners (the count, then the items).
struct UnkOwnerList_l727688 {
    u32 count;
    u8 storage[32 * sizeof(void*)];

    void** items() { return reinterpret_cast<void**>(&storage); }

    // Grows or shrinks to `n` items, the new ones null.
    void Resize(u32 n) {
        u32 old = count;
        if (old < n) {
            u32 used = old * sizeof(void*);  // bytes
            __builtin_memset(storage + used, 0, (u64)(n - old) * sizeof(void*));
        } else if (old == n) {
            return;
        }
        count = n;
    }

    void** begin() { return items(); }
    void** end() { return items() + count; }

    void** Find(void* item) {
        void** it = begin();
        for (void** last = end(); it != last; ++it)
            if (*it == item)
                break;
        return it;
    }

    // Removes the item at `it`, moving the ones after it down (copied bitwise, as the engine's
    // arrays copy their elements).
    void Erase(void** it) {
        for (void** next = it + 1; next != end(); ++next)
            __builtin_memcpy(next - 1, next, sizeof(void*));
        Resize(count - 1);
    }

    void Remove(void* item) {
        void** it = Find(item);
        if (it != end())
            Erase(it);
    }
};

struct UnkScene_l727688 {
    u8 pad_0x0[0x2b0];
    struct UnkBillboardOwners_l727688* field_0x2b0;
};

struct UnkBillboardOwners_l727688 {
    u8 pad_0x0[0x848];
    UnkOwnerList_l727688 list;
};

struct UnkBillboardActor_l727688 {
    u8 pad_0x0[0x2a0];
    void* field_0x2a0;
};

struct UnkEffectList_l727688 {
    u8 pad_0x0[8];
    u32 count;
};

struct UnkTransitionList_l727688 {
    u8 pad_0x0[0x18];
    u32 count;
};

struct UnkBillboardOffset_l727688 {
    f32 x = 0.0f, y = 0.0f, z = 0.0f;
};

struct UnkBillboardGroup_l727688;

// One member of a group (UnkUnit2560Element, 0x190 bytes).
struct UnkBillboardMember_l727688 {
    u8 pad_0x0[0x8];
    UnkBillboardActor_l727688* owner;  // 0x8
    UnkBillboardGroup_l727688* group;  // 0x10
    u8 pad_0x18[8];
    u32 index;    // 0x20
    bool active;  // 0x24
    u8 pad_0x25[7];
    UnkBillboardOffset_l727688 offset;  // 0x2c
    u8 pad_0x38[0x18];
    UnkEffectList_l727688* effect;  // 0x50
    u8 pad_0x58[0x20];
    u8 transition[0x10];  // 0x78
    UnkTransitionList_l727688* transitions;  // 0x88
    f32 field_0x90;
    u8 pad_0x94[0xfc];
};
static_assert(sizeof(UnkBillboardMember_l727688) == 0x190, "layout");

struct UnkBillboardGroup_l727688 {
    u8 pad_0x0[0x24];
    bool active;  // 0x24
    u8 pad_0x25[0xb];
    UnkBillboardOffset_l727688 offset;  // 0x30
    u8 pad_0x3c[0x7c];
    CRntVector<UnkBillboardMember_l727688*> members;  // 0xb8
    u8 pad_0xe0[8];
    u8 transition[0x10];  // 0xe8
    UnkTransitionList_l727688* transitions;  // 0xf8
    f32 field_0x100;
    u8 pad_0x104[0x44];
};
static_assert(sizeof(UnkBillboardGroup_l727688) == 0x148, "layout");

struct UnkBillboardNamed_l727688 {
    u8 pad_0x0[0x30];
    u64 key;  // 0x30
};

// The billboard's character class: the names of its effect and transitions.
struct UnkBillboardCharClass_l727688 {
    u8 pad_0x0[0xa8];
    CStrId effect;            // 0xa8
    CStrId transition;        // 0xb0
    u8 pad_0xb8[8];
    CStrId group_transition;  // 0xc0
    f32 field_0xc8;
    u8 pad_0xcc[4];
    UnkBillboardNamed_l727688* effects;      // 0xd0
    UnkBillboardNamed_l727688* transitions;  // 0xd8
};

using UnkBillboardCallback_l727688 = bool (*)(UnkBillboardCallbacks_b54* self, void* a, void* b);

struct UnkBillboardEntry_l727688 {
    u32 field_0x0;
    u32 count;                            // 0x4
    UnkBillboardMember_l727688* members;  // 0x8
    u8 pad_0x10[0x20];
    void* context_a;                         // 0x30
    UnkBillboardCallback_l727688 callback_a;  // 0x38
    void* context_b;                         // 0x40
    UnkBillboardCallback_l727688 callback_b;  // 0x48
};

struct UnkBillboard_l727688 {
    u8 pad_0x0[0x30];
    UnkBillboardActor_l727688* owner;  // 0x30
    u8 pad_0x38[8];
    UnkBillboardCharClass_l727688* char_class;  // 0x40
    u32 id[2];                                  // 0x48
    UnkBillboardGroup_l727688* groups;          // 0x50
    u8 pad_0x58[0x50];
    s32 field_0xa8;
    u8 pad_0xac[0x64];
    s32 group_count;  // 0x110
    s32 max_members;  // 0x114
    s32 min_members;  // 0x118

};
static_assert(__builtin_offsetof(UnkBillboard_l727688, min_members) == 0x118, "layout");

static inline void* BillboardManager_l727688() {
    void* manager = g_unk_71726da048;
    if (!manager) {
        manager = AllocateObject(0xe0, 0x3f);
        fn_7100e1bca4(manager);
        g_unk_71726da048 = manager;
    }
    return manager;
}

static inline UnkUnit2560* ResetEntry_l727688(const u32& id) {
    auto* entry = reinterpret_cast<UnkUnit2560*>(fn_7100e1caf0(BillboardManager_l727688(), id));
    if (entry)
        fn_7100e1bc3c(entry);
    return entry;
}

static inline u32 RandomBelow_l727688(u32 count) {
    return count ? (rand() & 0x7fff) % count : 0;
}

// A random number from `min` up to `end`, not included.
static inline s32 RandomBetween_l727688(s32 min, s32 end) {
    return end != min ? (rand() & 0x7fff) % (end - min) + min : min;
}

// Starts a random transition of the named list on `target`, a group or a member; none for the empty name.
template <class T>
static inline void StartTransition_l727688(UnkBillboard_l727688* self, CStrId UnkBillboardCharClass_l727688::*name, T* target) {
    if ((self->char_class->*name).data == &g_string_pool->empty)
        return;
    void* manager = BillboardManager_l727688();
    u64 outer = self->char_class->transitions->key;
    u64 inner = (self->char_class->*name).data->string.key;
    auto* found = static_cast<UnkTransitionList_l727688*>(fn_7100e1cbdc(manager, &outer, &inner));
    if (!found)
        return;
    target->transitions = found;
    const u32 frames = RandomBelow_l727688(found->count);
    fn_7100745994(reinterpret_cast<UnkTransition*>(target->transition), reinterpret_cast<UnkTransitionTarget*>(found),
                  frames, 0, -1.0f);
}

// Starts a random effect of the named list on a member; none for the empty name.
static inline void StartEffect_l727688(UnkBillboard_l727688* self, CStrId UnkBillboardCharClass_l727688::*name, UnkBillboardMember_l727688* member) {
    if ((self->char_class->*name).data == &g_string_pool->empty)
        return;
    void* manager = BillboardManager_l727688();
    UnkEffectList_l727688* found;
    {
        u64 outer = self->char_class->effects->key;
        u64 inner = (self->char_class->*name).data->string.key;
        found = static_cast<UnkEffectList_l727688*>(fn_7100e1cb50(manager, &outer, &inner));
    }
    if (!found)
        return;
    member->effect = found;
    fn_7100745440(reinterpret_cast<UnkUnit2560Element*>(member), found, RandomBelow_l727688(found->count));
}

// CLEANUP(steering): fixed-store: the owner list's items are copied and zeroed as raw bytes
void fn_7100727688(UnkBillboard_l727688* self) {
    fn_7100728df0(reinterpret_cast<UnkBillboard_l728df0*>(self));
    for (s32 i = 0; i < self->group_count; ++i)
        fn_7100745bdc(reinterpret_cast<UnkTU1161Holder*>(&self->groups[i]));
    ResetEntry_l727688(self->id[1]);
    auto* entry = reinterpret_cast<UnkBillboardEntry_l727688*>(ResetEntry_l727688(self->id[0]));
    self->field_0xa8 = -1;

    auto* scene = reinterpret_cast<UnkScene_l727688*>(fn_7100defcd4(g_unk_7101d47310));
    if (scene) {
        if (UnkBillboardOwners_l727688* owners = scene->field_0x2b0)
            owners->list.Remove(self->owner->field_0x2a0);
    }

    if (!self->groups)
        return;
    for (s32 i = 0; i < self->group_count; ++i) {
        UnkBillboardGroup_l727688* group = &self->groups[i];
        fn_7100745bc4(reinterpret_cast<UnkRecord_A5_b65*>(group), i, self->owner, self, self->char_class);
        group->active = true;
        group->offset = UnkBillboardOffset_l727688();
        group->field_0x100 = self->char_class->field_0xc8;
        StartTransition_l727688(self, &UnkBillboardCharClass_l727688::group_transition, group);
    }

    if (!entry)
        return;
    entry->context_a = self;
    entry->callback_a = fn_710072b554;
    entry->context_b = self;
    entry->callback_b = fn_710072b56c;

    s32 left = RandomBetween_l727688(self->min_members, self->max_members + 1);
    s32 index = 0;
    for (u64 i = 0; i < entry->count; ++i) {
        UnkBillboardMember_l727688* member = &entry->members[i];
        UnkBillboardGroup_l727688* group = index < self->group_count ? &self->groups[index] : nullptr;
        member->owner = self->owner;
        member->group = group;
        member->active = false;
        if (!group)
            continue;
        member->active = true;
        member->index = group->members.count;
        group->members.PushBack(member);
        if (--left == 0) {
            ++index;
            left = RandomBetween_l727688(self->min_members, self->max_members + 1);
        }
        member->offset = UnkBillboardOffset_l727688();
        StartEffect_l727688(self, &UnkBillboardCharClass_l727688::effect, member);
        member->field_0x90 = self->char_class->field_0xc8;
        StartTransition_l727688(self, &UnkBillboardCharClass_l727688::transition, member);
    }
}
