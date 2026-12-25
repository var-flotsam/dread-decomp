// sound::CSoundManager unit (tools/tu_map.py, unit 2646): adds a sound handle to the list kept under
// its sound's key (creating the list when the key has none), unless the list already holds a handle
// on that sound.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/snd/SoundHandle.h"
#include "game/CSwarmControllerComponent.h"
#include "game/UnkSoundHandleTable.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;
using base::snd::SoundHandle;

// The sound, as far as its key.
struct UnkKeyedSound_l0244a8 {
    u8 pad_0x0[0x88];
    CStrId key;  // 0x88
};

template <class V>
struct UnkIdMap;
struct UnkOwnedList;
void fn_710102c0e8(UnkIdMap<UnkOwnedList>* self, u32 capacity);

// From key to the list of handles: two parallel arrays sharing one count.
struct UnkSoundIndex_l0244a8 {
    CRntVector<SoundHandle>* lists;  // 0x0
    CStrId* keys;                    // 0x8
    u32 count;                       // 0x10
    u32 capacity;                    // 0x14
    u32 step;                        // 0x18

    CRntVector<SoundHandle>* End() { return &lists[count]; }
    CRntVector<SoundHandle>* Find(const CStrId& key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i].data == key.data)
                return &lists[i];
        return End();
    }
    CRntVector<SoundHandle>& operator[](const CStrId& key) {
        u64 i = 0;
        for (; i < count; ++i) {
            if (keys[i].data == key.data)
                break;
        }
        return lists[i];
    }
    void Add(const CStrId& key, CRntVector<SoundHandle>&& list) {
        if (count == capacity)
            fn_710102c0e8(reinterpret_cast<UnkIdMap<UnkOwnedList>*>(this), count + step);
        new (&keys[count]) CStrId(key);
        new (&lists[count]) CRntVector<SoundHandle>(static_cast<CRntVector<SoundHandle>&&>(list));
        ++count;
    }
};

struct UnkDropTarget;

struct UnkSoundManager_l0244a8 {
    u8 pad_0x0[0x68];
    UnkSoundIndex_l0244a8 index;  // 0x68
};

// Element `i` of a list of handles.
static inline SoundHandle& HandleAt_l0244a8(CRntVector<SoundHandle>& list, u32 i) {
    return *reinterpret_cast<SoundHandle*>(
        fn_7100748064(reinterpret_cast<CRntVector<UnkShotWeakRef>*>(&list), i));
}

// Appends a handle, growing the array by its step (the elements copied one by one).
static inline void Append_l0244a8(CRntVector<SoundHandle>* list, const SoundHandle& ref) {
    u32 n = list->count;
    u32 old_capacity = list->capacity;
    u32 new_capacity = old_capacity;
    if (old_capacity <= n && list->step != 0)
        new_capacity = (n / list->step + 1) * list->step;
    // The original hangs here when the array cannot grow.
    if ((s32)n >= (s32)new_capacity)
        for (;;) {
        }
    if (old_capacity < new_capacity) {
        SoundHandle* p = static_cast<SoundHandle*>(
            list->allocator->Allocate((u64)new_capacity * sizeof(SoundHandle), 8, list->flags));
        if (list->data) {
            SoundHandle* src = list->data;
            SoundHandle* dst = p;
            for (u32 i = 0; i < list->count; ++i, ++dst, ++src)
                *dst = *src;
            list->allocator->Free(list->data);
        }
        list->data = p;
        list->capacity = new_capacity;
        n = list->count;
    }
    list->data[n] = ref;
    ++list->count;
}

void fn_71010244a8(UnkDropTarget* target, SoundHandle handle) {
    UnkKeyedSound_l0244a8* sound = reinterpret_cast<UnkKeyedSound_l0244a8*>(Get(&handle));
    if (!sound)
        return;
    UnkSoundIndex_l0244a8& index = reinterpret_cast<UnkSoundManager_l0244a8*>(target)->index;
    if (index.Find(sound->key) == index.End())
        index.Add(sound->key, CRntVector<SoundHandle>(0xf));
    CRntVector<SoundHandle>& list = index[sound->key];
    bool present = false;
    for (s32 i = list.count; i-- > 0;) {
        SoundHandle entry = HandleAt_l0244a8(list, i);
        UnkSound* added = Get(&handle);
        bool same = Get(&entry) == added;
        present |= same;
        if (same)
            break;
    }
    if (present)
        return;
    Append_l0244a8(&list, handle);
}
