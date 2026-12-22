// sound::CSoundManager unit: removes the last weak reference to an object from the list stored under
// the object's key. Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "game/CSwarmControllerComponent.h"
#include "types.h"

// What a weak reference resolves to, as far as its key.
struct UnkRefObject_l02576c {
    u8 pad_0x0[0x88];
    u64 key;  // 0x88
};

struct UnkWeakTarget_l02576c {
    UnkRefObject_l02576c* object;  // 0x0
    u64 serial;                    // 0x8
};

// The layout of UnkShotWeakRef in src/game/CShotManager.cpp.
struct UnkShotWeakRef {
    UnkWeakTarget_l02576c* target;  // 0x0
    u64 serial;                     // 0x8

    UnkRefObject_l02576c* Get() const {
        if (target && serial != ~0ull && target->serial == serial)
            return target->object;
        return nullptr;
    }
};

struct UnkRefMap_l02576c {
    base::global::CRntVector<UnkShotWeakRef>* values;  // 0x0
    u64* keys;                                         // 0x8
    u32 count;                                         // 0x10

    base::global::CRntVector<UnkShotWeakRef>* End() { return &values[count]; }
    base::global::CRntVector<UnkShotWeakRef>* Find(UnkRefObject_l02576c* object) {
        for (u32 i = 0; i < count; ++i)
            if (keys[i] == object->key)
                return &values[i];
        return End();
    }
    bool Has(UnkRefObject_l02576c* object) { return Find(object) != End(); }
    base::global::CRntVector<UnkShotWeakRef>& At(UnkRefObject_l02576c* object) {
        u64 i = 0;
        while (i < count && keys[i] != object->key)
            ++i;
        return values[i];
    }
};

struct UnkSoundManager_l02576c {
    u8 pad_0x0[0x68];
    UnkRefMap_l02576c refs;  // 0x68
};

static inline void EraseAt(base::global::CRntVector<UnkShotWeakRef>& list, u32 index) {
    if (index < list.count) {
        for (u64 i = index; i < list.count - 1; ++i) {
            UnkShotWeakRef* at = &list.data[i];
            *at = at[1];
        }
        --list.count;
    }
}

void fn_710102576c(UnkSoundManager_l02576c* self, UnkShotWeakRef ref) {
    UnkRefObject_l02576c* object = ref.Get();
    if (!object)
        return;
    if (!self->refs.Has(object))
        return;
    base::global::CRntVector<UnkShotWeakRef>& list = self->refs.At(object);
    s32 i = list.count;
    while (i-- > 0) {
        UnkShotWeakRef* entry = fn_7100748064(&list, i);
        if (ref.Get() == entry->Get()) {
            EraseAt(list, i);
            return;
        }
    }
}
