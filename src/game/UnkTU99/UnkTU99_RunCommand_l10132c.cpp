// Unit 99 (base::snd::CSoundSystemATK): runs one command of the sound system's queue on the sound thread, from
// its number and its payload: most look a sound up by its id and pass the payload's values to its setter, the
// others change the system itself.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNoArg.h"
#include "base/global/CRntDictionary.h"
#include "game/UnkTU2772.h"
#include "game/UnkTU99.h"
#include "game/UnkVec_710048a194.h"
#include "types.h"

struct UnkSndSys_b0185;
struct UnkSndLevel_b0185;
struct UnkKeyUseSystem_l103210;
struct UnkKeyUser_l103210;
struct UnkSoundEntry_b53;
struct UnkPlaySys_l1024cc;
struct UnkPlayParams_l1024cc;
struct UnkSoundControl98;
struct UnkSoundControl_b0242;
struct UnkSoundSystemIds_b52;
struct UnkSoundLevel_b52;
struct UnkSndSys_l102a40;
struct UnkSndStartRequest_l102a40;
struct UnkTracksRequest_l102d50;
struct UnkTunable_l0f4c10;
struct UnkSoundControl99;
struct UnkAtkFade99;
struct UnkAtkSound99;
struct UnkOwner_b0184;
struct UnkSystem_l1004ec;
struct UnkTunableFlags_b0184;

void fn_7100101e78(UnkSndSys_b0185* self, const u32* id);
void fn_7100101fb0(UnkSndSys_b0185* self, const u32* id);
void fn_71001021d4(UnkSndSys_b0185* self, const u32* id);
void fn_7100102310(UnkSndSys_b0185* self, const u32* id);
void fn_7100103210(UnkKeyUseSystem_l103210* self, UnkKeyUser_l103210* user);
void fn_71001033d4(u8* self, UnkSoundEntry_b53* entry, bool force);
void fn_71001024cc(UnkPlaySys_l1024cc* self, const UnkPlayParams_l1024cc* params);
void fn_71000f3bcc(UnkSoundControl98* self, f32 value);
void fn_71000f3c6c(UnkSoundControl98* self);
void fn_71000f3e30(UnkSoundControl98* self, bool on, f32 time);
void fn_71000f3c7c(UnkSoundControl98* self, const f32* position);
void fn_71000f3ce4(UnkSoundControl98* self, const f32* position);
void fn_71000f3d4c(UnkSoundControl98* self, f32 value);
void fn_71000f3d7c(UnkSoundControl98* self, f32 value);
void fn_71000f3db8(UnkSoundControl98* self, f32 value);
void fn_71000f413c(UnkSoundControl_b0242* self, bool enable, f32 value, f32 time);
void fn_7100102918(UnkSoundSystemIds_b52* self, const UnkSoundLevel_b52* params);
void fn_7100102a40(UnkSndSys_l102a40* self, const UnkSndStartRequest_l102a40* request);
void fn_7100102d50(UnkSndSys_l102a40* self, const UnkTracksRequest_l102d50* request);
void fn_71000f4dc0(char* p0, f32 f0);
void fn_71000f4c10(UnkTunable_l0f4c10* self);
void fn_71000f4d30(UnkSoundControl99* self, bool on, f32 time);
void fn_71000f4cec(UnkAtkFade99* self, bool muted, f32 duration);
void fn_71000f4c9c(UnkAtkSound99* self, f32 volume);
void fn_71000f4cc4(UnkAtkSound99* self, f32 value);
void fn_71000f4d98(UnkAtkSound99* self, f32 value);
void fn_71000f5260(UnkOwner_b0184* self, f32 value, bool enable, f32 time);
void fn_71001030d8(UnkSndSys_b0185* self, const UnkSndLevel_b0185* params);
bool fn_7100100e74(void* self, void* object);
bool fn_71001010e8(void* self, void* object);
void fn_71001004ec(UnkSystem_l1004ec* self, u32 kind);
void fn_71000fb9f4(UnkTunableFlags_b0184* self, u32 kind);
void fn_7100100628(void* self, u32 id, u32 kind, f32 a, f32 b);
void fn_7100100734(void* self, u32 id, u32 kind);
void fn_7101209cd0(void* effect, f32 value);

