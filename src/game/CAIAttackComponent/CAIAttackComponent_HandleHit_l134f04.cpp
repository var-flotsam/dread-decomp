// CAIAttackComponent unit (tools/tu_map.py unit 2705): a hit on a target. While the target slides through a
// floor tunnel, a hit is refused (6) when the owner's collision is among what the target's shape touches. A
// landed hit (1) is passed on to the attack, the AI and the weapon.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/timeline/TLayers.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAIAttackComponent.h"
#include "game/CAbilityShinespark.h"
#include "game/CAttackComponent.h"
#include "game/CCharacterMovement.h"
#include "game/CMeleeComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU341.h"
#include "game/UnkTimelineCalls.h"
#include "game_s2/WeakHandle.h"
#include "reflected/CCharClassIgnoreDamageInFloorSlideTunnelTrack.h"
#include "types.h"

struct UnkActor;
struct UnkEmmyAttack_l56a8d0;
struct UnkHitInfo_l56a8d0;

__attribute__((visibility("hidden"))) extern u64 g_unk_710164cfe0;  // the hit timeline id

struct UnkHitOwner_l134f04;

struct UnkHitComponent_l134f04 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x28];
    UnkHitOwner_l134f04* owner;  // 0x30
};
struct UnkHitEntity_l134f04 {
    u8 pad_0x0[0x10];
    UnkHitComponent_l134f04* component;  // 0x10
};
struct UnkHitHandle_l134f04 : UnkRefObject {
    UnkHitEntity_l134f04* entity;  // 0x10
};

static inline void ReleaseRef_l134f04(UnkRefObject* p) {
    if (p && --p->ref_count == 0)
        p->vf_0x10();
}

// The hits of a collision query (vtable g_unk_7101a23478), up to 8.
#pragma pack(push, 4)
struct UnkHitRecord_l134f04 {
    UnkHitHandle_l134f04* first;
    UnkRefObject* second;
    u8 pad_0x10[0x38];
};
struct UnkHitList_l134f04 {
    void** vtable;
    u32 count;
    u8 storage[8 * sizeof(UnkHitRecord_l134f04)];  // 0xc

    UnkHitList_l134f04() {
        vtable = g_unk_7101a23478 + 2;
        count = 0;
    }
    ~UnkHitList_l134f04() {
        vtable = g_unk_7101a23478 + 2;
        for (u64 i = 0; i < count; i++) {
            ReleaseRef_l134f04(items()[i].second);
            ReleaseRef_l134f04(items()[i].first);
        }
        count = 0;
    }

    UnkHitRecord_l134f04* items() { return reinterpret_cast<UnkHitRecord_l134f04*>(storage); }
    UnkHitRecord_l134f04* begin() { return items(); }
    UnkHitRecord_l134f04* end() { return items() + count; }
};
#pragma pack(pop)
static_assert(sizeof(UnkHitRecord_l134f04) == 0x48, "record");

// The shape fn_7100976588 gives: queried only while it has a +0x158.
struct UnkHitShape_l134f04 {
    u8 pad_0x0[0x158];
    void* field_0x158;
};

struct UnkHitSlideState_l134f04 {
    u8 pad_0x0[0x10];
    s32 state;  // 3: sliding through a floor tunnel
};

struct UnkHitSlide_l134f04 {
    u8 pad_0x0[0x2d08];
    UnkHitSlideState_l134f04* field_0x2d08;
};

struct UnkHitTarget_l134f04 {
    u8 pad_0x0[0x200];
    UnkFlagged* field_0x200;
    UnkHitSlide_l134f04* field_0x208;
    void* field_0x210;
    u8 pad_0x218[0x220 - 0x218];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x2f8 - 0x228];
    UnkMeleeComponent* melee;  // 0x2f8
};

struct UnkHitAttack_l134f04 {
    void** vtable;

