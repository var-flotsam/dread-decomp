// CAudioComponent unit: plays a sound request at a node of the owner's model (the owner's own position, or its
// default node, when the model has no such node), with a rumble when it asks for one, and keeps it in a sound
// slot. Nothing plays out of range or while sub-areas load.
#include <math.h>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "game/AudioSoundSlots.h"
#include "game/CAudioComponent.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/CModelUpdaterComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkGrappleAnswer_b50.h"
#include "game/UnkHandle.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU101.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU2656.h"
#include "game/UnkTU315.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkAudio_b50;
struct UnkSoundRequest_b50;
base::snd::SoundHandle CAudioComponent_PlaySoundWithLimitCheck(UnkAudio_b50* self, const UnkSoundRequest_b50* request);
UnkHandle fn_7100d7c68c(UnkEntityWithSound* self, void* a, void* b, bool c, bool d, bool e);
void fn_710010602c(UnkSound* sound, u32 value);
bool fn_7101053a74(void* effects);
s32 fn_71011735b8(void* model);                              // the model's default node, or -1
const CStrId& fn_7101173584(void* model, s32 node);  // a node's name

// The sub-area manager: its state, and the counts of its request arrays.
struct UnkSubAreaManager_l71a8d0 {
    u8 pad_0x0[0x110];
    u32 state;  // 0x110
    u8 pad_0x114[0x160 - 0x114];
    u32 count_0x160;
    u8 pad_0x164[0x188 - 0x164];
    u32 count_0x188;
    u8 pad_0x18c[0x1b0 - 0x18c];
    u32 count_0x1b0;
    u8 pad_0x1b4[0x1d8 - 0x1b4];
    u32 count_0x1d8;
    u8 pad_0x1dc[0x200 - 0x1dc];
    u32 count_0x200;
    u8 pad_0x204[0x228 - 0x204];
    u32 count_0x228;

    bool HasRequests() const {
        return count_0x188 != 0 || count_0x160 != 0 || count_0x1b0 != 0 || count_0x1d8 != 0 || count_0x228 != 0 ||
               count_0x200 != 0;
    }
};
static_assert(__builtin_offsetof(UnkSubAreaManager_l71a8d0, count_0x228) == 0x228, "layout");

static inline UnkSubAreaManager_l71a8d0* SubAreaManager_l71a8d0() {
    void* manager = g_unk_7101d47360;
    if (!manager) {
        manager = AllocateObject(0xae8, 0x3f);
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = static_cast<UnkManager*>(manager);
    }
    return static_cast<UnkSubAreaManager_l71a8d0*>(manager);
}

// Whether the sub-area manager is in its second state with requests left.
static inline bool IsLoadingSubAreas() {
    if (SubAreaManager_l71a8d0()->state == 1)
        return false;
    if (SubAreaManager_l71a8d0()->state != 2)
        return false;
    return SubAreaManager_l71a8d0()->HasRequests();
}

// The id table's entry at +0x2128.
struct UnkNodeIds_l71a8d0 {
    u8 pad_0x0[0x2128];
    CStrId field_0x2128;
};

// The entity the component plays for.
struct UnkSoundOwner_l71a8d0 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x228 - 0x68];
    void* model;  // 0x228
    u8 pad_0x230[0x3d0 - 0x230];
    bool plays_at_node;  // 0x3d0
};
static_assert(__builtin_offsetof(UnkSoundOwner_l71a8d0, plays_at_node) == 0x3d0, "layout");

// The audio component as this player sees it (UnkAudio_l71b550 with the listener).
struct UnkAudio_l71a8d0 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkSoundOwner_l71a8d0* owner;  // 0x30
    u8 pad_0x38[0x10];
    UnkAudioSlots_l71b550 slots;  // 0x48
    u8 pad_0x70[0xc1 - 0x70];
    bool mutes_off_screen;  // 0xc1
    u8 pad_0xc2[0x2];
    CVector3D listener;  // 0xc4
    u8 pad_0xd0[0xec - 0xd0];
    f32 bus_volumes[11];  // 0xec
    s32 levels[8];        // 0x118

    // Whether the component can play (slot 47).
    bool CanPlay() { return reinterpret_cast<bool (*)(UnkAudio_l71a8d0*)>(vtable[0x178 / 8])(this); }

    // Whether a sound at `pos` is heard: anywhere when it has no range.
    bool IsInRange(const Vector3& pos, f32 min, f32 max) const {
        if (max > min) {
            if (!owner)
                return false;
            if (fabsf(listener.x - pos.x) > max)
                return false;
            if (fabsf(listener.y - pos.y) > max)
                return false;
            f32 dx = pos.x - listener.x;
            f32 dy = pos.y - listener.y;
            f32 dz = pos.z - listener.z;
            if (dx * dx + dy * dy + dz * dz > max * max)
                return false;
        }
        return true;
    }
};
static_assert(__builtin_offsetof(UnkAudio_l71a8d0, listener) == 0xc4, "layout");
static_assert(__builtin_offsetof(UnkAudio_l71a8d0, levels) == 0x118, "layout");


