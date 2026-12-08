// CAbilityGhostAura unit: records the player's position in the trail and, when the player's shape is a
// capsule, passes a copy of it scaled by 0.9 on to fn_710030def0. Names and layouts are placeholders.
#include <new>

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CAbilityGhostAura.h"
#include "game/CCharacterMovement.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkGameManager.h"
#include "game/UnkShape.h"
#include "game/UnkTU2553.h"
#include "game/logic/collision/CCapsuleShape2D.h"
#include "game/logic/collision/CShape.h"
#include "types.h"

// One recorded position, with the distance walked when it was recorded.
struct UnkGhostAuraTrailPoint_l308a90 {
    base::math::Vector3 pos;
    f32 walked;
    bool field_0x10;
    bool field_0x11;

    UnkGhostAuraTrailPoint_l308a90(const base::math::Vector3& pos, f32 walked, bool flag)
        : pos(pos), walked(walked), field_0x10(flag), field_0x11(false) {}
};

using UnkGhostAuraTrail_l308a90 = base::global::CRntVector<UnkGhostAuraTrailPoint_l308a90>;

// The player as this function reads it.
struct UnkGhostAuraPlayer_l30c340 {
    u8 pad_0x0[0x44];
    f32 x;  // 0x44
    u8 pad_0x48[0xc];
    f32 y;  // 0x54
    u8 pad_0x58[0xc];
    f32 z;  // 0x64
    u8 pad_0x68[0x1f8 - 0x68];
    UnkFlagged* movement;  // 0x1f8
    void* field_0x200;
    void* field_0x208;
    u8 pad_0x210[0x2a0 - 0x210];
    UnkCollisionContainer* collision;  // 0x2a0
};

// A 2D collision shape; kind 8 is a capsule.
struct UnkGhostAuraShape_l30c340 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual s32 GetKind();

    u8 pad_0x8[0xa0];
    u32 field_0xa8;
    u32 field_0xac;
    u32 field_0xb0;
    u32 field_0xb4;
    bool field_0xb8;
};

// A capsule shape built on the stack.
struct UnkGhostAuraCapsule_l30c340 {
    void* vtable;
    u8 base[0xa0];  // 0x8
    u32 field_0xa8;
    u32 field_0xac;
    u32 field_0xb0;
    u32 field_0xb4;
    bool field_0xb8;
};

extern char g_unk_7101aa8970[];  // CCapsuleShape2D's vtable
__attribute__((visibility("hidden"))) extern base::global::CStrId g_unk_71726af4b0;

bool fn_710030dda8(UnkSelf_710030c0c0* self, void* a2);
void fn_710030def0(UnkSelf_710030c0c0* self, void* a1, void* a2, void* a3, u32 a4, void* a5, void* a6, f32 f);

// Whether the player has all it needs: both components and its movement.
static inline bool IsReady(const UnkGhostAuraPlayer_l30c340& player, UnkFlagged* movement) {
    return (player.field_0x200 != nullptr) & (player.field_0x208 != nullptr) & (movement != nullptr);
}

// CRntVector's append, growing to the next multiple of the step when full.
static void Append(UnkGhostAuraTrail_l308a90* trail, const UnkGhostAuraTrailPoint_l308a90& value) {
    u32 n = trail->count;
    u32 cap = trail->capacity;
    u32 new_capacity = cap;
    if (cap <= n && trail->step != 0)
        new_capacity = (n / trail->step + 1) * trail->step;
    if ((s32)n >= (s32)new_capacity)
        for (;;) {
        }
    UnkGhostAuraTrailPoint_l308a90* p;
    if (cap < new_capacity) {
        p = static_cast<UnkGhostAuraTrailPoint_l308a90*>(
            trail->allocator->Allocate((u64)new_capacity * sizeof(UnkGhostAuraTrailPoint_l308a90), 8, trail->flags));
        if (trail->data) {
            UnkGhostAuraTrailPoint_l308a90* src = trail->data;
            UnkGhostAuraTrailPoint_l308a90* dst = p;
            for (u32 i = 0; i < trail->count; ++i, ++dst, ++src)
                new (dst) UnkGhostAuraTrailPoint_l308a90(*src);
            trail->allocator->Free(trail->data);
        }
        n = trail->count;
        trail->data = p;
        trail->capacity = new_capacity;
    } else {
        p = trail->data;
    }
    new (&p[n]) UnkGhostAuraTrailPoint_l308a90(value);
    ++trail->count;
}

void fn_710030c340(UnkSelf_710030c0c0* self, u32 a1, void* a2, void* a3, UnkGhostAuraTrail_l308a90* trail, f32 f) {
    trail->count = 0;
    auto* player = reinterpret_cast<UnkGhostAuraPlayer_l30c340*>(fn_7100dec788(g_unk_7101d47310));
    if (player == nullptr)
        return;
    UnkFlagged* movement = player->movement;
    if (!IsReady(*player, movement))
        return;
    base::math::Vector3 pos(player->x, player->y, player->z);
    UnkShape* shape = fn_7100976588(movement);
    if (shape == nullptr)
        return;
    if (fn_710030dda8(self, &pos) && player->collision != nullptr) {
        if (UnkCollisionObject* other = fn_71008640a4(player->collision, &g_unk_71726af4b0))
            shape = reinterpret_cast<UnkShape*>(other);
    }
    auto* source = reinterpret_cast<UnkGhostAuraShape_l30c340*>(shape->field_0x158);
    if (source == nullptr || source->GetKind() != 8)
        return;

    UnkGhostAuraCapsule_l30c340 capsule;
    fn_7100d6c0e4(reinterpret_cast<UnkPolygonCollectionShape_b42a3*>(&capsule),
                  reinterpret_cast<const UnkPolygonCollectionShape_b42a3*>(source));
    capsule.vtable = g_unk_7101aa8970 + 0x10;
    capsule.field_0xa8 = source->field_0xa8;
    capsule.field_0xac = source->field_0xac;
    capsule.field_0xb0 = source->field_0xb0;
    capsule.field_0xb4 = source->field_0xb4;
    capsule.field_0xb8 = source->field_0xb8;
    fn_7100d60184(&capsule, 0.9f);

    bool flag = fn_710030b8b4(self, &pos, nullptr);
    UnkGhostAuraTrailPoint_l308a90 point(pos, 0.0f, flag);
    Append(trail, point);
    fn_710030def0(self, &capsule, &pos, a2, a1, a3, trail, f);
    fn_7100d6006c(&capsule);
}
