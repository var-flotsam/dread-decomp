// UnkTU2730 unit: sets the volume of the sound object registered under an id (audio component, positional
// sound or sound controller), keeping its earlier volumes in a list when it is first seen.
// Names and layouts are placeholders.
#include <new>

#include "base/global/CRntVector.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/snd/SoundHandle.h"
#include "game/CAudioComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkCounted_b0188 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    union {
        s32 ref_count;  // 0x8
    };
};

struct UnkRefElem_b0188 {
    UnkCounted_b0188* ref;
    u64 fields[6];

    UnkRefElem_b0188() : ref(nullptr) {}
    UnkRefElem_b0188(UnkRefElem_b0188&& o) : ref(nullptr) {
        if (UnkCounted_b0188* p = o.ref) {
            ++p->ref_count;
            if (UnkCounted_b0188* old = ref)
                if (--old->ref_count == 0)
                    old->vf_0x10();
            ref = p;
        }
        __builtin_memcpy(fields, o.fields, sizeof(fields));
    }
    ~UnkRefElem_b0188() {
        if (UnkCounted_b0188* p = ref)
            if (--p->ref_count == 0)
                p->vf_0x10();
    }
};

void fn_710119a874(base::global::CRntVector<UnkRefElem_b0188>* v, u32 n);

struct UnkPositionalSound_l14bfac {
    u8 unk_0x0[0x7c];
    f32 volume;  // 0x7c
    u8 unk_0x80[8];
    base::snd::SoundHandle handles[2];  // 0x88
};

void fn_710114bfac(UnkPositionalSound_l14bfac* self, f32 volume, f32 time);

// The volumes a sound object is set to.
struct UnkVolumes_l199ac4 {
    f32 values[11];
};

// What a list entry keeps after its weak handle: the volumes and the fade time last set.
struct UnkVolumeSetting_l199ac4 {
    UnkVolumes_l199ac4 volumes;
    f32 time;
};

static inline UnkVolumeSetting_l199ac4& Setting(UnkRefElem_b0188& entry) {
    return *reinterpret_cast<UnkVolumeSetting_l199ac4*>(entry.fields);
}

struct UnkAudio_l199ac4 {
    u8 pad_0x0[0xec];
    UnkVolumes_l199ac4 volumes;  // 0xec
};

struct UnkSoundCtl_l199ac4 {
    u8 pad_0x0[0xb34];
    f32 field_0xb34;
    u8 pad_0xb38[0xc];
    f32 field_0xb44;
    u8 pad_0xb48[0x10];
    f32 field_0xb58;
};

struct UnkSoundId_l199ac4 {
    u8 pad_0x0[0x30];
    u64 id;  // 0x30
};

struct UnkSoundActor_l199ac4 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x28];
    UnkSoundId_l199ac4* field_0x30;
    u8 pad_0x38[0x218];
    UnkPositionalSound_l14bfac* positional;  // 0x250
    u8 pad_0x258[0x60];
    UnkAudio_l199ac4* audio;  // 0x2b8
};
static_assert(__builtin_offsetof(UnkSoundActor_l199ac4, audio) == 0x2b8, "layout");


struct UnkVolumeOwner_l199ac4 {
    u8 pad_0x0[0xb20];
    base::global::CRntVector<UnkRefElem_b0188> entries;  // 0xb20
};

UnkSoundCtl_l199ac4* fn_7101199e2c(UnkSoundActor_l199ac4* actor);
void fn_71011814dc(UnkSoundCtl_l199ac4* self, f32 volume, f32 time);
void fn_7101181520(UnkSoundCtl_l199ac4* self, f32 volume, f32 time);
void fn_7101181564(UnkSoundCtl_l199ac4* self, f32 volume, f32 time);

// Appends an entry; grows the list like CRntVector::EmplaceBack (including its hang).
static inline void Append(base::global::CRntVector<UnkRefElem_b0188>& entries, UnkRefElem_b0188&& entry) {
    u32 n = entries.count;
    u32 capacity = entries.capacity;
    if (capacity <= n && entries.step != 0)
        capacity = entries.GrownCapacity(n);
    if ((s32)n >= (s32)capacity)
        for (;;) {
        }
    fn_710119a874(&entries, capacity);
    new (&entries.data[entries.count]) UnkRefElem_b0188(static_cast<UnkRefElem_b0188&&>(entry));
    ++entries.count;
}

void fn_7101199ac4(UnkVolumeOwner_l199ac4* self, const u64* id, const u32* mask, f32 volume, f32 time) {
    for (UnkRefElem_b0188& entry : self->entries) {
        WeakHandle* handle = reinterpret_cast<WeakHandle*>(entry.ref);
        if (!handle)
            continue;
        auto* actor = reinterpret_cast<UnkSoundActor_l199ac4*>(handle->target);
        if (!actor || actor->field_0x30->id != *id)
            continue;
        if (UnkAudio_l199ac4* audio = actor->audio) {
            u32 bits = *mask;
            fn_710071a398(reinterpret_cast<UnkAudioVolumes_l71a398*>(audio), &bits, volume, time);
            Setting(entry).time = time;
            return;
        }
        if (UnkPositionalSound_l14bfac* positional = actor->positional) {
            fn_710114bfac(positional, volume, time);
            Setting(entry).time = time;
            return;
        }
        if (UnkSoundCtl_l199ac4* ctl = fn_7101199e2c(actor)) {
            fn_71011814dc(ctl, volume, time);
            fn_7101181520(ctl, volume, time);
            fn_7101181564(ctl, volume, time);
            Setting(entry).time = time;
            return;
        }
    }

    UnkGameManager* manager = g_unk_7101d47310;
    u32 kind = g_unk_71727bebb8;
    auto* actor = static_cast<UnkSoundActor_l199ac4*>(
        static_cast<base::reflection::ReflectedObject*>(fn_7100deba8c(manager, id, &kind)));
    if (!actor)
        return;
    if (!fn_710009d50c(actor->refl_GetDynamicClass(), fn_7100d70c20()))
        return;

    UnkRefElem_b0188 entry;
    Setting(entry).time = 0.0f;
    if (WeakHandle* handle = fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(actor))) {
        ++handle->ref_count;
        entry.ref = reinterpret_cast<UnkCounted_b0188*>(handle);
    }
    if (UnkAudio_l199ac4* audio = actor->audio) {
        for (u32 i = 0; i < 11; ++i)
            Setting(entry).volumes.values[i] = audio->volumes.values[i];
        u32 bits = *mask;
        fn_710071a398(reinterpret_cast<UnkAudioVolumes_l71a398*>(audio), &bits, volume, time);
        Setting(entry).time = time;
    } else if (UnkPositionalSound_l14bfac* positional = actor->positional) {
        Setting(entry).volumes.values[0] = positional->volume;
        fn_710114bfac(positional, volume, time);
        Setting(entry).time = time;
    } else if (UnkSoundCtl_l199ac4* ctl = fn_7101199e2c(actor)) {
        Setting(entry).volumes.values[0] = ctl->field_0xb34;
        Setting(entry).volumes.values[1] = ctl->field_0xb44;
        Setting(entry).volumes.values[2] = ctl->field_0xb58;
        fn_71011814dc(ctl, volume, time);
        fn_7101181520(ctl, volume, time);
        fn_7101181564(ctl, volume, time);
        Setting(entry).time = time;
    }
    Append(self->entries, static_cast<UnkRefElem_b0188&&>(entry));
}
