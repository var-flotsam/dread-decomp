// Unit 99 (CTunableSoundSystemATK): updates every sound of the id map by the frame time, collects the
// ones that are done (each sound and id once), releases them and tells the sound thread their ids.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <nn/os.h>

#include "base/global/CRntDictionary.h"
#include "base/global/CRntVector.h"
#include "base/snd/UnkSoundSystemATK.h"
#include "game/UnkTU98.h"
#include "types.h"

struct UnkSoundUpdate98;
void fn_71000f38bc(UnkSoundUpdate98* self, f32 dt, bool rising);
bool fn_71000f3ba8(char* p0);
char* fn_71000f3eb4(char* p0);

// The sound system's maps of ids to sounds (and of keys to their records).
template <class K>
using UnkSndMap_b0185 = base::global::CRntDictionary<K, void*>;
template <class K>
using UnkSndNode_b0185 = typename base::global::CRntDictionary<K, void*>::TNode;
static_assert(sizeof(UnkSndMap_b0185<u32>) == 0x48, "layout");

struct UnkSndSys_b0185 {
    u8 pad_0x0[0x400788];
    UnkSndMap_b0185<u32> sounds_a;  // 0x400788
    UnkSndMap_b0185<u32> sounds_b;  // 0x4007d0
    u8 pad_0x400818[0x400878 - 0x400818];
    UnkSndMap_b0185<u64>* map_d;  // 0x400878
};
static_assert(__builtin_offsetof(UnkSndSys_b0185, sounds_b) == 0x4007d0, "layout");
static_assert(__builtin_offsetof(UnkSndSys_b0185, map_d) == 0x400878, "layout");

// A sound as the removal reads it: its key at +0x48.
struct UnkSndSound_b0185 {
    u8 pad_0x0[0x48];
    u64 key;
};

// The record a key maps to: how many sounds use it, at +0x14.
struct UnkSndKeyUse_b0185 {
    u8 pad_0x0[0x14];
    u32 users;
};

// A sound as the update reads it: whether it is done, at +0x79.
struct UnkSoundState_lfb040 {
    u8 pad_0x0[0x79];
    bool done;
};

static inline bool IsDone(void* sound) {
    return static_cast<UnkSoundState_lfb040*>(sound)->done;
}

struct UnkIdPayload_lfb040 {
    u32 id;
    u32 a;
    u32 b;
};

template <class T>
static inline void PushUnique(base::global::CRntVector<T>& v, const T& value) {
    for (u32 i = 0; i < v.count; ++i)
        if (v.data[i] == value)
            return;
    v.PushBack(value);
}

// The finished sounds, and their ids: arrays that free their storage at exit.
struct UnkSoundVector_lfb040 : base::global::CRntVector<void*> {
    explicit UnkSoundVector_lfb040(u32 flags) : base::global::CRntVector<void*>(flags) {}
    ~UnkSoundVector_lfb040();  // fn_7100100e38
};

struct UnkIdVector_lfb040 : base::global::CRntVector<u32> {
    explicit UnkIdVector_lfb040(u32 flags) : base::global::CRntVector<u32>(flags) {}
    ~UnkIdVector_lfb040();  // fn_7100100dfc
};

// Statics of this unit that aren't reconstructed: padding that puts the two arrays at their original offsets
// from their guards.
namespace {
alignas(8) char unk_statics_0[0x18];
alignas(8) char unk_statics_1[0x20];
alignas(8) char unk_statics_2[0x20];
alignas(8) char unk_statics_3[0x20];
alignas(8) char unk_statics_4[0x20];
alignas(8) char unk_statics_5[0x20];
char unk_statics_anchor;
}  // namespace
// CLEANUP(steering): padding: the unit's unwritten 184 bytes of statics between the arrays' guards and the arrays
void refl_UnkStaticsUse_71000fb040(void** out) {
    out[0] = unk_statics_0;
    out[1] = unk_statics_1;
    out[2] = unk_statics_2;
    out[3] = unk_statics_3;
    out[4] = unk_statics_4;
    out[5] = unk_statics_5;
    out[6] = &unk_statics_anchor;
}

// CLEANUP(steering): padding: the unit's unwritten 184 bytes of statics between the arrays' guards and the arrays
void fn_71000fb040(UnkSndSys_b0185* self, f32 dt, bool flag) {
    base::snd::UnkSoundSystemATK* atk = reinterpret_cast<base::snd::UnkSoundSystemATK*>(self);
    nn::os::GetCurrentThread();
    static UnkSoundVector_lfb040 sounds(0xf);
    static UnkIdVector_lfb040 ids(0xf);
    sounds.Clear();
    ids.Clear();

    UnkSndNode_b0185<u32>* node = self->sounds_a.first;
    while (node) {
        u32 id = node->key;
        if (!node->value) {
            nn::os::GetCurrentThread();
            UnkIdPayload_lfb040 payload = {id, 0, 1};
            CSoundSystemATK_PushCommandToSecondQueue(atk, 0, &payload);
            node = node->next;
            continue;
        }
        fn_71000f38bc(static_cast<UnkSoundUpdate98*>(node->value), dt, flag);
        bool finished = IsDone(node->value) || !fn_71000f3ba8(static_cast<char*>(node->value));
        UnkSndNode_b0185<u32>* next = node->next;
        if (finished) {
            fn_71000f3eb4(static_cast<char*>(node->value));
            PushUnique(sounds, node->value);
            PushUnique(ids, id);
            node->value = nullptr;
        }
        node = next;
    }

    for (void* value : sounds) {
        UnkSndSound_b0185* sound = static_cast<UnkSndSound_b0185*>(value);
        nn::os::GetCurrentThread();
        if (sound) {
            UnkSndMap_b0185<u64>& uses = *self->map_d;
            u64 sound_key = sound->key;
            UnkSndKeyUse_b0185* use = nullptr;
            if (uses.buckets.count) {
                UnkSndNode_b0185<u64>** bucket = static_cast<u32>(sound_key) % uses.buckets.capacity + uses.buckets.data;
                if (bucket) {
                    for (UnkSndNode_b0185<u64>* p = *bucket; p; p = p->bucket_next) {
                        if (p->key == sound_key) {
                            UnkSndNode_b0185<u64>* q = *bucket;
                            while (q->key != sound_key)
                                q = q->bucket_next;
                            use = static_cast<UnkSndKeyUse_b0185*>(q->value);
                            break;
                        }
                    }
                }
            }
            fn_71000f3768(sound);
            nn::os::GetCurrentThread();
            if (use && use->users >= 2)
                --use->users;
        }
    }
    for (u32 id : ids) {
        UnkIdPayload_lfb040 payload = {id, 0, 1};
        CSoundSystemATK_PushCommandToSecondQueue(atk, 1, &payload);
    }
}
