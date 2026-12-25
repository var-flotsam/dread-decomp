// CAbilityGhostAura (unit 430): hands a slightly shrunk copy of the player's capsule body to the aura
// (fn_71003104e8), then, unless the sub-area manager is in state 2 or 3, sets the aura's rate.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CAbilityGhostAura.h"
#include "game/CCharacterMovement.h"
#include "game/UnkAllSet.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2577.h"
#include "game/logic/collision/CCapsuleShape2D.h"
#include "game/logic/collision/CShape.h"
#include "types.h"

struct UnkGhostAura_b0040;
struct UnkSelf_710030c0c0;
struct UnkTunable;

extern char g_unk_7101aa8970[];  // CCapsuleShape2D's vtable

struct UnkManager {
    u8 unk_0x0[0x110];
    u32 ready;
};

// CAbilityGhostAura::CTunableAbilityGhostAura (src/reflection/CAbilityGhostAura.cpp).
struct UnkAuraTunables_l3096fc {
    u8 pad_0x0[0x54];
    f32 field_0x54;
};

// A capsule collision shape (0xc0 bytes), the player's collision body when its kind is 8.
struct UnkAuraCapsule_l3096fc {
    void** vtable;
    u8 transform[0xa0];  // 0x8
    u32 field_0xa8;
    u32 field_0xac;
    u32 field_0xb0;
    u32 field_0xb4;
    bool field_0xb8;

    UnkAuraCapsule_l3096fc(const UnkAuraCapsule_l3096fc& other) {
        fn_7100d6c0e4(reinterpret_cast<UnkPolygonCollectionShape_b42a3*>(this),
                      reinterpret_cast<const UnkPolygonCollectionShape_b42a3*>(&other));
        vtable = reinterpret_cast<void**>(g_unk_7101aa8970 + 0x10);
        field_0xa8 = other.field_0xa8;
        field_0xac = other.field_0xac;
        field_0xb0 = other.field_0xb0;
        field_0xb4 = other.field_0xb4;
        field_0xb8 = other.field_0xb8;
    }
    ~UnkAuraCapsule_l3096fc() { fn_7100d6006c(this); }
    s32 GetKind() { return reinterpret_cast<s32 (*)(UnkAuraCapsule_l3096fc*)>(vtable[0x18 / 8])(this); }
};

struct UnkAuraCollision_l3096fc {
    u8 pad_0x0[0x158];
    UnkAuraCapsule_l3096fc* body;
};

struct UnkAuraPlayer_l3096fc {
    u8 pad_0x0[0x1f8];
    UnkFlagged* movement;  // 0x1f8
    void* field_0x200;
    void* field_0x208;
};

struct UnkAuraSelf_l3096fc {
    u8 pad_0x0[0x3c8];
    u8 field_0x3c8[0x40];
    u8 field_0x408[0x30];
    u32 field_0x438;
    u8 pad_0x43c[0x20];
    f32 field_0x45c;
    u32 field_0x460[4];
    u8 field_0x470[4];
    f32 rate;  // 0x474
};
static_assert(__builtin_offsetof(UnkAuraSelf_l3096fc, field_0x45c) == 0x45c, "layout");
static_assert(__builtin_offsetof(UnkAuraSelf_l3096fc, rate) == 0x474, "layout");

static inline UnkManager* Manager() {
    UnkManager* manager = g_unk_7101d47360;
    if (!manager) {
        manager = static_cast<UnkManager*>(AllocateObject(0xae8, 0x3f));
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = manager;
    }
    return manager;
}

void fn_71003096fc(UnkGhostAura_b0040* aura, f32 time) {
    auto* self = reinterpret_cast<UnkAuraSelf_l3096fc*>(aura);
    auto* player = reinterpret_cast<UnkAuraPlayer_l3096fc*>(fn_7100dec788(g_unk_7101d47310));
    if (player && AllSet(player->field_0x200, player->field_0x208, player->movement)) {
        auto* collision = reinterpret_cast<UnkAuraCollision_l3096fc*>(fn_7100976588(player->movement));
        if (collision) {
            UnkAuraCapsule_l3096fc* body = collision->body;
            if (body && body->GetKind() == 8) {
                UnkAuraCapsule_l3096fc capsule(*body);
                fn_7100d60184(&capsule, 0.9f);
                fn_71003104e8(reinterpret_cast<UnkSelf_710030c0c0*>(self), &capsule, self->field_0x438,
                              self->field_0x408, self->field_0x470,
                              *reinterpret_cast<base::global::CRntVector<UnkGhostAuraTrailPoint_l310164>*>(self->field_0x3c8),
                              self->field_0x460);
            }
        }
    }
    if (Manager()->ready == 2 || Manager()->ready == 3)
        return;
    const auto& tunables = reinterpret_cast<const UnkAuraTunables_l3096fc&>(g_tunable_ability_ghost_aura);
    f32 span = tunables.field_0x54 * self->field_0x45c;
    self->rate = time / (span < time ? time : span);
}
