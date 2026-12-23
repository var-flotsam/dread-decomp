// UnkTU811 (CEmmyAIComponent's unit): ends the E.M.M.I.'s fight: clears its state and its alerts, counts one more
// defeated E.M.M.I. in the game's blackboard, puts out its effects, grants its item, finds it and the player a spot
// side by side and tells the listeners that it stopped. Names and layouts are placeholders.
#include "base/CountedRef.h"
#include "base/DeferredSet.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityShinespark.h"
#include "game/CAnimationComponent.h"
#include "game/CBlackboard.h"
#include "game/CEnemyMovement.h"
#include "game/CFXComponent.h"
#include "game/CGameLink.h"
#include "game/UnkActor.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkGrabSpot.h"
#include "game/UnkItemProperties.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkModelManager.h"
#include "game/UnkTU1444.h"
#include "game/UnkTU1645.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2739.h"
#include "game/UnkTU365.h"
#include "game/UnkTU39.h"
#include "game/UnkTU811.h"
#include "game/UnkTypedValue.h"
#include "game/UnkVec3Bits.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector2D;
using base::math::CVector3D;

struct UnkAIManager_da92b0;
struct UnkCentralUnit_l773c88;
struct UnkEmmyActor_afc;
struct UnkEmmy_l773c88;
struct UnkSelf_l558394;
void fn_7100540810(UnkEmmyActor_afc* self, bool flag);
void fn_7100558394(UnkSelf_l558394* self);
void fn_7100773c88(UnkCentralUnit_l773c88* unit, UnkEmmy_l773c88* emmy);
f32 fn_7100977c88(void*, char* owner);
void fn_7100da9990(UnkAIManager_da92b0* self, bool a, bool b, bool c);
extern base::global::CStrId g_unk_71726e1fa0 __attribute__((visibility("hidden")));

// The spot on this function's stack.
struct UnkSpot_l557ae4 : UnkGrabSpot {
    f32 field_0x88[2];  // not set here; the stack frame shows that the spot is larger than what is
};
static_assert(sizeof(UnkSpot_l557ae4) == 0x90, "UnkSpot_l557ae4 layout");

// A place the fight can end at: where the actor goes, and the door whose shape the E.M.M.I. must stand in.
struct UnkDoor_l557ae4 {
    u8 pad_0x0[0x1b4];
    bool enabled;  // 0x1b4
};

struct UnkPlace_l557ae4 {
    void* vtable;
    CGameLink<UnkActor> spot;         // 0x8
    CGameLink<UnkDoor_l557ae4> door;  // 0x48
};

struct UnkShape_l557ae4;
struct UnkShapeVtable_l557ae4 {
    void* slots[0x50 / 8];
    bool (*Contains)(UnkShape_l557ae4* self, const CVector2D* point);  // 0x50
};
struct UnkShape_l557ae4 {
    UnkShapeVtable_l557ae4* vtable;
};

struct UnkTrackerView_l557ae4 {
    u8 pad_0x0[0x30];
    UnkShape_l557ae4* shape;  // 0x30
};

struct UnkMovement_l557ae4 {
    void** vtable;

    char* GetBody() { return reinterpret_cast<char* (*)(UnkMovement_l557ae4*)>(vtable[0x2a8 / 8])(this); }
};

struct UnkEnemyMovement_l557ae4 : UnkMovement_l557ae4 {
    u8 pad_0x8[0x17a0 - 0x8];
    u8 event[0x8];  // 0x17a0
};

struct UnkSwitch_l557ae4 {
    void** vtable;

    void vf_0x20(bool on) { reinterpret_cast<void (*)(UnkSwitch_l557ae4*, bool)>(vtable[0x20 / 8])(this, on); }
};

// What the alerts remember of a sighting.
struct UnkSighting_l557ae4 {
    void* object;
    u32 time;  // 0x8
    u8 pad_0xc[0x14];
};

struct UnkAlerts_l557ae4 {
    UnkSwitch_l557ae4 first;
    u8 pad_0x8[0x3b8];
    UnkSighting_l557ae4 sighting;  // 0x3c0
    UnkSighting_l557ae4 saved;     // 0x3e0
    bool active;                   // 0x400
};

struct UnkContext_l557ae4 {
    u8 pad_0x0[0x610];
    bool showsEffects;  // 0x610
};

struct UnkCentralHandle_l557ae4 {
    u8 pad_0x0[0x10];
    UnkCentralUnit_l773c88* unit;  // 0x10
};

struct UnkGameManagerView_l557ae4 {
    u8 pad_0x0[0x1fa8];
    base::DeferredSet<base::DeferredCallback<bool>> onEmmyStop;  // 0x1fa8
};

