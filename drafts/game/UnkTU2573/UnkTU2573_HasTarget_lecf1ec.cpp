// Unit 2573: whether the owner's target list already holds an unclaimed entry for an actor and the
// collision id its billboard collision component gives for a key.
// Names and layouts are placeholders.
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

struct UnkTU2573Key {
    u8 pad_0x0[0x10];
    UnkCollisionObject* field_0x10;
};

struct UnkTU2573KeyRef {
    UnkTU2573Key* key;
};

struct UnkTU2573Entry {
    WeakHandle* handle;
    s32 id;
    s32 state;
    u64 field_0x10;

    UnkWeakTarget* Target() const { return handle ? handle->target : nullptr; }
};

struct UnkTU2573Owner {
    u8 pad_0x0[0xf8];
    UnkTU2573Entry* entries;  // 0xf8
    u32 entry_count;          // 0x100
};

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

static const s32 kNoId = -0x7fffffff - 1;

bool fn_7100ecf1ec(UnkTU2573Owner* self, UnkTU2573Actor* actor, UnkTU2573KeyRef* keyRef) {
    UnkTU2573Ref ref(reinterpret_cast<UnkWeakTarget*>(actor));
    s32 id = kNoId;
    ReflectedObject* collision;
    if (actor && (collision = actor->collision) && fn_710009d50c(collision->refl_GetDynamicClass(), fn_7100723914())) {
        UnkTU2573Key* key = keyRef->key;
        id = fn_710086427c(reinterpret_cast<UnkCollisionContainer*>(collision), key ? key->field_0x10 : nullptr);
    }

    for (UnkTU2573Entry* e = self->entries; e != self->entries + self->entry_count; ++e) {
        UnkWeakTarget* a = e->Target();
        UnkWeakTarget* r = ref.Get();
        if (r != a)
            continue;
        if (id == e->id || id == (e->id < 0 ? -e->id : e->id)) {
            if (e->state == kNoId)
                return true;
        }
    }
    return false;
}
