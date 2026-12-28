// CLogicDroppedItemManager's unit (2562): keeps one sound playing at the mean position of a group of
// dropped items, picking one of three audio presets by how many there are; a sound of another preset, or of
// a group that is now empty, is faded out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkStrIdPathPair.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "base/snd/UnkSound.h"
#include "game/UnkSoundHandleTable.h"
#include "game/UnkTU0.h"
#include "game/UnkTU101.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector3D;
using base::snd::SoundHandle;

struct UnkDroppedItem;
SoundHandle fn_710102510c(UnkDropTarget* self, const UnkStrIdPathPair* ids, const f32* position, void* scales, u32 b);

// The audio preset's view: its name, which a sound started from it keeps.
struct UnkAudioPreset_le2ae2c {
    u8 pad_0x0[0x58];
    CStrId name;  // 0x58
};

struct UnkPlayingSound_le2ae2c {
    u8 pad_0x0[0x88];
    CStrId presetName;  // 0x88
};

struct UnkDroppedGroup_le2ae2c {
    CVector3D sum;
    u32 count;          // 0xc
    u32 thresholds[2];  // 0x10
    SoundHandle handle;  // 0x18
    u8 pad_0x28[0x8];
    base::core::CAssetLink presets[3];  // 0x30

    u32 Level() const {
        if (count < thresholds[0])
            return 0;
        return count < thresholds[1] ? 1 : 2;
    }
    void Stop(UnkSound* sound) {
        fn_7100105a80(sound, 0.2f, 0.0f);
        handle.ref = nullptr;
        handle.serial = -1;
    }
};
static_assert(__builtin_offsetof(UnkDroppedGroup_le2ae2c, presets) == 0x30, "layout");

static inline bool IsPlaying(const SoundHandle* handle) {
    return handle->ref && handle->ref->serial == handle->serial && handle->serial != -1;
}

static inline const UnkAudioPreset_le2ae2c* PresetOf(const base::core::CAssetLink& link) {
    base::core::CAsset* asset = link.resource;
    if (asset && fn_710009d50c(asset->refl_GetDynamicClass(), fn_710102df18()))
        return reinterpret_cast<const UnkAudioPreset_le2ae2c*>(asset);
    return nullptr;
}

static inline const CStrId& PresetNameOf(const UnkSound* sound) {
    return reinterpret_cast<const UnkPlayingSound_le2ae2c*>(sound)->presetName;
}

void fn_7100e2ae2c(UnkDroppedItem* item) {
    UnkDroppedGroup_le2ae2c* self = reinterpret_cast<UnkDroppedGroup_le2ae2c*>(item);
    if (self->count == 0) {
        if (IsPlaying(&self->handle))
            self->Stop(Resolve(self->handle));
        return;
    }

    const base::core::CAssetLink& link = self->presets[self->Level()];
    const UnkStrIdPathPair* ids = &link.ids;
    const UnkAudioPreset_le2ae2c* preset = PresetOf(link);
    if (IsPlaying(&self->handle) && preset->name.data != PresetNameOf(Resolve(self->handle)).data)
        self->Stop(Resolve(self->handle));

    const f32 scale = 1.0f / self->count;
    const f32 x = self->sum.x * scale;
    const f32 y = scale * self->sum.y;
    const f32 z = scale * self->sum.z;
    const CVector3D position{x, y, z};
    if (IsPlaying(&self->handle))
        fn_7100105ebc(reinterpret_cast<UnkLoopSound_l9459b8*>(Resolve(self->handle)), position);
    else
        self->handle = fn_710102510c(g_unk_7101d47318, ids, &position.x, nullptr, 0);
}
