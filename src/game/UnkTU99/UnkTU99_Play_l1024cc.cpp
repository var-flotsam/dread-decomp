// Unit 99 of tools/tu_map.py (base::snd::CSoundSystemATK's range): starts (or restarts) the sound of an id
// from a key's record, and releases it again if it cannot be started.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <nn/os.h>

#include "base/global/CRntDictionary.h"
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/snd/UnkSoundSystemATK.h"
#include "game/UnkTU98.h"
#include "game/UnkTU99.h"
#include "types.h"

struct UnkSoundControl98;
struct UnkSoundStart98;

u64 fn_71001034fc(char* p0);
void fn_71000f37e8(UnkSoundStart98* self, void* target, void* sound, u32 id, u64 key);
void fn_71000f3db8(UnkSoundControl98* self, f32 value);
void fn_71000f3d7c(UnkSoundControl98* self, f32 value);
void fn_71000f3df4(UnkSoundControl98* self, bool first);
void fn_71000f3c7c(UnkSoundControl98* self, const f32* position);
bool fn_71000f3ec8(UnkSoundControl98* self, u32 a, bool b, f32 c, f32 d);


template <class K>
using UnkPlayMap_l1024cc = base::global::CRntDictionary<K, void*>;
template <class K>
using UnkPlayNode_l1024cc = typename base::global::CRntDictionary<K, void*>::TNode;

struct UnkPlaySys_l1024cc {
    u8 pad_0x0[0x400788];
    UnkPlayMap_l1024cc<u32> sounds;  // 0x400788
    u8 pad_0x4007d0[0x400818 - 0x4007d0];
    base::global::CRntVector<u64> uncounted;  // 0x400818: the keys that do not count their users
    u8 pad_0x400840[0x400868 - 0x400840];
    UnkPlayMap_l1024cc<u64>* map_c;  // 0x400868
    u8 pad_0x400870[8];
    UnkPlayMap_l1024cc<u64>* map_d;  // 0x400878
};
static_assert(__builtin_offsetof(UnkPlaySys_l1024cc, uncounted) == 0x400818, "layout");
static_assert(__builtin_offsetof(UnkPlaySys_l1024cc, map_c) == 0x400868, "layout");
static_assert(__builtin_offsetof(UnkPlaySys_l1024cc, map_d) == 0x400878, "layout");
struct UnkKeyUseSystem_l103210;
struct UnkKeyUser_l103210;
void fn_7100103210(UnkKeyUseSystem_l103210* self, UnkKeyUser_l103210* user);

struct UnkPlayParams_l1024cc {
    u32 id;
    u64 key;          // 0x8
    u32 field_0x10;
    u32 positioned;   // 0x14
    base::math::CVector3D position;  // 0x18
    f32 field_0x24;
    u8 pad_0x28[8];
    f32 field_0x30;
    f32 field_0x34;
    f32 field_0x38;
    u8 pad_0x3c[0xc];
    s32 field_0x48;
};
static_assert(__builtin_offsetof(UnkPlayParams_l1024cc, field_0x48) == 0x48, "layout");

// What a key of the map at +0x400878 stands for.
struct UnkPlayRecord_l1024cc {
    u64 field_0x0;
    u32 field_0x8;
    u8 pad_0xc[8];
    u32 users;  // 0x14
    u64 field_0x18;
};

// A started sound: its key at +0x48.
struct UnkPlaySound_l1024cc {
    u8 pad_0x0[0x48];
    u64 key;
};

template <class K>
static inline UnkPlayNode_l1024cc<K>* FindNode_l1024cc(UnkPlayMap_l1024cc<K>& map, K key) {
    if (!map.buckets.count)
        return nullptr;
    UnkPlayNode_l1024cc<K>** bucket = static_cast<u32>(key) % map.buckets.capacity + map.buckets.data;
    if (!bucket)
        return nullptr;
    UnkPlayNode_l1024cc<K>* n = *bucket;
    for (; n; n = n->bucket_next) {
        if (n->key == key)
            break;
    }
    return n;
}

// The value of a key that is in the map.
template <class K>
static inline void* At_l1024cc(UnkPlayMap_l1024cc<K>& map, K key) {
    UnkPlayNode_l1024cc<K>* n = map.buckets.data[static_cast<u32>(key) % map.buckets.capacity];
    while (n->key != key)
        n = n->bucket_next;
    return n->value;
}

template <class K>
static inline void* Value_l1024cc(UnkPlayMap_l1024cc<K>& map, K key) {
    if (!FindNode_l1024cc(map, key))
        return nullptr;
    return At_l1024cc(map, key);
}

