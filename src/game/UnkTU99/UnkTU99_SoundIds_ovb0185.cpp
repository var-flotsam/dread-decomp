// Unit 99 of tools/tu_map.py (base::snd::CSoundSystemATK's range): the sound system's maps of ids and
// what it does with them. fn_7100101e78 and fn_71001021d4 add an id to the map at +0x400788 and the one
// at +0x4007d0 (a node whose value is still null) and tell the sound thread through the second command
// queue (fn_71000fbaf8, command 0); fn_7100101fb0 and fn_7100102310 take an id out again (the first also
// drops its sound's use of a key, the second frees the sound from the engine heap); fn_71001030d8 sets
// a sound's volume from a level (as fn_7100102918, src/base/snd/CSoundSystemATK/UnkSoundVolumeById_b52.cpp,
// does for the first map).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>
#include <string.h>

#include <new>

#include <nn/os.h>

#include "base/UnkDefaultAllocator.h"
#include "base/global/CRntDictionary.h"
#include "base/snd/UnkSoundSystemATK.h"
#include "base/tunable/CTunable.h"
#include "game/UnkKeyUseSystem_l103210.h"
#include "game/UnkTU101.h"
#include "game/UnkTU58.h"
#include "game/UnkTU98.h"
#include "game/UnkTU99.h"
#include "game/operator_new.h"

using base::snd::UnkSoundSystemATK;

// The sound system's maps of ids to sounds (and of keys to their records).
template <class K, class V>
using UnkSndMap_b0185 = base::global::CRntDictionary<K, V>;
template <class K, class V>
using UnkSndNode_b0185 = typename base::global::CRntDictionary<K, V>::TNode;
static_assert(sizeof(UnkSndMap_b0185<u32, void*>) == 0x48, "layout");

struct UnkSndSys_b0185 : UnkKeyUseSystem_l103210 {};

static inline UnkSoundSystemATK* Atk(UnkSndSys_b0185* self) { return reinterpret_cast<UnkSoundSystemATK*>(self); }

// ---- the id maps ----

// Looks `key` up in an id map (the bucket is the key's low 32 bits modulo the bucket count).
template <class K, class V>
static inline UnkSndNode_b0185<K, V>* FindNode_b0185(UnkSndMap_b0185<K, V>& map, K key) {
    if (!map.buckets.count)
        return nullptr;
    UnkSndNode_b0185<K, V>** bucket = static_cast<u32>(key) % map.buckets.capacity + map.buckets.data;
    if (!bucket)
        return nullptr;
    UnkSndNode_b0185<K, V>* n = *bucket;
    for (; n; n = n->bucket_next) {
        if (n->key == key)
            break;
    }
    return n;
}

// Takes the node for `key` out of its bucket and the list of all nodes and frees it (the layout of
// src/base/UnkUnit122/UnkChainedMapErase_b54.cpp, on 32-bit keys).
template <class K, class V>
static inline void EraseNode_b0185(UnkSndMap_b0185<K, V>& m, const K& key) {
    typedef UnkSndNode_b0185<K, V> Node;
    Node** bucket = static_cast<u32>(key) % m.buckets.capacity + m.buckets.data;
    Node* n = *bucket;
    if (!n)
        return;
    if (n->key == key) {
        *bucket = n->bucket_next;
    } else {
        Node* before;
        do {
            before = n;
            n = n->bucket_next;
            if (!n)
                return;
        } while (n->key != key);
        before->bucket_next = n->bucket_next;
    }
    if (m.first == n)
        m.first = n->next;
    if (m.last == n)
        m.last = n->Prev();
    if (n->Prev())
        n->Prev()->Next() = n->Next();
    if (n->Next())
        n->Next()->Prev() = n->Prev();
    m.allocator->Free(n);
    --m.count;
}

// A command's payload for the second queue: an id and two words.
struct UnkSndIdPayload_b0185 {
    u32 id;
    u32 a;
    u32 b;
};

void fn_7100101e78(UnkSndSys_b0185* self, const u32* id) {
    u32 key = *id;
    if (FindNode_b0185(self->field_0x400788, key))
        return;
    nn::os::GetCurrentThread();
    UnkSndIdPayload_b0185 payload = {key, 0, 0};
    CSoundSystemATK_PushCommandToSecondQueue(Atk(self), 0, &payload);
    self->field_0x400788.Insert(*id, nullptr);
}

