// Unit 2562 (near CLogicDroppedItemManager): keeps one sound playing at the mean position of the
// dropped items counted, picking one of three audio presets by how many there are.
// Names and layouts are placeholders.
#include "base/UnkStrIdPathPair.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "base/snd/UnkSound.h"
#include "game/UnkTU0.h"
#include "types.h"

void fn_7100105ebc(char* p0, char* p1);

struct UnkSoundPos_le2ae2c {
    f32 x;
    f32 y;
    f32 z;

    UnkSoundPos_le2ae2c(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
};

base::snd::SoundHandle fn_710102510c(UnkDropTarget* self, const UnkStrIdPathPair* ids, const UnkSoundPos_le2ae2c* pos,
                                     void* a, u32 b);

// The audio preset's view: the key a playing sound keeps at +0x88.
struct UnkAudioPreset_le2ae2c {
    u8 pad_0x0[0x58];
    u64 key;
};

// The playing sound's view: the key of the preset it was started from.
struct UnkSoundView_le2ae2c {
    u8 pad_0x0[0x88];
    u64 preset_key;
};

struct UnkItemSounds_le2ae2c {
    f32 sum_x;
    f32 sum_y;
    f32 sum_z;
    u32 count;
    u32 thresholds[2];
    base::snd::SoundHandle handle;
    u8 pad_0x28[0x8];
    base::core::CAssetLink presets[3];

    bool IsPlaying() const {
        return handle.ref && handle.ref->serial == handle.serial && handle.serial != -1;
    }
    void Stop() {
        fn_7100105a80(handle.ref->object, 0.2f, 0.0f);
        handle = base::snd::SoundHandle{nullptr, -1};
    }
};
static_assert(__builtin_offsetof(UnkItemSounds_le2ae2c, presets) == 0x30, "UnkItemSounds_le2ae2c layout");

void fn_7100e2ae2c(UnkItemSounds_le2ae2c* self) {
    u32 count = self->count;
    if (count == 0) {
        if (self->IsPlaying())
            self->Stop();
        return;
    }

    s32 index = 0;
    if (count >= self->thresholds[0])
        index = count < self->thresholds[1] ? 1 : 2;
    base::core::CAssetLink* link = &self->presets[index];

    base::core::CAsset* resource = link->resource;
    UnkAudioPreset_le2ae2c* preset = nullptr;
    if (resource && fn_710009d50c(resource->refl_GetDynamicClass(), fn_710102df18()))
        preset = reinterpret_cast<UnkAudioPreset_le2ae2c*>(resource);

    if (self->IsPlaying() &&
        preset->key != reinterpret_cast<UnkSoundView_le2ae2c*>(self->handle.ref->object)->preset_key)
        self->Stop();

    f32 scale = 1.0f / self->count;
    UnkSoundPos_le2ae2c pos(self->sum_x * scale, scale * self->sum_y, scale * self->sum_z);

    if (self->IsPlaying())
        fn_7100105ebc(reinterpret_cast<char*>(self->handle.ref->object), reinterpret_cast<char*>(&pos));
    else
        self->handle = fn_710102510c(g_unk_7101d47318, &link->ids, &pos, nullptr, 0);
}
