// CAbilityMultiLockon's unit (431): releases the lock on one actor. The lock timelines are played again unless
// the missile gun still has room for another lock, the marks on the actor's object are cleared, and the pair
// is replaced by the last one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/CountedRef.h"
#include "base/UnkCountedArray.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CGunComponent.h"
#include "game/UnkActor.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU365.h"
#include "game/UnkTimelineComponent.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkMissileBaseGun_b45a2;
struct UnkMultiLockon_ovb0092;
struct UnkBillboard_l31a460;

s32 fn_710084f828(UnkMissileBaseGun_b45a2* self);
void fn_710031a13c(UnkMultiLockon_ovb0092* self, UnkActor* actor, bool flag);
void fn_7100725aa8(UnkBillboard_l31a460* self, UnkWeakTarget* target);

extern const u64 g_unk_7101648dd0[];  // The lock timelines, one per lock count.
extern const u64 g_unk_7101648e18;
extern const u64 g_unk_7101648e00;
extern const u64 g_unk_7101648e08;

// A counted reference to a weak handle.
struct UnkLockonRef_l31a29c : base::CountedRef {
    UnkLockonRef_l31a29c(const UnkLockonRef_l31a29c& other) {
        ptr = other.ptr;
        if (ptr)
            ++ptr->ref_count;
    }
    ~UnkLockonRef_l31a29c() {
        if (base::RefCounted* old = ptr) {
            if (--old->ref_count == 0)
                old->Delete();
        }
    }
    UnkWeakTarget* Get() const { return ptr ? reinterpret_cast<WeakHandle*>(ptr)->target : nullptr; }
};

// The locked object's reference and the locked part's: their assignments are out of line.
struct UnkLockonObjectRef_l31a29c : UnkLockonRef_l31a29c {
    UnkLockonObjectRef_l31a29c& operator=(const UnkLockonObjectRef_l31a29c& other) {
        fn_710031d208(this, &other);
        return *this;
    }
};
struct UnkLockonPartRef_l31a29c : UnkLockonRef_l31a29c {
    UnkLockonPartRef_l31a29c& operator=(const UnkLockonPartRef_l31a29c& other) {
        fn_71002a5d1c(reinterpret_cast<UnkAssignedSlot*>(this), reinterpret_cast<const UnkAssignedSlot*>(&other));
        return *this;
    }
};

// One lock: what is aimed at, the locks it took and the mark's actor.
struct UnkAimPair_l31a29c {
    UnkLockonObjectRef_l31a29c object;  // 0x0
    UnkLockonPartRef_l31a29c part;      // 0x8
    u32 field_0x10;
    s32 locks;        // 0x14
    UnkActor* actor;  // 0x18
    u64 field_0x20;
    bool marked;  // 0x28
};
static_assert(sizeof(UnkAimPair_l31a29c) == 0x30, "UnkAimPair_l31a29c layout");

struct UnkAimPairs_l31a29c : base::UnkCountedArray<UnkAimPair_l31a29c, 5> {
    UnkAimPair_l31a29c* begin() { return reinterpret_cast<UnkAimPair_l31a29c*>(&storage); }
    UnkAimPair_l31a29c* end() { return begin() + count; }

    // Growing starts from an empty array here: the only call passes count - 1, above count when it is 0.
    void Resize(u64 n) {
        if (n > count) {
            __builtin_memset(storage, 0, n * sizeof(UnkAimPair_l31a29c));
        } else {
            for (u64 i = n; i < count; ++i)
                begin()[i].~UnkAimPair_l31a29c();
        }
        count = n;
    }

    // Removes the actor's pair, putting the last one in its place.
    void Remove(UnkActor* actor) {
        UnkAimPair_l31a29c* last = end();
        UnkAimPair_l31a29c* it = begin();
        while (it != last && it->actor != actor)
            ++it;
        if (last - 1 != it)
            *it = last[-1];
        Resize(count - 1);
    }
};

struct UnkMultiLockon_l31a29c {
    u8 pad_0x0[0x390];
    s32 lock_count;  // 0x390
    u8 pad_0x394[0x600 - 0x394];
    UnkActor* owner;  // 0x600
    u8 pad_0x608[0x4];
    UnkAimPairs_l31a29c pairs;  // 0x60c

    // Clears the marks of the pairs aimed at an object, or of all when it is gone.
    void ClearMarks(UnkLockonRef_l31a29c object) {
        for (UnkAimPair_l31a29c& pair : pairs) {
            UnkWeakTarget* target = object.Get();
            UnkWeakTarget* aimed = pair.object.Get();
            if ((!target || aimed == target) && pair.marked) {
                pair.marked = false;
                fn_7100d7c94c(pair.actor, &g_unk_7101648e00);
                fn_7100d7c828(pair.actor, &g_unk_7101648e08, false);
            }
        }
    }
};
static_assert(__builtin_offsetof(UnkMultiLockon_l31a29c, pairs) == 0x60c, "UnkMultiLockon_l31a29c layout");

using base::reflection::ReflectedObject;

// The object as the class asked for, or null.
static inline ReflectedObject* Cast(ReflectedObject* object, const base::reflection::CClass* (*get_class)()) {
    if (object && !fn_710009d50c(object->refl_GetDynamicClass(), get_class()))
        object = nullptr;
    return object;
}

void fn_710031a460(UnkMultiLockon_ovb0092* ability, UnkActor* actor, bool flag) {
    auto* self = reinterpret_cast<UnkMultiLockon_l31a29c*>(ability);
    ReflectedObject* gun = Cast(static_cast<ReflectedObject*>(fn_710083cd30(
                                    static_cast<UnkComponent_710035131c*>(self->owner->field_0x2a8))),
                                fn_710084bb24);
    for (UnkAimPair_l31a29c& pair : self->pairs) {
        if (pair.actor != actor)
            continue;

        if (!gun || self->lock_count > 4 ||
            fn_710084f828(reinterpret_cast<UnkMissileBaseGun_b45a2*>(gun)) <= self->lock_count * 3 + 2) {
            fn_7100d7c94c(self->owner, &g_unk_7101648dd0[self->lock_count]);
            fn_7100d7c828(self->owner, &g_unk_7101648e18, false);
        }

        if (UnkActor* target = reinterpret_cast<UnkActor*>(pair.object.Get())) {
            auto* collision = reinterpret_cast<ReflectedObject*>(target->field_0x2a0);
            if (collision && fn_710009d50c(collision->refl_GetDynamicClass(), fn_7100723914()))
                fn_7100725aa8(reinterpret_cast<UnkBillboard_l31a460*>(collision), pair.part.Get());
            else
                self->ClearMarks(pair.object);
        }

        fn_710031a13c(ability, pair.actor, flag);
        self->lock_count -= pair.locks;
        self->pairs.Remove(pair.actor);
        return;
    }
}