// A sound of the first map, and one of the second.
struct UnkSoundA_l10132c {
    u8 pad_0x0[0x79];
    bool released;
};
struct UnkSoundB_l10132c {
    u8 pad_0x0[0x16f];
    bool released;
};

template <class K, class V>
using UnkSndMap_l10132c = base::global::CRntDictionary<K, V>;

struct UnkSndSys_l10132c {
    u8 pad_0x0[0x341];
    bool field_0x341;
    u8 pad_0x342;
    bool field_0x343;
    u8 pad_0x344;
    bool field_0x345;
    u8 pad_0x346[0x370 - 0x346];
    u32 effect_kind;  // 0x370
    f32 effect_time;  // 0x374
    u8 pad_0x378[0x400788 - 0x378];
    UnkSndMap_l10132c<u32, UnkSoundA_l10132c*> sounds_a;  // 0x400788
    UnkSndMap_l10132c<u32, UnkSoundB_l10132c*> sounds_b;  // 0x4007d0
    u8 pad_0x400818[0x400868 - 0x400818];
    UnkSndMap_l10132c<u64, void*>* records;  // 0x400868
    u8 pad_0x400870[8];
    UnkSndMap_l10132c<u64, void*>* users;  // 0x400878
};
static_assert(__builtin_offsetof(UnkSndSys_l10132c, sounds_b) == 0x4007d0, "layout");
static_assert(__builtin_offsetof(UnkSndSys_l10132c, users) == 0x400878, "layout");

// The commands' payloads.
struct UnkSndValue_l10132c {
    u32 id;
    f32 value;
};
struct __attribute__((packed, aligned(4))) UnkSndPosition_l10132c {
    u32 id;
    u64 xy;
    u32 z;
};
struct UnkSndSwitch_l10132c {
    u32 id;
    u32 on;
    f32 value;
    f32 time;
};
struct UnkSndUse_l10132c {
    u64 key;
    u32 force;
};
struct UnkSndEffect_l10132c {
    u32 id;
    u32 kind;
    f32 a;
    f32 b;
};

// The bucket of `key` (its low 32 bits modulo the bucket count); null while the map is unused.
template <class K, class V>
static inline typename base::global::CRntDictionary<K, V>::TNode** BucketOf(base::global::CRntDictionary<K, V>& map,
                                                                            K key) {
    if (!map.buckets.count)
        return nullptr;
    return static_cast<u32>(key) % map.buckets.capacity + map.buckets.data;
}

template <class K, class V>
static inline typename base::global::CRntDictionary<K, V>::TNode* Find(base::global::CRntDictionary<K, V>& map, K key) {
    typename base::global::CRntDictionary<K, V>::TNode** bucket = BucketOf(map, key);
    if (!bucket)
        return nullptr;
    typename base::global::CRntDictionary<K, V>::TNode* node = *bucket;
    for (; node; node = node->bucket_next) {
        if (node->key == key)
            break;
    }
    return node;
}

// The value of a key known to be in the map.
template <class K, class V>
static inline V At(base::global::CRntDictionary<K, V>& map, K key) {
    typename base::global::CRntDictionary<K, V>::TNode* node = *BucketOf(map, key);
    while (node->key != key)
        node = node->bucket_next;
    return node->value;
}

// The sound with the id at the start of `data`, or null when there is none or it is released.
template <class Sound>
static inline Sound* FindSound(base::global::CRntDictionary<u32, Sound*>& sounds, const void* data) {
    auto* node = Find(sounds, *static_cast<const u32*>(data));
    if (!node)
        return nullptr;
    Sound* sound = node->value;
    if (!sound || sound->released)
        return nullptr;
    return sound;
}

template <class T>
static inline T* As(void* object) { return reinterpret_cast<T*>(object); }
template <class T>
static inline const T* Payload(const void* data) { return static_cast<const T*>(data); }

// Copies the payload's position (three floats, copied as words).
static inline void CopyPosition(UnkVec_710048a194* position, const UnkSndPosition_l10132c* payload) {
    u64 xy = payload->xy;
    u32 z = payload->z;
    position->xy = xy;
    position->z = z;
}

static inline f32 Positive(f32 value) { return !(value < 0.0f) ? value : 0.0f; }

