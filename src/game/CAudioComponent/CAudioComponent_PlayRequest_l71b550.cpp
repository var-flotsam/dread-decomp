// CAudioComponent unit: plays a sound request, with a rumble (fn_7100d7c6c8) when it asks for one, and keeps it
// in a sound slot. A slot already playing the request's file is returned as it is; an owner that is neither the
// player nor the manager's second entity may be refused.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "game/AudioSoundSlots.h"
#include "game/CAudioComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkHandle.h"
#include "game/UnkTU101.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2656.h"
#include "types.h"

struct UnkAudio_b50;
struct UnkSoundRequest_b50;
base::snd::SoundHandle CAudioComponent_PlaySoundWithLimitCheck(UnkAudio_b50* self, const UnkSoundRequest_b50* request);
UnkHandle fn_7100d7c6c8(UnkEntityWithSound* self, void* a, bool b, bool c, bool d);
void fn_710010602c(UnkSound* sound, u32 value);

base::snd::SoundHandle fn_710071b550(UnkEntitySoundComponent* component, const u32* params, bool a, bool b, bool c) {
    UnkAudio_l71b550* self = reinterpret_cast<UnkAudio_l71b550*>(component);
    const UnkSoundRequest_l71b550* request = reinterpret_cast<const UnkSoundRequest_l71b550*>(params);
    if (!self->CanPlay())
        return g_unk_7108b6c460;

    UnkAudioSlot_l71b550* slot = self->slots.Find(request->path);
    if (slot && slot->handle.Get() && (slot->flags & UnkAudioSlot_l71b550::kKeep) && !slot->stopped)
        return slot->handle;

    UnkGameManager* manager = g_unk_7101d47310;
    UnkPlayer* player = fn_7100dec788(manager);
    UnkGameManagerObjRef_l71b550* ref =
        reinterpret_cast<UnkGameManagerRefs_l71b550*>(g_unk_7101d47310)->field_0x29a8;
    void* second = ref ? ref->obj : nullptr;
    if (player != reinterpret_cast<UnkPlayer*>(self->owner)) {
        if (fn_7101053a0c(manager->field_0x1040) && !request->keep_slot)
            return g_unk_7108b6c460;
        if (fn_7100df5c94(g_unk_7101d47310) && second != self->owner)
            return g_unk_7108b6c460;
    }

    UnkSoundRequest_l71b550 played(*request);
    s32 group = played.group == UnkSoundRequest_l71b550::kNone ? played.default_group : played.group;
    s32 bus = played.bus == UnkSoundRequest_l71b550::kNone ? played.default_bus : played.bus;
    played.group = group;
    played.bus = bus;
    played.default_group = group;
    played.default_bus = bus;
    f32 volume = played.volume;
    played.volume = volume * self->bus_volumes[bus];
    played.level = self->group_levels[group];

    base::snd::SoundHandle handle = CAudioComponent_PlaySoundWithLimitCheck(
        reinterpret_cast<UnkAudio_b50*>(self), reinterpret_cast<const UnkSoundRequest_b50*>(&played));
    if (!handle.Get() && !played.keep_slot)
        return handle;

    UnkHandle rumble = {nullptr, (u64)-1};
    if (handle.Get()) {
        if (played.rumble)
            rumble = fn_7100d7c6c8(self->owner, &played, a, b, c);
        if (!b) {
            fn_7100106024(handle.Get(), nullptr);
            fn_710010602c(handle.Get(), 0);
        }
    }

    UnkAudioSlot_l71b550* entry;
    if (slot && !slot->handle.Get() && (slot->flags & UnkAudioSlot_l71b550::kKeep))
        entry = slot;
    else
        entry = self->slots.Append();
    fn_710071b39c(&entry->request, &played);
    entry->handle = handle;
    entry->rumble = rumble;
    entry->stopped = false;
    entry->flags = played.keep_slot | (a ? UnkAudioSlot_l71b550::kFlagA : 0) |
                   (b ? UnkAudioSlot_l71b550::kFlagB : 0) | (c ? UnkAudioSlot_l71b550::kFlagC : 0);
    entry->volume = volume;
    return handle;
}
