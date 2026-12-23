// Unit 2730 (the cutscene manager): sets the volume of the sound of the actor with an id (its audio component,
// positional sound or sound controller) over a time, keeping the volumes it had in a list the first time.
// Names and layouts are placeholders.
#include <new>

#include "base/RefCounted.h"
#include "base/global/CRntVector.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/snd/SoundHandle.h"
#include "game/CAudioComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkMask.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2730.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkPositionalSound_l14bfac {
    u8 unk_0x0[0x7c];
    f32 volume;  // 0x7c
    u8 unk_0x80[8];
    base::snd::SoundHandle handles[2];  // 0x88
};

// The volumes a sound object is set to.
struct UnkVolumes_l199ac4 {
    f32 values[11];
};

// What a list entry keeps after its weak handle: the volumes and the fade time last set.
struct UnkVolumeSetting_l199ac4 {
    UnkVolumes_l199ac4 volumes;
    f32 time;
};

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

// One actor whose volume was changed: a counted reference to its weak handle and its earlier volumes.
struct UnkVolumeEntry_l199ac4 {
    base::RefCounted* ref;
    UnkVolumeSetting_l199ac4 setting;

    UnkVolumeEntry_l199ac4() : ref(nullptr) { setting.time = 0.0f; }
    UnkVolumeEntry_l199ac4(UnkVolumeEntry_l199ac4&& other) : ref(nullptr) {
        SetRef(other.ref);
        setting = other.setting;
    }
    ~UnkVolumeEntry_l199ac4() {
        if (base::RefCounted* p = ref)
            if (--p->ref_count == 0)
                p->Delete();
    }

    void SetRef(base::RefCounted* p) {
        if (p) {
            ++p->ref_count;
            if (base::RefCounted* old = ref)
                if (--old->ref_count == 0)
                    old->Delete();
            ref = p;
        }
    }
};
static_assert(sizeof(UnkVolumeEntry_l199ac4) == 0x38, "layout");

struct UnkRefElem_b0188;

void fn_710119a874(base::global::CRntVector<UnkRefElem_b0188>* v, u32 n);
void fn_710114bfac(UnkPositionalSound_l14bfac* self, f32 volume, f32 time);
UnkSoundCtl_l199ac4* fn_7101199e2c(UnkSoundActor_l199ac4* actor);
void fn_71011814dc(UnkSoundCtl_l199ac4* self, f32 volume, f32 time);
void fn_7101181520(UnkSoundCtl_l199ac4* self, f32 volume, f32 time);
void fn_7101181564(UnkSoundCtl_l199ac4* self, f32 volume, f32 time);

struct UnkVolumeList_l199ac4 {
    u8 pad_0x0[0xb20];
    base::global::CRntVector<UnkVolumeEntry_l199ac4> entries;  // 0xb20

    // Appends an entry; grows the list like CRntVector::EmplaceBack (including its hang).
    void Append(UnkVolumeEntry_l199ac4&& entry) {
        u32 n = entries.count;
        u32 capacity = entries.capacity;
        if (capacity <= n && entries.step != 0)
            capacity = entries.GrownCapacity(n);
        if ((s32)n >= (s32)capacity)
            for (;;) {
            }
        fn_710119a874(reinterpret_cast<base::global::CRntVector<UnkRefElem_b0188>*>(&entries), capacity);
        new (&entries.data[entries.count]) UnkVolumeEntry_l199ac4(static_cast<UnkVolumeEntry_l199ac4&&>(entry));
        ++entries.count;
    }
};

static inline void SetAudioVolume(UnkAudio_l199ac4* audio, UnkMask mask, f32 volume, f32 time) {
    fn_710071a398(reinterpret_cast<UnkAudioVolumes_l71a398*>(audio), &mask.bits, volume, time);
}

static inline void SetControllerVolume(UnkSoundCtl_l199ac4* controller, f32 volume, f32 time) {
    fn_71011814dc(controller, volume, time);
    fn_7101181520(controller, volume, time);
    fn_7101181564(controller, volume, time);
}

static inline bool NamesActor(u64 id, const UnkSoundActor_l199ac4* actor) { return actor->field_0x30->id == id; }

static inline void* FindObject(UnkGameManager* manager, const u64* id, UnkMask kind) {
    return fn_7100deba8c(manager, id, &kind.bits);
}

void fn_7101199ac4(void* gui, void* target, const u32* mask, f32 volume, f32 time) {
    UnkVolumeList_l199ac4* self = static_cast<UnkVolumeList_l199ac4*>(gui);
    const u64* id = static_cast<const u64*>(target);
    for (UnkVolumeEntry_l199ac4& entry : self->entries) {
        WeakHandle* handle = reinterpret_cast<WeakHandle*>(entry.ref);
        if (!handle)
            continue;
        UnkSoundActor_l199ac4* actor = reinterpret_cast<UnkSoundActor_l199ac4*>(handle->target);
        if (!actor || !NamesActor(*id, actor))
            continue;
        if (UnkAudio_l199ac4* audio = actor->audio) {
            SetAudioVolume(audio, *mask, volume, time);
            entry.setting.time = time;
            return;
        }
        if (UnkPositionalSound_l14bfac* positional = actor->positional) {
            fn_710114bfac(positional, volume, time);
            entry.setting.time = time;
            return;
        }
        if (UnkSoundCtl_l199ac4* controller = fn_7101199e2c(actor)) {
            SetControllerVolume(controller, volume, time);
            entry.setting.time = time;
            return;
        }
    }

    ReflectedObject* object = static_cast<ReflectedObject*>(FindObject(g_unk_7101d47310, id, g_unk_71727bebb8));
    if (!object || !fn_710009d50c(object->refl_GetDynamicClass(), fn_7100d70c20()))
        return;

    UnkSoundActor_l199ac4* actor = static_cast<UnkSoundActor_l199ac4*>(object);
    UnkVolumeEntry_l199ac4 entry;
    entry.SetRef(reinterpret_cast<base::RefCounted*>(fn_7100d78378(reinterpret_cast<UnkWeakTarget*>(actor))));
    if (UnkAudio_l199ac4* audio = actor->audio) {
        for (u32 i = 0; i < 11; ++i)
            entry.setting.volumes.values[i] = audio->volumes.values[i];
        SetAudioVolume(audio, *mask, volume, time);
        entry.setting.time = time;
    } else if (UnkPositionalSound_l14bfac* positional = actor->positional) {
        entry.setting.volumes.values[0] = positional->volume;
        fn_710114bfac(positional, volume, time);
        entry.setting.time = time;
    } else if (UnkSoundCtl_l199ac4* controller = fn_7101199e2c(actor)) {
        entry.setting.volumes.values[0] = controller->field_0xb34;
        entry.setting.volumes.values[1] = controller->field_0xb44;
        entry.setting.volumes.values[2] = controller->field_0xb58;
        SetControllerVolume(controller, volume, time);
        entry.setting.time = time;
    }
    self->Append(static_cast<UnkVolumeEntry_l199ac4&&>(entry));
}
