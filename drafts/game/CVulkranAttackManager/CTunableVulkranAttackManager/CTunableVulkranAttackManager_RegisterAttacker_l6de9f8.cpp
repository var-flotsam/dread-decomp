// CVulkranAttackManager::CTunableVulkranAttackManager's unit (tools/tu_map.py), fn_71006de9f8: adds `attacker` to the
// attackers list (once), makes it the current attacker when there is none, the cooldown is over and no other listed
// attacker is nearer to its target, and tells whether it is the current one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkLinkedList.h"
#include "base/math/CVectorOps.h"
#include "game/UnkActor.h"
#include "game/UnkTU2523.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkHandleNode_l6de9f8 {
    WeakHandle* handle;
    UnkHandleNode_l6de9f8* next;

    explicit UnkHandleNode_l6de9f8(WeakHandle* h) : handle(nullptr) {
        AssignRef(&handle, h);
        next = nullptr;
    }
};

static inline bool SameObject(const void* a, const void* b) { return a == b; }
// Points `slot` at `p`, counting both.
static inline void Assign_l6de9f8(WeakHandle*& slot, WeakHandle* p) {
    if (!SameObject(slot, p)) {
        if (p)
            ++p->ref_count;
        if (WeakHandle* old = slot) {
            if (--old->ref_count == 0)
                old->vf_0x10();
        }
        slot = p;
    }
}

// A counted reference held while it is in use.
struct UnkHandleRef_l6de9f8 {
    WeakHandle* p;

    explicit UnkHandleRef_l6de9f8(WeakHandle* handle) : p(handle) {
        if (p)
            ++p->ref_count;
    }
    ~UnkHandleRef_l6de9f8() {
        if (p) {
            if (--p->ref_count == 0)
                p->vf_0x10();
        }
    }
};

inline UnkWeakTarget* TargetOf(WeakHandle* handle) {
    return handle ? handle->target : nullptr;
}

// A singly linked list of weak handles whose nodes come from its allocator.
struct UnkHandleList_l6de9f8 {
    void* vtable;
    base::UnkLinkedList<UnkHandleNode_l6de9f8> list;  // 0x8

    s32 IndexOf(UnkHandleRef_l6de9f8 handle) const {
        s32 index = 0;
        UnkHandleNode_l6de9f8* node = list.head;
        while (node && TargetOf(node->handle) != TargetOf(handle.p)) {
            node = node->next;
            ++index;
        }
        return node ? index : -1;
    }

    bool Contains(const UnkHandleRef_l6de9f8& handle) const { return IndexOf(handle) >= 0; }

    void AddOnce(UnkActor* attacker) {
        if (IndexOf(UnkHandleRef_l6de9f8(fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(attacker)))) < 0)
            PushBack(UnkHandleRef_l6de9f8(fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(attacker))));
    }

    void PushBack(const UnkHandleRef_l6de9f8& handle) {
        void* mem = list.allocator->Allocate(sizeof(UnkHandleNode_l6de9f8), 8, list.flags);
        if (mem)
            list.PushBack(new (mem) UnkHandleNode_l6de9f8(handle.p));
    }
};
static_assert(sizeof(UnkHandleList_l6de9f8) == 0x30, "layout");

struct UnkVulkranAttackers_l6de9f8 {
    u8 pad_0x0[0x8];
    WeakHandle* current;              // 0x8
    f32 cooldown;                     // 0x10
    u8 pad_0x14[4];
    UnkHandleList_l6de9f8 attackers;  // 0x18
    void SetCurrent(UnkActor* actor) { Assign_l6de9f8(current, fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(actor))); }
};

inline UnkWeakTarget* AsTarget(UnkActor* actor) {
    return reinterpret_cast<UnkWeakTarget*>(actor);
}

inline base::math::CVector3D Position(const UnkActor* actor) {
    return base::math::CVector3D{actor->field_0x44, actor->field_0x54, actor->field_0x64};
}

inline f32 LengthTo(const UnkActor* a, const base::math::CVector3D& goal) {
    const base::math::CVector3D d = Position(a) - goal;
    return d.x * d.x + d.y * d.y + d.z * d.z;
}

// Whether no other listed attacker is nearer to `victim` than `attacker` is.
inline bool IsNearest(const UnkHandleList_l6de9f8& attackers, UnkActor* attacker, const UnkActor* victim) {
    const base::math::CVector3D goal = Position(victim);
    const base::math::CVector3D away = Position(attacker) - goal;
    const f32 own = away.x * away.x + away.y * away.y + away.z * away.z;
    for (UnkHandleNode_l6de9f8* node = attackers.list.head; node; node = node->next) {
        UnkActor* other = reinterpret_cast<UnkActor*>(TargetOf(node->handle));
        if (!other || other == attacker)
            continue;
        if (LengthTo(other, goal) < own)
            return false;
    }
    return true;
}

bool fn_71006de9f8(UnkVulkranAttackers_l6de9f8* self, UnkActor* attacker) {
    if (!attacker)
        return false;

    const s32 index = self->attackers.IndexOf(UnkHandleRef_l6de9f8(fn_7100d78378(AsTarget(attacker))));
    if (index < 0)
        self->attackers.PushBack(UnkHandleRef_l6de9f8(fn_7100d78378(AsTarget(attacker))));

    if (!TargetOf(self->current) && self->cooldown <= 0.001f && fn_7100d7c990(attacker)) {
        if (IsNearest(self->attackers, attacker, fn_7100d7c990(attacker)))
            Assign_l6de9f8(self->current, fn_7100d78378(AsTarget(attacker)));
    }

    WeakHandle* current = self->current;
    if (!current)
        return false;
    const bool set = current->target != nullptr;
    const bool same = current->target == AsTarget(attacker);
    return same & set;
}
