#pragma once

// CCharClassSteamJetComponent's unit (tools/tu_map.py): the component as its constructor builds it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/UnkZeroVector3.h"
#include "game/CAbilityGhostAura.h"
#include "game/CActivatableByProjectileComponent.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/CCharClassShootActivatorComponent.h"
#include "game/CCharClassSteamJetComponent.h"
#include "game/CPullOffGrapplePointComponent.h"
#include "game/UnkTU341.h"
#include "types.h"

// A list with its own vtable, a count and a link.
struct UnkSteamJetListHolder_l898fbc {
    void** vtable;
    base::global::CRntVector<void*> list;
    u32 field_0x30;
    u64 field_0x38;

    UnkSteamJetListHolder_l898fbc() : vtable(g_unk_7101a20998 + 2), list(0xf), field_0x30(0) {
        vtable = g_unk_7101a33fa0 + 2;
        field_0x38 = 0;
    }
};

// A listener calling a function on its owner.
struct UnkSteamJetListener_l898fbc {
    void** vtable;
    void* owner;
    void (*callback)(void*, void*);
    u64 field_0x18;
};

struct UnkSteamJetComponent_l898fbc {
    void** vtable;
    u8 pad_0x8[0x38];
    base::global::CRntVector<void*> lists[4];  // 0x40
    u64 field_0xe0;
    u64 field_0xe8;
    u32 field_0xf0;
    bool field_0xf4;
    UnkSteamJetListHolder_l898fbc holder_a;  // 0xf8
    UnkSteamJetListHolder_l898fbc holder_b;  // 0x138
    UnkSteamJetListener_l898fbc listener_a;    // 0x178
    UnkSteamJetListener_l898fbc listener_b;    // 0x198
    u8 ids[0x38];                              // 0x1b8, built by fn_7100893a1c
    base::math::CVector3D field_0x1f0;
    bool field_0x1fc;
    u64 field_0x200;
    bool field_0x208;
};
static_assert(__builtin_offsetof(UnkSteamJetComponent_l898fbc, holder_a) == 0xf8, "layout");
static_assert(__builtin_offsetof(UnkSteamJetComponent_l898fbc, ids) == 0x1b8, "layout");
static_assert(__builtin_offsetof(UnkSteamJetComponent_l898fbc, field_0x208) == 0x208, "layout");
