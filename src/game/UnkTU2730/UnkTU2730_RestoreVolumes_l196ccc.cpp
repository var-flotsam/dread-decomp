// UnkTU2730 unit: gives every sound object in the volume list back the volumes it had when it was first set
// (audio component, positional sound or sound controller), then empties the list.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/RefCounted.h"
#include "base/global/CRntVector.h"
#include "base/snd/SoundHandle.h"
#include "game/CAreaSoundComponent.h"
#include "game/CAudioComponent.h"
#include "game/CPositionalSoundComponent.h"
#include "game/UnkAudio_l199ac4.h"
#include "game/UnkEntity_7101199e2c.h"
#include "game/UnkPositionalSound_l14bfac.h"
#include "game/UnkVolumeSetting_l199ac4.h"
#include "game/UnkVolumes_l199ac4.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkRefElem_l196ccc {
    base::RefCounted* ref;
    UnkVolumeSetting_l199ac4 setting;

    UnkRefElem_l196ccc() : ref(nullptr) {}
    UnkRefElem_l196ccc(UnkRefElem_l196ccc&& o) : ref(nullptr) {
        if (base::RefCounted* p = o.ref) {
            ++p->ref_count;
            if (base::RefCounted* old = ref)
                if (--old->ref_count == 0)
                    old->Delete();
            ref = p;
        }
        setting = o.setting;
    }
    ~UnkRefElem_l196ccc() {
        if (base::RefCounted* p = ref)
            if (--p->ref_count == 0)
                p->Delete();
    }
};

struct UnkSoundActor_l199ac4;
struct UnkSoundCtl_l199ac4;

struct UnkVolumeOwner_l199ac4 {
    u8 pad_0x0[0xb20];
    base::global::CRntVector<UnkRefElem_l196ccc> entries;  // 0xb20
};

UnkSoundCtl_l199ac4* fn_7101199e2c(UnkSoundActor_l199ac4* actor);

void fn_7101196ccc(void* self) {
    UnkVolumeOwner_l199ac4* owner = static_cast<UnkVolumeOwner_l199ac4*>(self);
    for (UnkRefElem_l196ccc& entry : owner->entries) {
        WeakHandle* handle = reinterpret_cast<WeakHandle*>(entry.ref);
        if (!handle)
            continue;
        auto* actor = reinterpret_cast<UnkEntity_7101199e2c*>(handle->target);
        if (!actor)
            continue;
        UnkVolumeSetting_l199ac4& setting = entry.setting;
        if (UnkAudio_l199ac4* audio = actor->field_0x2b8) {
            for (u32 i = 0; i < 11; ++i) {
                alignas(8) u32 bits = 1u << i;
                fn_710071a398(reinterpret_cast<UnkAudioVolumes_l71a398*>(audio), &bits, setting.volumes.values[i], setting.time);
            }
        } else if (UnkPositionalSound_l14bfac* positional = actor->field_0x250) {
            fn_710114bfac(positional, setting.volumes.values[0], setting.time);
        } else if (UnkSoundCtl_l199ac4* ctl = fn_7101199e2c(reinterpret_cast<UnkSoundActor_l199ac4*>(actor))) {
            fn_71011814dc(ctl, setting.volumes.values[0], setting.time);
            fn_7101181520(ctl, setting.volumes.values[1], setting.time);
            fn_7101181564(ctl, setting.volumes.values[2], setting.time);
        }
    }
    owner->entries.Clear();
}
