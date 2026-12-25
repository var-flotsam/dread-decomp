// Unit 2573: whether the owner's hit list already holds a finished entry for `actor` and the collision
// record its billboard collision component gives for the object the source handle points at.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkTU2523.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkTU2573Actor {
    u8 pad_0x0[0x2a0];
    ReflectedObject* collision;  // 0x2a0
};

struct UnkTU2573Source {
    WeakHandle* handle;
};

struct UnkTU2573Entry {
    WeakHandle* actor;
    s32 part;
    s32 state;
    u64 field_0x10;

    UnkWeakTarget* Actor() const { return actor ? actor->target : nullptr; }
};

struct UnkTU2573Owner {
    u8 pad_0x0[0xf8];
    UnkTU2573Entry* hits;  // 0xf8
    u32 hit_count;         // 0x100
};

// A counted reference to an actor's weak handle.
struct UnkTU2573Ref {
    WeakHandle* handle;

    explicit UnkTU2573Ref(UnkWeakTarget* target) : handle(target ? fn_7100d78378(target) : nullptr) {
        if (handle)
            ++handle->ref_count;
    }
    ~UnkTU2573Ref() {
        if (handle) {
            if (--handle->ref_count == 0)
                handle->vf_0x10();
        }
    }
    UnkWeakTarget* Get() const { return handle ? handle->target : nullptr; }
};

static const s32 kNoPart = -0x7fffffff - 1;

static inline bool HasFinishedHit(const UnkTU2573Owner* self, const UnkTU2573Ref& ref, const s32& part) {
    for (UnkTU2573Entry* hit = self->hits; hit != self->hits + self->hit_count; ++hit) {
        UnkWeakTarget* a = hit->Actor();
        UnkWeakTarget* r = ref.Get();
        if (r != a)
            continue;
        if (part == hit->part || part == (hit->part < 0 ? -hit->part : hit->part)) {
            if (hit->state == kNoPart)
                return true;
        }
    }
    return false;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_7100ecf1ec(UnkTU2573Owner* self, UnkTU2573Actor* actor, UnkTU2573Source* source) {
    UnkTU2573Ref ref(reinterpret_cast<UnkWeakTarget*>(actor));
    s32 part = kNoPart;
    ReflectedObject* collision;
    if (actor && (collision = actor->collision) && fn_710009d50c(collision->refl_GetDynamicClass(), fn_7100723914())) {
        UnkWeakTarget* object = source->handle ? source->handle->target : nullptr;
        part = fn_710086427c(reinterpret_cast<UnkCollisionContainer*>(collision),
                             reinterpret_cast<const UnkCollisionObject*>(object));
    }
    return HasFinishedHit(self, ref, part);
}
