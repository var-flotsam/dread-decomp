// CCharClassSetDoorStateEvent's unit (tools/tu_map.py): the event's fire. Outside the two boss presentations that
// drive their own doors, it opens or closes the door, platform, trap or valve the event names, sets the speed of
// its animation and, without sound, mutes the entities it moved.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "UnkClone.h"
#include "base/UnkAtExit.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CAnimationComponent.h"
#include "game/CBossAIComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkModeFlags.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2730.h"
#include "game/UnkTU367.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;

class CEntity;
struct UnkClone_fn_7100bd4788;
using UnkEntitySlot_lbd41bc = UnkCloneElem<UnkClone_fn_7100bd4788, 8>;  // Holds a CEntity*.
extern template UnkEntitySlot_lbd41bc& base::global::CRntVector<UnkEntitySlot_lbd41bc>::GrowAt(u32);

struct UnkDoorLife_b44a2;
struct UnkFootstepPlatform_l7e8374;
struct UnkFootstepPlatform_ovb0138;
struct UnkTunnelTrapMorphball;
struct UnkEmmyValve_A5_b64;

void fn_71008d51e4(UnkDoorLife_b44a2* self, bool open, bool quiet);
UnkFootstepPlatform_l7e8374* fn_71007e895c(void* object);
void fn_71007e8374(UnkFootstepPlatform_ovb0138* platform);
void* fn_71007ec92c(void* p);
void fn_7100a44350(UnkTunnelTrapMorphball* self, bool flag);
UnkEmmyValve_A5_b64* fn_7100bd46ac(void* object);
void fn_71007b3db8(UnkEmmyValve_A5_b64* self, bool open, bool set);

// The timeline the event plays in.
struct UnkEventTimeline_lbd41bc {
    u8 pad_0x0[0x30];
    CStrId name;  // 0x30
};

struct UnkDoorEntityDef_lbd41bc {
    u8 pad_0x0[0x30];
    u64 name;  // 0x30
};

struct UnkDoorEntity_lbd41bc {
    u8 pad_0x0[0x30];
    UnkDoorEntityDef_lbd41bc* definition;  // 0x30
    u8 pad_0x38[0x220 - 0x38];
    UnkActionSwitcherAnimation_b48* animation;  // 0x220
};
static_assert(__builtin_offsetof(UnkDoorEntity_lbd41bc, animation) == 0x220, "layout");

struct UnkDoorPlatform_lbd41bc {
    u8 pad_0x0[0x48];
    u8 door_link[0x40];  // 0x48: the link to the door the platform works
};

struct UnkDoorLinkRef_lbd41bc {
    u8 pad_0x0[0x10];
    CEntity* target;  // 0x10
};

struct UnkSetDoorStateEvent_lbd41bc {
    u8 pad_0x0[0x10];
    CRntVector<UnkEntitySlot_lbd41bc> entities;  // 0x10: the entities the event moved
    u64 entity_name;                             // 0x38
    f32 speed;                                   // 0x40
    bool open;                                   // 0x44
    bool use_transition_anims;                   // 0x45
    bool play_sfx;                               // 0x46

    void AddEntity(CEntity* entity) { entities.PushBack(reinterpret_cast<const UnkEntitySlot_lbd41bc&>(entity)); }
};
static_assert(__builtin_offsetof(UnkSetDoorStateEvent_lbd41bc, entity_name) == 0x38, "layout");

struct UnkChannelMask_ovb0008 {
    u32 bits;
    UnkChannelMask_ovb0008() { bits = 0; }
};

inline const UnkChannelMask_ovb0008& NoChannels_ovb0008() {
    static UnkChannelMask_ovb0008 s_none;
    return s_none;
}

// Every channel (the low 11 bits).
inline u32 AllChannels_ovb0008() {
    static const u32 s_all = ~NoChannels_ovb0008().bits & 0x7ff;
    return s_all;
}

// The door the platform's link leads to.
static inline CEntity* LinkedDoor(UnkDoorPlatform_lbd41bc* platform) {
    auto* ref = *reinterpret_cast<UnkDoorLinkRef_lbd41bc**>(
        fn_71003b0c4c(reinterpret_cast<UnkZiplineLink_b49*>(platform->door_link)));
    return ref ? ref->target : nullptr;
}

void fn_7100bd41bc(UnkSetDoorStateEvent_lbd41bc* self, UnkEventTimeline_lbd41bc** timeline) {
    static const CStrId s_scorpius("0054scorpiuspresentation_scorpius", true);
    static const CStrId s_samus("0071chozowarriorxelitepresentation_samus", true);

    if (g_unk_71726bc570->field_0xb8 && *timeline &&
        ((*timeline)->name == s_scorpius || (*timeline)->name == s_samus))
        return;

    UnkGameManager* manager = g_unk_7101d47310;
    alignas(8) u32 flags = g_unk_71727bebb8;
    UnkWeakTarget* found = fn_7100debbc8(manager, &self->entity_name, &flags);
    if (!found)
        return;

    CEntity* entity = reinterpret_cast<CEntity*>(found);
    bool skipping = fn_7101198688(g_unk_7101d47330);
    self->entities.Clear();
    self->AddEntity(entity);

    if (UnkDoorLock* door = fn_71002af860(reinterpret_cast<UnkWeakTarget*>(entity))) {
        fn_71008d51e4(reinterpret_cast<UnkDoorLife_b44a2*>(door), self->open, self->use_transition_anims);
    } else if (auto* platform = reinterpret_cast<UnkDoorPlatform_lbd41bc*>(fn_71007e895c(entity))) {
        if (!self->open)
            fn_71007e8374(reinterpret_cast<UnkFootstepPlatform_ovb0138*>(platform));
        if (LinkedDoor(platform)) {
            self->AddEntity(LinkedDoor(platform));
            entity = LinkedDoor(platform);
        }
    } else if (void* trap = fn_71007ec92c(entity)) {
        fn_7100a44350(static_cast<UnkTunnelTrapMorphball*>(trap), self->open);
    } else if (UnkEmmyValve_A5_b64* valve = fn_7100bd46ac(entity)) {
        fn_71007b3db8(valve, self->open, true);
    }

    f32 speed = self->speed;
    if (speed != 1.0f || skipping) {
        if (auto* animation = reinterpret_cast<UnkDoorEntity_lbd41bc*>(entity)->animation)
            fn_710117ad18(animation, true, skipping ? speed * 10.0f : speed);
    }

    if (self->play_sfx) {
        self->entities.Clear();
        return;
    }
    if (self->entities.count != 0) {
        void* gui = g_unk_7101d47330;
        for (u32 i = 0; i < self->entities.count; ++i) {
            auto* moved = reinterpret_cast<UnkDoorEntity_lbd41bc*&>(self->entities.GrowAt(i));
            u64 name = moved->definition->name;
            alignas(8) u32 mask = AllChannels_ovb0008();
            fn_7101199ac4(gui, &name, &mask, 0.0f, 0.0f);
        }
    }
}