base::snd::SoundHandle fn_710071a8d0(UnkEntitySoundComponent* component, void* params, void* node_name, bool a, bool b,
                                     bool c) {
    UnkAudio_l71a8d0* self = reinterpret_cast<UnkAudio_l71a8d0*>(component);
    const UnkSoundRequest_l71b550* request = static_cast<const UnkSoundRequest_l71b550*>(params);
    const CStrId& name = *static_cast<const CStrId*>(node_name);
    if (!self->CanPlay())
        return g_unk_7108b6c460;

    UnkAudioSlot_l71b550* slot = self->slots.Find(request->path);
    if (slot && slot->handle.Get() && (slot->flags & UnkAudioSlot_l71b550::kKeep) && !slot->stopped)
        return slot->handle;

    void* effects = g_unk_7101d47310->field_0x1040;
    UnkPlayer* player = fn_7100dec788(g_unk_7101d47310);
    UnkGameManagerObjRef_l71b550* ref =
        reinterpret_cast<UnkGameManagerRefs_l71b550*>(g_unk_7101d47310)->field_0x29a8;
    void* second = ref ? ref->obj : nullptr;
    UnkCentralUnitDoor_b46a2* door = fn_71004056fc(self->owner);
    bool is_player = self->owner == reinterpret_cast<UnkSoundOwner_l71a8d0*>(player);
    bool is_second = self->owner == second;
    const bool is_local = is_player || is_second;
    if (fn_7101053a0c(effects) && !fn_7101053a74(effects) && IsLoadingSubAreas() && !door && !request->keep_slot)
        return g_unk_7108b6c460;
    if (!is_local && fn_7100df5c94(g_unk_7101d47310) && self->owner != second)
        return g_unk_7108b6c460;

    UnkSoundRequest_l71b550 played(*request);
    s32 group = played.group == UnkSoundRequest_l71b550::kNone ? played.default_group : played.group;
    s32 bus = played.bus == UnkSoundRequest_l71b550::kNone ? played.default_bus : played.bus;
    played.group = group;
    played.bus = bus;
    played.default_group = group;
    played.default_bus = bus;

    // Where the sound plays: the named node, or the owner's position or default node.
    CStrId node(name);
    const bool named = name.data != &g_string_pool->empty;
    Vector3 pos(0.0f, 0.0f, 0.0f);
    void* model = self->owner->model;
    bool found = false;
    if (named &&
        !(name == reinterpret_cast<const UnkNodeIds_l71a8d0&>(GameManagerIdTable()).field_0x2128) &&
        !(name == GameManagerIdTable().field_0xd40)) {
        u64 key;
        if (model) {
            key = name.data->Key();
            found = fn_710117364c(model, &key, reinterpret_cast<UnkGrappleAnswer_b50*>(&pos));
        }
    }
    if (!found) {
        UnkSoundOwner_l71a8d0* owner = self->owner;
        const Vector3 origin(owner->x, owner->y, owner->z);
        pos = origin;
        if (owner->plays_at_node) {
            pos = origin;
            if (model) {
                s32 index = fn_71011735b8(model);
                if (index != -1) {
                    node = fn_7101173584(model, index);
                    u64 key = node.data->Key();
                    fn_710117364c(model, &key, reinterpret_cast<UnkGrappleAnswer_b50*>(&pos));
                }
            }
        }
    }

    f32 volume = played.volume;
    base::snd::SoundHandle handle = {nullptr, -1};
    if (self->IsInRange(pos, played.field_0x3c[0], played.field_0x3c[1])) {
        played.position.x = pos.x;
        played.position.y = pos.y;
        played.position.z = pos.z;
        played.volume = self->bus_volumes[request->bus] * played.volume;
        played.level = self->levels[request->bus];
        if (played.volume < 0.001f)
            return g_unk_7108b6c460;
        handle = CAudioComponent_PlaySoundWithLimitCheck(reinterpret_cast<UnkAudio_b50*>(self),
                                                         reinterpret_cast<const UnkSoundRequest_b50*>(&played));
        if (handle.Get()) {
            if (self->mutes_off_screen && !IsPositionOnScreen(g_unk_7101d47300, &pos, 0, 0))
                fn_7100105c9c(reinterpret_cast<UnkPlayingSound_ovb0074*>(handle.Get()), 0.0f);
        } else if (!played.keep_slot) {
            return handle;
        }
    } else if (!played.keep_slot) {
        return g_unk_7108b6c460;
    }

    UnkHandle rumble = {nullptr, (u64)-1};
    if (handle.Get()) {
        if (played.rumble)
            rumble = fn_7100d7c68c(reinterpret_cast<UnkEntityWithSound*>(self->owner), &played, node_name, a, b, c);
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
    *reinterpret_cast<CStrId*>(entry->pad_0x0) = node;
    fn_710071b39c(&entry->request, &played);
    entry->handle = handle;
    entry->rumble = rumble;
    entry->stopped = false;
    // The flag 2 is the one that the two other players never set.
    entry->flags = 2 | played.keep_slot | (a ? UnkAudioSlot_l71b550::kFlagA : 0) |
                   (b ? UnkAudioSlot_l71b550::kFlagB : 0) | (c ? UnkAudioSlot_l71b550::kFlagC : 0);
    entry->volume = volume;
    return handle;
}
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
