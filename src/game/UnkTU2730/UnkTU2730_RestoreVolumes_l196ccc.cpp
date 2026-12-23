// UnkTU2730 unit: gives every sound object in the volume list back the volumes it had when it was first set
// (audio component, positional sound or sound controller), then empties the list.
// Names and layouts are placeholders.
#include "base/RefCounted.h"
#include "base/global/CRntVector.h"
#include "base/reflection/CClass.h"
#include "base/snd/SoundHandle.h"
#include "game/CAudioComponent.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkRefElem_l196ccc {
    base::RefCounted* ref;
    u64 fields[6];

    UnkRefElem_l196ccc() : ref(nullptr) {}
    UnkRefElem_l196ccc(UnkRefElem_l196ccc&& o) : ref(nullptr) {
        if (base::RefCounted* p = o.ref) {
            ++p->ref_count;
            if (base::RefCounted* old = ref)
                if (--old->ref_count == 0)
                    old->Delete();
            ref = p;
        }
        __builtin_memcpy(fields, o.fields, sizeof(fields));
    }
    ~UnkRefElem_l196ccc() {
        if (base::RefCounted* p = ref)
            if (--p->ref_count == 0)
                p->Delete();
    }
};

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

static inline UnkVolumeSetting_l199ac4& Setting(UnkRefElem_l196ccc& entry) {
    return *reinterpret_cast<UnkVolumeSetting_l199ac4*>(entry.fields);
}

struct UnkAudio_l199ac4 {
    u8 pad_0x0[0xec];
    UnkVolumes_l199ac4 volumes;  // 0xec
};

struct UnkSoundCtl_l199ac4;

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
    base::global::CRntVector<UnkRefElem_l196ccc> entries;  // 0xb20
};

UnkSoundCtl_l199ac4* fn_7101199e2c(UnkSoundActor_l199ac4* actor);
void fn_71011814dc(UnkSoundCtl_l199ac4* self, f32 volume, f32 time);
void fn_7101181520(UnkSoundCtl_l199ac4* self, f32 volume, f32 time);
void fn_7101181564(UnkSoundCtl_l199ac4* self, f32 volume, f32 time);

void fn_7101196ccc(void* self) {
    UnkVolumeOwner_l199ac4* owner = static_cast<UnkVolumeOwner_l199ac4*>(self);
    for (UnkRefElem_l196ccc& entry : owner->entries) {
        WeakHandle* handle = reinterpret_cast<WeakHandle*>(entry.ref);
        if (!handle)
            continue;
        auto* actor = reinterpret_cast<UnkSoundActor_l199ac4*>(handle->target);
        if (!actor)
            continue;
        UnkVolumeSetting_l199ac4& setting = Setting(entry);
        if (UnkAudio_l199ac4* audio = actor->audio) {
            for (u32 i = 0; i < 11; ++i) {
                alignas(8) u32 bits = 1u << i;
                fn_710071a398(reinterpret_cast<UnkAudioVolumes_l71a398*>(audio), &bits, setting.volumes.values[i], setting.time);
            }
        } else if (UnkPositionalSound_l14bfac* positional = actor->positional) {
            fn_710114bfac(positional, setting.volumes.values[0], setting.time);
        } else if (UnkSoundCtl_l199ac4* ctl = fn_7101199e2c(actor)) {
            fn_71011814dc(ctl, setting.volumes.values[0], setting.time);
            fn_7101181520(ctl, setting.volumes.values[1], setting.time);
            fn_7101181564(ctl, setting.volumes.values[2], setting.time);
        }
    }
    owner->entries.Clear();
}