void fn_710010132c(base::snd::UnkSoundSystemATK* system, s32 command, UnkNoArg, const void* data) {
    auto* self = reinterpret_cast<UnkSndSys_l10132c*>(system);
    if (!data)
        return;
    switch (command) {
    case 0x0:
        fn_7100101e78(As<UnkSndSys_b0185>(self), Payload<u32>(data));
        break;
    case 0x1:
        fn_7100101fb0(As<UnkSndSys_b0185>(self), Payload<u32>(data));
        break;
    case 0x2:
        fn_71001021d4(As<UnkSndSys_b0185>(self), Payload<u32>(data));
        break;
    case 0x3:
        fn_7100102310(As<UnkSndSys_b0185>(self), Payload<u32>(data));
        break;
    case 0x4:
        if (auto* node = Find(*self->users, *Payload<u64>(data)))
            fn_7100103210(As<UnkKeyUseSystem_l103210>(self), static_cast<UnkKeyUser_l103210*>(node->value));
        break;
    case 0x5: {
        u64 key = *Payload<u64>(data);
        if (Find(*self->users, key)) {
            if (void* entry = At(*self->users, key))
                fn_71001033d4(As<u8>(self), static_cast<UnkSoundEntry_b53*>(entry),
                              Payload<UnkSndUse_l10132c>(data)->force != 0);
        }
        break;
    }
    case 0x6:
        fn_71001024cc(As<UnkPlaySys_l1024cc>(self), Payload<UnkPlayParams_l1024cc>(data));
        break;
    case 0x7:
        if (auto* sound = FindSound(self->sounds_a, data))
            fn_71000f3bcc(As<UnkSoundControl98>(sound), Payload<UnkSndValue_l10132c>(data)->value);
        break;
    case 0x8:
        if (auto* sound = FindSound(self->sounds_a, data))
            fn_71000f3c6c(As<UnkSoundControl98>(sound));
        break;
    case 0x9:
        if (auto* sound = FindSound(self->sounds_a, data))
            fn_71000f3e30(As<UnkSoundControl98>(sound), Payload<UnkSndSwitch_l10132c>(data)->on != 0,
                          Payload<UnkSndSwitch_l10132c>(data)->value);
        break;
    case 0xa:
        if (auto* sound = FindSound(self->sounds_a, data))
            fn_71000f3e30(As<UnkSoundControl98>(sound), Payload<UnkSndSwitch_l10132c>(data)->on != 0,
                          Payload<UnkSndSwitch_l10132c>(data)->value);
        break;
    case 0xb:
        if (auto* sound = FindSound(self->sounds_a, data)) {
            UnkVec_710048a194 position;
            CopyPosition(&position, Payload<UnkSndPosition_l10132c>(data));
            fn_71000f3c7c(As<UnkSoundControl98>(sound), reinterpret_cast<const f32*>(&position));
        }
        break;
    case 0xc:
        if (auto* sound = FindSound(self->sounds_a, data)) {
            UnkVec_710048a194 position;
            CopyPosition(&position, Payload<UnkSndPosition_l10132c>(data));
            fn_71000f3ce4(As<UnkSoundControl98>(sound), reinterpret_cast<const f32*>(&position));
        }
        break;
    case 0xd:
        if (auto* sound = FindSound(self->sounds_a, data))
            fn_71000f3d4c(As<UnkSoundControl98>(sound), Payload<UnkSndValue_l10132c>(data)->value);
        break;
    case 0xe:
        if (auto* sound = FindSound(self->sounds_a, data))
            fn_71000f3d7c(As<UnkSoundControl98>(sound), Payload<UnkSndValue_l10132c>(data)->value);
        break;
    case 0xf:
        if (auto* sound = FindSound(self->sounds_a, data))
            fn_71000f3db8(As<UnkSoundControl98>(sound), Payload<UnkSndValue_l10132c>(data)->value);
        break;
    case 0x10:
        if (auto* sound = FindSound(self->sounds_a, data))
            fn_71000f413c(As<UnkSoundControl_b0242>(sound), Payload<UnkSndSwitch_l10132c>(data)->on != 0,
                          Payload<UnkSndSwitch_l10132c>(data)->value, Payload<UnkSndSwitch_l10132c>(data)->time);
        break;
    case 0x11:
        fn_7100102918(As<UnkSoundSystemIds_b52>(self), Payload<UnkSoundLevel_b52>(data));
        break;
    case 0x12:
        fn_7100102a40(As<UnkSndSys_l102a40>(self), Payload<UnkSndStartRequest_l102a40>(data));
        break;
    case 0x13:
        fn_7100102d50(As<UnkSndSys_l102a40>(self), Payload<UnkTracksRequest_l102d50>(data));
        break;
    case 0x14:
        if (auto* sound = FindSound(self->sounds_b, data))
            fn_71000f4dc0(As<char>(sound), Payload<UnkSndValue_l10132c>(data)->value);
        break;
    case 0x15:
        if (auto* sound = FindSound(self->sounds_b, data))
            fn_71000f4c10(As<UnkTunable_l0f4c10>(sound));
        break;
    case 0x16:
        if (auto* sound = FindSound(self->sounds_b, data))
            fn_71000f4d30(As<UnkSoundControl99>(sound), Payload<UnkSndSwitch_l10132c>(data)->on != 0,
                          Payload<UnkSndSwitch_l10132c>(data)->value);
        break;
    case 0x17:
        if (auto* sound = FindSound(self->sounds_b, data))
            fn_71000f4cec(As<UnkAtkFade99>(sound), Payload<UnkSndSwitch_l10132c>(data)->on != 0,
                          Payload<UnkSndSwitch_l10132c>(data)->value);
        break;
    case 0x18:
        if (auto* sound = FindSound(self->sounds_b, data))
            fn_71000f4c9c(As<UnkAtkSound99>(sound), Payload<UnkSndValue_l10132c>(data)->value);
        break;
    case 0x19:
        if (auto* sound = FindSound(self->sounds_b, data))
            fn_71000f4cc4(As<UnkAtkSound99>(sound), Payload<UnkSndValue_l10132c>(data)->value);
        break;
    case 0x1a:
        if (auto* sound = FindSound(self->sounds_b, data))
            fn_71000f4d98(As<UnkAtkSound99>(sound), Payload<UnkSndValue_l10132c>(data)->value);
        break;
    case 0x1b:
        if (auto* sound = FindSound(self->sounds_b, data))
            fn_71000f5260(As<UnkOwner_b0184>(sound), Payload<UnkSndSwitch_l10132c>(data)->value,
                          Payload<UnkSndSwitch_l10132c>(data)->on != 0, Payload<UnkSndSwitch_l10132c>(data)->time);
        break;
    case 0x1c:
        fn_71001030d8(As<UnkSndSys_b0185>(self), Payload<UnkSndLevel_b0185>(data));
        break;
    case 0x1d: {
        u64 key = *Payload<u64>(data);
        if (Find(*self->records, key)) {
            if (void* record = At(*self->records, key))
                fn_7100100e74(self, record);
        }
        break;
    }
    case 0x1e: {
        u64 key = *Payload<u64>(data);
        if (Find(*self->records, key)) {
            if (void* record = At(*self->records, key))
                fn_71001010e8(self, record);
        }
        break;
    }
    case 0x1f:
        fn_71001004ec(As<UnkSystem_l1004ec>(self), *Payload<u32>(data));
        break;
    case 0x20: {
        u32 kind = Payload<UnkSndValue_l10132c>(data)->id;
        self->effect_kind = kind;
        f32 time = Payload<UnkSndValue_l10132c>(data)->value;
        if (time > 0.0f)
            self->effect_time = time;
        else
            fn_71000fb9f4(As<UnkTunableFlags_b0184>(self), kind);
        break;
    }
    case 0x21: {
        const UnkSndEffect_l10132c* effect = Payload<UnkSndEffect_l10132c>(data);
        fn_7100100628(self, effect->id, effect->kind, effect->a, effect->b);
        break;
    }
    case 0x22: {
        const UnkSndEffect_l10132c* effect = Payload<UnkSndEffect_l10132c>(data);
        fn_7100100734(self, effect->id, effect->kind);
        break;
    }
    case 0x23: {
        const UnkSndValue_l10132c* value = Payload<UnkSndValue_l10132c>(data);
        fn_7101209cd0(fn_710120806c(g_unk_7108b6b600, value->id), Positive(value->value));
        break;
    }
    case 0x24:
        self->field_0x341 = *Payload<u32>(data) != 0;
        break;
    case 0x25:
        self->field_0x343 = *Payload<u32>(data) != 0;
        break;
    case 0x26:
        self->field_0x345 = *Payload<u32>(data) != 0;
        break;
    }
}