// Tells the sound thread what happened to the sound `id`.
static inline void Notify_l1024cc(UnkPlaySys_l1024cc* self, s32 command, u32 id, u32 a, u32 b) {
    nn::os::GetCurrentThread();
    const u32 payload[3] = {id, a, b};
    CSoundSystemATK_PushCommandToSecondQueue(reinterpret_cast<base::snd::UnkSoundSystemATK*>(self), command, payload);
}

static inline void SetPosition_l1024cc(UnkSoundControl98* sound, const base::math::CVector3D& position) {
    fn_71000f3c7c(sound, &position.x);
}

// Whether `key` is in the list.
static inline bool Contains_l1024cc(const base::global::CRntVector<u64>& keys, const u64& key) {
    const u64* end = keys.end();
    const u64* found = end;
    for (u32 i = 0; i < keys.count; ++i) {
        if (keys.data[i] == key) {
            found = &keys.data[i];
            break;
        }
    }
    return found != end;
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71001024cc(UnkPlaySys_l1024cc* self, const UnkPlayParams_l1024cc* params) {
    UnkPlayNode_l1024cc<u32>* node = FindNode_l1024cc(self->sounds, params->id);
    if (!node) {
        self->sounds.Insert(params->id, nullptr);
        node = FindNode_l1024cc(self->sounds, params->id);
        if (!node)
            return;
    }
    UnkPlayRecord_l1024cc* record =
        static_cast<UnkPlayRecord_l1024cc*>(Value_l1024cc(*self->map_d, params->key));
    if (!record)
        return;
    if (node->value) {
        fn_71000f3768(static_cast<UnkSndSound_b0185*>(node->value));
    } else {
        node->value = reinterpret_cast<void*>(fn_71001034fc(reinterpret_cast<char*>(self)));
        if (!node->value)
            return;
        Notify_l1024cc(self, 0, params->id, 0, 0);
        nn::os::GetCurrentThread();
        UnkPlayMap_l1024cc<u64>& groups = *self->map_c;
        if (FindNode_l1024cc(groups, record->field_0x18) && !Contains_l1024cc(self->uncounted, record->field_0x0))
            ++static_cast<UnkPlayRecord_l1024cc*>(At_l1024cc(groups, record->field_0x18))->users;
        ++record->users;
    }
    fn_71000f37e8(static_cast<UnkSoundStart98*>(node->value), g_unk_7108b6acd0.player, g_unk_7108b6acd0.manager,
                  record->field_0x8, record->field_0x0);
    fn_71000f3db8(static_cast<UnkSoundControl98*>(node->value), params->field_0x30);
    fn_71000f3d7c(static_cast<UnkSoundControl98*>(node->value), params->field_0x34);
    if (params->positioned) {
        fn_71000f3df4(static_cast<UnkSoundControl98*>(node->value), true);
        SetPosition_l1024cc(static_cast<UnkSoundControl98*>(node->value), base::math::CVector3D(params->position));
    } else {
        fn_71000f3df4(static_cast<UnkSoundControl98*>(node->value), false);
    }
    bool started = fn_71000f3ec8(static_cast<UnkSoundControl98*>(node->value), params->field_0x10,
                                 params->field_0x48 != 0, params->field_0x38, params->field_0x24);
    if (!started) {
        fn_7100103210(reinterpret_cast<UnkKeyUseSystem_l103210*>(self),
                      reinterpret_cast<UnkKeyUser_l103210*>(record));
        started = fn_71000f3ec8(static_cast<UnkSoundControl98*>(node->value), params->field_0x10,
                                params->field_0x48 != 0, params->field_0x38, params->field_0x24);
    }
    if (started) {
        Notify_l1024cc(self, 3, params->id, record->field_0x8, 0);
    } else {
        UnkPlaySound_l1024cc* sound = static_cast<UnkPlaySound_l1024cc*>(node->value);
        nn::os::GetCurrentThread();
        if (sound) {
            UnkPlayMap_l1024cc<u64>& uses = *self->map_d;
            UnkPlayRecord_l1024cc* use = nullptr;
            if (uses.buckets.count) {
                u64 key = sound->key;
                UnkPlayNode_l1024cc<u64>** bucket =
                    static_cast<u32>(key) % uses.buckets.capacity + uses.buckets.data;
                if (bucket) {
                    for (UnkPlayNode_l1024cc<u64>* p = *bucket; p; p = p->bucket_next) {
                        if (p->key == key) {
                            use = static_cast<UnkPlayRecord_l1024cc*>(At_l1024cc(uses, key));
                            break;
                        }
                    }
                }
            }
            fn_71000f3768(reinterpret_cast<UnkSndSound_b0185*>(sound));
            nn::os::GetCurrentThread();
            if (use && use->users >= 2)
                --use->users;
        }
        Notify_l1024cc(self, 0, params->id, 0, 1);
    }
}