    bool vf_0x60(UnkHitTarget_l134f04* target, UnkHitInfo_l56a8d0* hit, void* source) {
        return reinterpret_cast<bool (*)(UnkHitAttack_l134f04*, UnkHitTarget_l134f04*, UnkHitInfo_l56a8d0*, void*)>(
            vtable[0x60 / 8])(this, target, hit, source);
    }
    void vf_0x88(UnkHitTarget_l134f04* target, UnkHitInfo_l56a8d0* hit) {
        reinterpret_cast<void (*)(UnkHitAttack_l134f04*, UnkHitTarget_l134f04*, UnkHitInfo_l56a8d0*)>(
            vtable[0x88 / 8])(this, target, hit);
    }
    void vf_0x90(UnkHitOwner_l134f04* owner, UnkHitTarget_l134f04* target) {
        reinterpret_cast<void (*)(UnkHitAttack_l134f04*, UnkHitOwner_l134f04*, UnkHitTarget_l134f04*)>(
            vtable[0x90 / 8])(this, owner, target);
    }
};

// The owner's AI (+0x240): told before a hit, after one that landed and after one that did not.
struct UnkHitAI_l134f04 {
    void** vtable;

    void Tell(u32 slot, UnkHitTarget_l134f04* target, UnkHitInfo_l56a8d0* hit) {
        reinterpret_cast<void (*)(UnkHitAI_l134f04*, UnkHitTarget_l134f04*, UnkHitInfo_l56a8d0*)>(vtable[slot / 8])(
            this, target, hit);
    }
    void vf_0x2b8(UnkHitTarget_l134f04* target, UnkHitInfo_l56a8d0* hit) { Tell(0x2b8, target, hit); }
    void vf_0x2c0(UnkHitTarget_l134f04* target, UnkHitInfo_l56a8d0* hit) { Tell(0x2c0, target, hit); }
    void vf_0x2c8(UnkHitTarget_l134f04* target, UnkHitInfo_l56a8d0* hit) { Tell(0x2c8, target, hit); }
};

struct UnkHitProjectile_l134f04 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x118 - 0x8];
    bool field_0x118;
};

struct UnkHitMovement_l134f04 : base::reflection::ReflectedObject {
    u8 pad_0x8[0x8];
    UnkHitProjectile_l134f04* definition;  // 0x10
};

struct UnkHitWeapon_l134f04 : UnkHitMovement_l134f04 {
    void** Vtable() { return *reinterpret_cast<void***>(this); }
    void vf_0x280(UnkHitInfo_l56a8d0* hit) {
        reinterpret_cast<void (*)(UnkHitWeapon_l134f04*, UnkHitInfo_l56a8d0*)>(Vtable()[0x280 / 8])(this, hit);
    }
    void vf_0x288(UnkHitTarget_l134f04* target, UnkHitInfo_l56a8d0* hit) {
        reinterpret_cast<void (*)(UnkHitWeapon_l134f04*, UnkHitTarget_l134f04*, UnkHitInfo_l56a8d0*)>(
            Vtable()[0x288 / 8])(this, target, hit);
    }
};

struct UnkHitOwner_l134f04 {
    u8 pad_0x0[0x1f0];
    UnkHitMovement_l134f04* movement;
    u8 pad_0x1f8[0x220 - 0x1f8];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x240 - 0x228];
    UnkHitAI_l134f04* ai;
    u8 pad_0x248[0x2e8 - 0x248];
    UnkTimelineComponent* timeline;
};

struct UnkHitSettings_l134f04 {
    u8 pad_0x0[0xf8];
    bool field_0xf8;
};

struct UnkAIAttackComponent_l134f04 {
    u8 pad_0x0[0x30];
    UnkHitOwner_l134f04* owner;
    u8 pad_0x38[0x1a0 - 0x38];
    UnkHitAttack_l134f04* attack;
    bool field_0x1a8;
    u8 pad_0x1a9[0x340 - 0x1a9];
    UnkHitSettings_l134f04* settings;
};

// Whether the target slides through a floor tunnel, or its animation says to treat it as if it did.
static inline bool IsInTunnel(UnkHitTarget_l134f04* target) {
    UnkHitSlide_l134f04* slide = target->field_0x208;
    if ((slide && slide->field_0x2d08 && slide->field_0x2d08->state == 3) || target->field_0x210)
        return true;
    UnkAnimationComponent* animation = target->animation;
    return animation && fn_710117b348(animation, CCharClassIgnoreDamageInFloorSlideTunnelTrack::refl_GetClass());
}