void fn_71001021d4(UnkSndSys_b0185* self, const u32* id) {
    u32 key = *id;
    if (FindNode_b0185(self->field_0x4007d0, key))
        return;
    nn::os::GetCurrentThread();
    UnkSndIdPayload_b0185 payload = {key, 1, 0};
    CSoundSystemATK_PushCommandToSecondQueue(Atk(self), 0, &payload);
    self->field_0x4007d0.Insert(*id, nullptr);
}

// ---- a sound's volume from a level ----

void fn_71000f5348(void* sound, f32 volume);
void fn_71000f5360(void* sound, s32 a, f32 b);

struct UnkSndLevel_b0185 {
    u32 id;
    u32 level;
};

void fn_71001030d8(UnkSndSys_b0185* self, const UnkSndLevel_b0185* params) {
    UnkSndNode_b0185<u32, void*>* node = FindNode_b0185(self->field_0x4007d0, params->id);
    u32 level = params->level;
    f32 volume;
    if (level < 80)
        volume = -0x1.ba90c0p-1f;
    else if (level >= 16000)
        volume = -0x1.9999a0p-4f;
    else
        volume = logf((f32)level) * 0x1.2776c6p-3f + -0x1.fc7f0ep-2f + -1.0f;
    if (!node->value)
        return;
    f32 clamped = volume <= -1.0f ? -1.0f : (volume >= 0.0f ? 0.0f : volume);
    fn_71000f5348(node->value, clamped);
    fn_71000f5360(node->value, -1, 0.0f);
}

// ---- removing a sound's id ----

struct UnkFreeHookHost_b0185 {
    u64 field_0x0;
    u8 sub[0x58];  // a base::UnkSubAllocator
    void (*on_free)(void* user, UnkFreeHookHost_b0185* self);
    void* user;
};

struct UnkAtkHeap;

// Takes the id out of the second map and frees its sound from the engine heap.
void fn_7100102310(UnkSndSys_b0185* self, const u32* id) {
    if (!self->field_0x4007d0.buckets.count)
        return;
    UnkSndMap_b0185<u32, void*>& m = self->field_0x4007d0;
    UnkSndNode_b0185<u32, void*>* node = FindNode_b0185(m, *id);
    if (!node)
        return;
    void* sound = node->value;
    nn::os::GetCurrentThread();
    if (sound) {
        fn_71000f4414(sound);
        UnkFreeHookHost_b0185* heap = reinterpret_cast<UnkFreeHookHost_b0185*>(&g_unk_7108b69038);
        if (heap->on_free)
            heap->on_free(heap->user, heap);
        fn_7100081420(reinterpret_cast<base::UnkSubAllocator*>(heap->sub), sound);
    }
    u32 key = *id;
    nn::os::GetCurrentThread();
    UnkSndIdPayload_b0185 payload = {key, 1, 1};
    CSoundSystemATK_PushCommandToSecondQueue(Atk(self), 0, &payload);
    EraseNode_b0185(m, *id);
}

// A sound as the removal reads it: its key at +0x48.
struct UnkSndSound_b0185 {
    u8 pad_0x0[0x48];
    u64 key;
};

// Takes the id out of the first map, dropping its sound's use of its key (the map at +0x400878).
void fn_7100101fb0(UnkSndSys_b0185* self, const u32* id) {
    if (!self->field_0x400788.buckets.count)
        return;
    UnkSndMap_b0185<u32, void*>& m = self->field_0x400788;
    UnkSndNode_b0185<u32, void*>* node = FindNode_b0185(m, *id);
    if (!node)
        return;
    UnkSndSound_b0185* sound = static_cast<UnkSndSound_b0185*>(node->value);
    nn::os::GetCurrentThread();
    if (sound) {
        auto& uses = *self->field_0x400878;
        u64 sound_key = sound->key;
        UnkKeyUser_l103210* use = nullptr;
        if (uses.buckets.count) {
            auto** bucket = static_cast<u32>(sound_key) % uses.buckets.capacity + uses.buckets.data;
            if (bucket) {
                for (auto* p = *bucket; p; p = p->bucket_next) {
                    if (p->key == sound_key) {
                        auto* q = *bucket;
                        while (q->key != sound_key)
                            q = q->bucket_next;
                        use = q->value;
                        break;
                    }
                }
            }
        }
        fn_71000f3768(sound);
        nn::os::GetCurrentThread();
        if (use && use->uses >= 2)
            --use->uses;
    }
    u32 key = *id;
    nn::os::GetCurrentThread();
    UnkSndIdPayload_b0185 payload = {key, 0, 1};
    CSoundSystemATK_PushCommandToSecondQueue(Atk(self), 0, &payload);
    EraseNode_b0185(m, *id);
}