struct UnkEmmyAI_l557ae4 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkActor* owner;  // 0x30
    u8 pad_0x38[0x14760 - 0x38];
    void* field_0x14760;
    void* field_0x14768;
    u8 pad_0x14770[0x10];
    UnkAlerts_l557ae4 alerts;  // 0x14780
    u8 pad_0x14b88[0x29350 - 0x14b88];
    u8 first_registration[0xc8];   // 0x29350
    u8 second_registration[0xc8];  // 0x29418
    u8 pad_0x294e0[0x29558 - 0x294e0];
    UnkCentralHandle_l557ae4* central;  // 0x29558
    u8 pad_0x29560[0x29ee0 - 0x29560];
    UnkContext_l557ae4* context;  // 0x29ee0
    u8 pad_0x29ee8[0x4];
    u32 field_0x29eec;
    u8 pad_0x29ef0[0x2a368 - 0x29ef0];
    bool notifyOnStop;  // 0x2a368
    bool field_0x2a369;
    u8 pad_0x2a36a[0x2a638 - 0x2a36a];
    base::global::CRntVector<UnkPlace_l557ae4*> places;  // 0x2a638

    const base::reflection::CType* vf_0x0() {
        return reinterpret_cast<const base::reflection::CType* (*)(UnkEmmyAI_l557ae4*)>(vtable[0])(this);
    }
    void vf_0x7d0() { reinterpret_cast<void (*)(UnkEmmyAI_l557ae4*)>(vtable[0x7d0 / 8])(this); }
    void vf_0x830() { reinterpret_cast<void (*)(UnkEmmyAI_l557ae4*)>(vtable[0x830 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkEmmyAI_l557ae4, central) == 0x29558, "UnkEmmyAI_l557ae4 layout");
static_assert(__builtin_offsetof(UnkEmmyAI_l557ae4, places) == 0x2a638, "UnkEmmyAI_l557ae4 layout");

static inline UnkManager_71726af468* AIManager_l557ae4() {
    UnkManager_71726af468* manager = g_unk_71726af468;
    if (!manager) {
        manager = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(manager);
        g_unk_71726af468 = manager;
    }
    return manager;
}

static inline UnkModelManager* ModelManager_l557ae4() {
    UnkModelManager* manager = g_unk_71726b0cd8;
    if (!manager) {
        manager = static_cast<UnkModelManager*>(AllocateObject(0x1e8, 0x3f));
        fn_71011a870c(manager);
        g_unk_71726b0cd8 = manager;
    }
    return manager;
}

// The property's qualified id, built on first use.
static inline CGameBBPropID& Qid(UnkPropertyEx<>& item) {
    CGameBBPropID& qid = ItemQualifiedId(item);
    if (qid.id.data == &g_string_pool->empty)
        fn_7100ae9a10(&qid, ItemSource(item), CStrId::Empty());
    return qid;
}

// Stores the int at `value` under `name` in the section `section` names (unless the blackboard is locked).
static inline void SetSectionInt(CBlackboard* blackboard, const CStrId& section, CGameBBPropID& name, s32* value) {
    if (CBlackboard::CSection* s = fn_71010472e0(blackboard, section)) {
        if (!blackboard->field_0xe8) {
            UnkTypedValue v;
            v.type = base::reflection::ValueType<s32>();
            v.value = value;
            fn_7100332c80(s, reinterpret_cast<UnkPropertyName*>(&name), &v);
        }
    }
}

// The link's target, looked up on first use.
template <class T>
inline T* Resolve_l557ae4(CGameLink<T>& link) {
    if (link.state == 1) {
        {
            UnkRefPtr reference = fn_710023b580(&link.callbacks);
            fn_7100234f78(&link.handle, reinterpret_cast<const base::CountedRef*>(&reference));
        }
        link.state = 2;
    }
    return link.Target();
}

inline UnkVec3Bits Position_l557ae4(const UnkActor* actor) {
    return UnkVec3Bits::CopyBits(actor->field_0x44, actor->field_0x54, actor->field_0x64);
}

// Slot 0xd8: turns the actor.
inline void SetRotation_l557ae4(UnkActor* actor, const CVector3D& angles) {
    reinterpret_cast<void (*)(UnkActor*, const CVector3D*, bool)>(actor->vtable[0xd8 / 8])(actor, &angles, true);
}

void fn_7100557ae4(UnkEmmyAI_l557ae4* self) {
    fn_7100540810(reinterpret_cast<UnkEmmyActor_afc*>(self), true);
    self->field_0x29eec = 1;
    fn_710002fa90(self->second_registration);
    fn_710002fa90(self->first_registration);
    fn_710117ab64(static_cast<UnkAnimationComponent*>(self->owner->field_0x220), false, &g_unk_71726e1fa0);
    fn_7100da9990(reinterpret_cast<UnkAIManager_da92b0*>(AIManager_l557ae4()), false, true, true);
    if (!self->field_0x2a369)
        return;

    base::global::CFilePathStrId explosion("actors/weapons/specialrocket/fx/specialrocket_explosion.bcptl", true);
    fn_71011aa898(ModelManager_l557ae4(), reinterpret_cast<u64*>(&explosion));
    if (self->central && self->central->unit)
        fn_7100773c88(self->central->unit, reinterpret_cast<UnkEmmy_l773c88*>(self->owner));
    self->vf_0x830();

    s32 defeated = 0;
    CBlackboard* blackboard = &g_unk_7101d47310->field_0x968;
    {
        const CStrId& section = GameManagerIdTable().field_0x1150;
        CGameBBPropID& name = Qid(g_unk_71727593f8);
        if (CBlackboard::CSection* s = fn_7101047270(blackboard, section))
            fn_7100395a30(s, &name, &defeated);
    }
    ++defeated;
    {
        const CStrId& section = GameManagerIdTable().field_0x1150;
        CGameBBPropID& name = Qid(g_unk_71727593f8);
        SetSectionInt(blackboard, section, name, &defeated);
    }

    fn_7100544a34(reinterpret_cast<UnkEmmyActor_b55*>(self), reinterpret_cast<char*>(&CStrId::Empty()), true);
    fn_7100540dd0(reinterpret_cast<char*>(self));
    self->field_0x14760 = nullptr;
    self->field_0x14768 = nullptr;

    if (self->alerts.active) {
        self->alerts.active = false;
        if (!fn_710009d50c(self->vf_0x0(), fn_71004fa488()))
            fn_7100552324(reinterpret_cast<UnkEmmyRelaxAI_b59*>(self));
    }
    self->alerts.first.vf_0x20(false);
    const UnkRecord_54715c* current = reinterpret_cast<UnkRecord_54715c*>(&self->alerts.sighting);
    UnkRecord_54715c* saved = reinterpret_cast<UnkRecord_54715c*>(&self->alerts.saved);
    fn_710054715c(saved, current);
    self->alerts.sighting.time = 0;
    self->vf_0x7d0();

    if (self->context->showsEffects) {
        UnkWorld* effects = static_cast<UnkWorld*>(self->owner->field_0x280);
        fn_710114fe8c(effects, 0x7ff940855c402436, 0, 0);
        fn_710114fe8c(effects, 0xe83eac0c8c30776c, 0, 0);
        fn_710114fe8c(effects, 0xaf057066b81fccd4, 0, 0);
    }
    fn_7100558394(reinterpret_cast<UnkSelf_l558394*>(self));

    auto* movement = static_cast<UnkEnemyMovement_l557ae4*>(self->owner->field_0x218);
    if (movement && fn_71010cc3a4(movement) == 4)
        fn_7100974798(reinterpret_cast<UnkUnit1444_Event*>(movement->event), 1);

    auto* player = reinterpret_cast<UnkActor*>(fn_7100defcd4(g_unk_7101d47310));
    auto* player_movement = player ? reinterpret_cast<UnkMovement_l557ae4*>(player->field_0x200) : nullptr;
    char* body = movement ? movement->GetBody() : nullptr;
    if (player_movement && body) {
        const f32 player_speed = fn_7100977c88(player_movement, player_movement->GetBody());
        const f32 speed = fn_7100977c88(movement, body);
        UnkSpot_l557ae4 spot;
        spot.head.point = Position_l557ae4(self->owner);
        for (UnkPlace_l557ae4*& place : self->places) {
            if (!Resolve_l557ae4(place->door) || !Resolve_l557ae4(place->spot) ||
                !Resolve_l557ae4(place->door)->enabled)
                continue;
            auto* tracker = reinterpret_cast<UnkTrackerView_l557ae4*>(fn_710028aca8(Resolve_l557ae4(place->door)));
            if (!tracker || !tracker->shape)
                continue;
            UnkShape_l557ae4* shape = tracker->shape;
            CVector2D point;
            {
                const UnkVec3Bits position = Position_l557ae4(self->owner);
                fn_710007b430(&point, reinterpret_cast<const CVector3D*>(&position));
            }
            if (shape->vtable->Contains(shape, &point)) {
                spot.head.point = Position_l557ae4(Resolve_l557ae4(place->spot));
                break;
            }
        }
        const f32 extra = -1.0f;
        fn_71005084dc(self->owner, &spot, &spot.head.side_b, &spot.head.side_a, speed, player_speed, 300.0f, 100.0f,
                      -250.0f, 2500.0f, false, &extra);
        if (spot.head.found) {
            self->owner->vf_0xd0(reinterpret_cast<const base::math::Vector3*>(&spot.head.side_b), true);
            player->vf_0xd0(reinterpret_cast<const base::math::Vector3*>(&spot.head.side_a), true);
        }
    }
    SetRotation_l557ae4(self->owner, CVector3D{0.0f, 1.5707964f, 0.0f});

    if (self->notifyOnStop) {
        self->notifyOnStop = false;
        const bool value = true;
        fn_71000303c0(&reinterpret_cast<UnkGameManagerView_l557ae4*>(g_unk_7101d47310)->onEmmyStop, &value);
    }
}