// The collision component a hit is on, or null.
static inline UnkHitComponent_l134f04* CollisionOf(const UnkHitRecord_l134f04& record) {
    if (!record.first || !record.first->entity)
        return nullptr;
    UnkHitComponent_l134f04* component = record.first->entity->component;
    if (!component || !fn_710009d50c(component->refl_GetDynamicClass(), fn_710085fc44()))
        return nullptr;
    return component;
}

s32 fn_7101134f04(UnkEmmyAttack_l56a8d0* self_, UnkActor* actor, UnkHitInfo_l56a8d0* hit, void* info, void* source) {
    UnkAIAttackComponent_l134f04* self = reinterpret_cast<UnkAIAttackComponent_l134f04*>(self_);
    UnkHitTarget_l134f04* target = reinterpret_cast<UnkHitTarget_l134f04*>(actor);
    bool clear = true;
    if (self->settings->field_0xf8 && IsInTunnel(target)) {
        UnkHitShape_l134f04* shape = reinterpret_cast<UnkHitShape_l134f04*>(fn_7100976588(target->field_0x200));
        if (shape && shape->field_0x158) {
            UnkGameManagerSub_0x608* scene = g_unk_7101d47310->field_0x608;
            UnkTree* tree = scene ? static_cast<UnkTree*>(scene->field_0x820) : nullptr;
            if (tree) {
                UnkHitList_l134f04 hits;
                UnkBvhCollider* collider = reinterpret_cast<UnkBvhCollider*>(shape);
                if (fn_7100d5bfbc(tree, 0x100000, collider, &hits, 0) ||
                    fn_7100d5bfbc(tree, 0x8000000, collider, &hits, 0)) {
                    UnkHitRecord_l134f04* end = hits.end();
                    for (UnkHitRecord_l134f04* record = hits.begin(); record != end; ++record) {
                        UnkHitComponent_l134f04* component = CollisionOf(*record);
                        if (component && component->owner == self->owner)
                            clear = false;
                    }
                }
            }
        }
    }
    if (!clear)
        return 6;
    UnkAnimationComponent* animation = self->owner->animation;
    if (animation && fn_710117b348(animation, fn_7100c0d1d8()) && target->melee && fn_710092b604(target->melee))
        return 6;
    if (self->attack) {
        if (!self->attack->vf_0x60(target, hit, source))
            return 6;
        if (self->attack)
            self->attack->vf_0x88(target, hit);
    }
    UnkHitAI_l134f04* ai = self->owner->ai;
    if (ai)
        ai->vf_0x2b8(target, hit);
    UnkHitMovement_l134f04* movement = self->owner->movement;
    bool told_weapon = false;
    UnkHitWeapon_l134f04* weapon = nullptr;
    if (movement && fn_710009d50c(movement->refl_GetDynamicClass(), fn_7100ac6c48())) {
        weapon = static_cast<UnkHitWeapon_l134f04*>(movement);
        weapon->vf_0x280(hit);
        told_weapon = true;
    }
    s32 result = fn_7101136bb4(reinterpret_cast<UnkAttackComponent_l136bb4*>(self),
                               reinterpret_cast<UnkHitActor_l136bb4*>(target),
                               reinterpret_cast<UnkHitInfo_l136bb4*>(hit), info, static_cast<UnkWeakTarget*>(source));
    if (result != 1) {
        if (ai)
            ai->vf_0x2c8(target, hit);
        return result;
    }
    self->field_0x1a8 = true;
    if (self->attack)
        self->attack->vf_0x90(self->owner, target);
    if (ai)
        ai->vf_0x2c0(target, hit);
    if (told_weapon)
        weapon->vf_0x288(target, hit);
    if (UnkTimelineComponent* timeline = self->owner->timeline) {
        alignas(8) u32 layers = base::global::timeline::AllLayers().bits;
        fn_7100a2cb7c(timeline, &g_unk_710164cfe0, &layers, false, -1.0f);
    }
    if (UnkHitMovement_l134f04* projectile = self->owner->movement) {
        if (fn_710009d50c(projectile->refl_GetDynamicClass(), fn_7100ac2434())) {
            UnkHitProjectile_l134f04* definition = projectile->definition;
            if (definition && fn_710009d50c(definition->refl_GetDynamicClass(), fn_7100ac0730()) &&
                definition->field_0x118)
                fn_7100232c68(self->owner);
        }
    }
    return result;
}
