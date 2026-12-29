// Unit 2510: registers a collider group with the tracker: every actor of the group that the tracker has no
// record of is registered as fn_7100d59994 registers one, then the group itself is, among the tracker's groups.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_s7/UnkIter.h"
#include "game/CCollisionComponent.h"
#include "game/UnkHeldRef_ld59994.h"
#include "game/UnkTU2178.h"
#include "game/UnkTU2510.h"
#include "game/UnkTrackedGroup_ld59994.h"
#include "game/UnkTrackedGroups_ld59994.h"
#include "game/UnkWeakTarget_7100d59994.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

namespace base { namespace reflection { struct ReflectedObject; } }
struct UnkTracker_71008618cc;

template <class Tag>
struct UnkSlotArray {
    UnkRefPtr* data;
    u32 count;
    u32 capacity;
    u32 step;
    bool field_0x14;
    u32 flags;
    base::IAllocator* allocator;
};
struct UnkTag_71007ed25c;
struct UnkTag_7100864cec;
struct UnkTag_7100d5cb38;
struct UnkRefPtr;
void fn_71007ed25c(UnkSlotArray<UnkTag_71007ed25c>* self, u32 capacity);
void fn_7100d5cb38(UnkSlotArray<UnkTag_7100d5cb38>* self, u32 capacity);

// fn_7100864cec reserves the CRntVector of handles that linked_actors is laid out as.
static inline void ReserveLinked(UnkSlotArray<UnkTag_7100864cec>* self, u32 capacity) {
    fn_7100864cec(reinterpret_cast<base::global::CRntVector<WeakHandle*>*>(self), capacity);
}

struct UnkHandleList_c782d0;

// A fixed-capacity list of actors: the count, then the actors in place (4-byte aligned).
struct UnkActorList_ld5a304 {
    u32 count;
    u8 storage[7 * sizeof(UnkWeakTarget_7100d59994*)];

    UnkWeakTarget_7100d59994** begin() { return reinterpret_cast<UnkWeakTarget_7100d59994**>(storage); }
    // Computed on the address as an integer: the original compares the byte count, not the count, with zero
    // before the first actor.
    UnkWeakTarget_7100d59994** end() {
        return reinterpret_cast<UnkWeakTarget_7100d59994**>(reinterpret_cast<u64>(storage) +
                                                            count * sizeof(UnkWeakTarget_7100d59994*));
    }
};

// A collider group: an actor that holds others.
struct UnkActorGroup_ld5a304 : UnkWeakTarget_7100d59994 {
    u8 pad_0x64[0x124 - 0x64];
    UnkActorList_ld5a304 actors;  // 0x124
};
static_assert(__builtin_offsetof(UnkActorGroup_ld5a304, actors) == 0x124, "layout");

struct UnkTracker_ld5a304 {
    u8 pad_0x0[8];
    UnkSlotArray<UnkTag_71007ed25c> actors;        // 0x8
    UnkSlotArray<UnkTag_7100d5cb38> actor_groups;  // 0x30
    bool track_motion;                             // 0x58
    u8 pad_0x59[0x88 - 0x59];
    bool dirty;  // 0x88
    u8 pad_0x89[0x90 - 0x89];
    UnkSlotArray<UnkTag_7100864cec> linked_actors;  // 0x90
    UnkTrackedGroups_ld59994 groups;                // 0xb8

    UnkIter<WeakHandle*> begin() { return {reinterpret_cast<WeakHandle**>(actors.data)}; }
    UnkIter<WeakHandle*> end() { return {reinterpret_cast<WeakHandle**>(actors.data) + actors.count}; }
    // The record of `actor`, or end().
    UnkIter<WeakHandle*> Find(const UnkWeakTarget_7100d59994* actor) {
        for (UnkIter<WeakHandle*> it = begin(); it != end(); ++it)
            if (*it && (*it)->target == actor)
                return it;
        return end();
    }
};
static_assert(__builtin_offsetof(UnkTracker_ld5a304, linked_actors) == 0x90, "layout");
static_assert(__builtin_offsetof(UnkTracker_ld5a304, groups) == 0xb8, "layout");

// The weak handle of `target`, created on first use.
static inline WeakHandle* WeakHandleOf(UnkWeakTarget* target) {
    WeakHandle** slot = target->vf_0x28();
    if (!slot)
        return nullptr;
    WeakHandle* handle = *slot;
    if (!handle) {
        handle = static_cast<WeakHandle*>(AllocateObject(0x18, 0x3e));
        handle->ref_count = 0;
        *reinterpret_cast<void***>(handle) = &g_unk_7101a209e0[2];
        handle->target = target;
        AssignRef(slot, handle);
    }
    return handle;
}

template <class Tag, void (*Reserve)(UnkSlotArray<Tag>*, u32)>
static inline void Append(UnkSlotArray<Tag>* self, const UnkHeldRef_ld59994& value) {
    u32 n = self->count;
    u32 c = self->capacity;
    if (c <= n && self->step != 0)
        c = (n / self->step + 1) * self->step;
    if ((s32)n >= (s32)c)
        for (;;) {
        }
    Reserve(self, c);
    WeakHandle** slot = reinterpret_cast<WeakHandle**>(self->data) + self->count;
    *slot = nullptr;
    AssignRef(slot, value.handle);
    ++self->count;
}

void fn_7100d5a304(UnkTracker_71008618cc* tracker, base::reflection::ReflectedObject* object) {
    UnkTracker_ld5a304* self = reinterpret_cast<UnkTracker_ld5a304*>(tracker);
    UnkActorGroup_ld5a304* group = reinterpret_cast<UnkActorGroup_ld5a304*>(object);
    for (UnkWeakTarget_7100d59994** it = group->actors.begin(); it != group->actors.end(); ++it) {
        UnkWeakTarget_7100d59994* actor = *it;
        if (self->Find(actor) != self->end())
            continue;
        Append<UnkTag_71007ed25c, fn_71007ed25c>(&self->actors, UnkHeldRef_ld59994(WeakHandleOf(actor)));
        if (actor->field_0x28) {
            actor->Link(tracker, self->linked_actors.count);
            self->dirty = true;
            if (self->track_motion)
                fn_7100d59dd8(reinterpret_cast<UnkScenarioSub*>(self));
            else
                Append<UnkTag_7100864cec, ReserveLinked>(&self->linked_actors,
                                                         UnkHeldRef_ld59994(WeakHandleOf(actor)));
        } else {
            actor->Link(tracker, 0);
        }
    }

    Append<UnkTag_7100d5cb38, fn_7100d5cb38>(&self->actor_groups, UnkHeldRef_ld59994(WeakHandleOf(group)));
    group->Link(tracker, 0);
    for (UnkTrackedGroup_ld59994& tracked : self->groups) {
        if (group->vf_0x58() & tracked.mask) {
            UnkHandleList_c782d0* list = reinterpret_cast<UnkHandleList_c782d0*>(&tracked);
            if (!fn_7100c77e78(list, group))
                fn_7100c782d0(list, group);
        }
    }
}
