// CCutsceneComponent's unit: what the component does as its cutscene goes on: when it starts, when it changes take
// (the cutscene follows the component's actor), when the next component's cutscene can be readied, and when it ends
// (the actors and listeners are told, some cutscenes leave the player in a given place, the next one is played).
// Inferred names, layouts and comments are unchecked unless marked.
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/Vector3.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAnimationComponent.h"
#include "game/CBossAIComponent.h"
#include "game/CCameraComponent.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/CCutsceneComponent.h"
#include "game/UnkActionSend.h"
#include "game/UnkActor.h"
#include "game/UnkCutscenePlayer.h"
#include "game/UnkGameManager.h"
#include "game/UnkModeFlags.h"
#include "game/UnkTU0.h"
#include "game/UnkTU131.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2661.h"
#include "game/UnkTU2730.h"
#include "game/UnkTU341.h"
#include "game/UnkTU83.h"
#include "game/UnkVec3_cs.h"
#include "game/UnkXformNode.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;
using base::math::Vector3;
using base::reflection::ReflectedObject;

struct UnkCutsceneComponent_l7a7c40;

void fn_71007a7c40(UnkCutsceneComponent_l7a7c40* self);
void fn_710092e83c(void* component);
void fn_71011658a8(void* life);

// What this function reads and sets of the cutscene manager.
struct UnkCutsceneManager_l7a70e8 {
    u8 pad_0x0[0xb13];
    bool field_0xb13;
    bool field_0xb14;
    bool field_0xb15;
    CStrId section;  // 0xb18

    void SetSection(CStrId id) { section = static_cast<const CStrId&>(id); }
};
static_assert(__builtin_offsetof(UnkCutsceneManager_l7a70e8, section) == 0xb18, "layout");

// A take of the cutscene; its first member points at its name.
struct UnkCutsceneTake_l7a70e8 {
    const CStrId* name;  // 0x0
};

struct UnkCutscene_l7a70e8 {
    u8 pad_0x0[0x10];
    s32 state;  // 0x10
    CStrId name;  // 0x18
    u8 pad_0x20[0x110];
    u32 take_count;  // 0x130
    u8 pad_0x134[0x44];
    UnkCutsceneTake_l7a70e8* take;  // 0x178
    u8 pad_0x180[0x340];
    f32 timer;  // 0x4c0
    u8 pad_0x4c4[0x3f];
    bool field_0x503;
    bool field_0x504;
    bool field_0x505;
    u8 pad_0x506[0x1b];
    bool field_0x521;

    bool IsNamed(const char* text) const { return name == CStrId(text, true); }
};
static_assert(__builtin_offsetof(UnkCutscene_l7a70e8, take) == 0x178, "layout");
static_assert(__builtin_offsetof(UnkCutscene_l7a70e8, field_0x521) == 0x521, "layout");

struct UnkCutsceneMovement_l7a70e8 {
    void** vtable;

    void vf_0x1b0(const Vector3* position) {
        reinterpret_cast<void (*)(UnkCutsceneMovement_l7a70e8*, const Vector3*)>(vtable[0x1b0 / 8])(this, position);
    }
    void vf_0x1e8(u32 value) {
        reinterpret_cast<void (*)(UnkCutsceneMovement_l7a70e8*, u32)>(vtable[0x1e8 / 8])(this, value);
    }
    void vf_0x1f0(void* a, const Vector3* value, void* b) {
        reinterpret_cast<void (*)(UnkCutsceneMovement_l7a70e8*, void*, const Vector3*, void*)>(vtable[0x1f0 / 8])(
            this, a, value, b);
    }
};

// An actor the cutscene plays with.
struct UnkCutsceneActor_l7a70e8 {
    void** vtable;
    u8 pad_0x8[0x30];
    Transform transform;  // 0x38
    u8 pad_0x94[0x15c];
    UnkCutsceneMovement_l7a70e8* movement;  // 0x1f0
    u8 pad_0x1f8[0x28];
    void* animation;  // 0x220
    u8 pad_0x228[0xd0];
    void* field_0x2f8;
    u8 pad_0x300[0xc0];
    bool moved;  // 0x3c0

    void SetAngle(const Vector3& angle) {
        transform.SetAngle(angle);
        moved = true;
    }
};
static_assert(__builtin_offsetof(UnkCutsceneActor_l7a70e8, movement) == 0x1f0, "layout");
static_assert(__builtin_offsetof(UnkCutsceneActor_l7a70e8, moved) == 0x3c0, "layout");

// A weak handle's view: the object it points at (null once it is gone).
struct UnkCutsceneActorHandle_l7a70e8 {
    u8 pad_0x0[0x10];
    UnkCutsceneActor_l7a70e8* target;  // 0x10
};

struct UnkCutsceneListener_l7a70e8 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(UnkCutsceneActor_l7a70e8* actor);
};

struct UnkCutsceneCamera_l7a70e8 {
    void** vtable;
    u8 pad_0x8[0x38];
    void* field_0x40;

    void vf_0x98(f32 dt) { reinterpret_cast<void (*)(UnkCutsceneCamera_l7a70e8*, f32)>(vtable[0x98 / 8])(this, dt); }
    void vf_0xa8(f32 dt) { reinterpret_cast<void (*)(UnkCutsceneCamera_l7a70e8*, f32)>(vtable[0xa8 / 8])(this, dt); }
};

struct UnkCutsceneComponent_l7a70e8 {
    void** vtable;
    u8 pad_0x8[0x10];
    UnkActor* owner;  // 0x18
    u8 pad_0x20[0x38];
    u8 offsets[0x78];                              // 0x58: where each take is from the owner (fn_71000cc374)
    base::global::CRntVector<UnkElem_0x88> actors;  // 0xd0
    u8 pad_0xf8[0x28];
    u8 listeners[0x8];     // 0x120: fn_71007a804c gives an element
    u32 listener_count;    // 0x128
    u8 pad_0x12c[0xad];
    bool shows_main_actor;  // 0x1d9
    u8 pad_0x1da[0x6];
    UnkCutsceneActorHandle_l7a70e8* main_actor;  // 0x1e0
    u8 pad_0x1e8[0x10];
    void* next;                     // 0x1f8: the actor whose cutscene follows
    UnkCutscene_l7a70e8* cutscene;  // 0x200
    u8 pad_0x208[0x8];
    bool has_main_actor;  // 0x210
    u8 pad_0x211[0x1];
    bool field_0x212;
    bool field_0x213;
    bool next_ready;  // 0x214
    bool field_0x215;
    bool field_0x216;

    void vf_0x110() { reinterpret_cast<void (*)(UnkCutsceneComponent_l7a70e8*)>(vtable[0x110 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkCutsceneComponent_l7a70e8, listener_count) == 0x128, "layout");
static_assert(__builtin_offsetof(UnkCutsceneComponent_l7a70e8, main_actor) == 0x1e0, "layout");
static_assert(__builtin_offsetof(UnkCutsceneComponent_l7a70e8, field_0x216) == 0x216, "layout");

static inline UnkCutsceneManager_l7a70e8* Manager() {
    return static_cast<UnkCutsceneManager_l7a70e8*>(g_unk_7101d47330);
}

static inline UnkCutsceneActor_l7a70e8* Target(UnkCutsceneActorHandle_l7a70e8* handle) {
    return handle ? handle->target : nullptr;
}

static inline void SetShown(UnkCutsceneActor_l7a70e8* actor, bool shown) {
    fn_71002334fc(reinterpret_cast<UnkStruct_71002334fc*>(actor), shown);
}

// Shows or hides an actor and tells the cutscene manager of its entity.
static inline void Show(UnkCutsceneActor_l7a70e8* actor, bool shown) {
    if (!actor)
        return;
    SetShown(actor, shown);
    ReflectedObject* object = reinterpret_cast<ReflectedObject*>(actor);
    ReflectedObject* entity = fn_710009d50c(object->refl_GetDynamicClass(), fn_7100d70c20()) ? object : nullptr;
    fn_7101198450(g_unk_7101d47330, entity);
}

static inline UnkVec3_cs Add(const UnkVec3_cs& a, const UnkVec3_cs& b) {
    return {a.x + b.x, a.y + b.y, a.z + b.z};
}

static inline void SendText(void* manager, u32 id, const CRntString& text) {
    fn_7101199544(manager, id, const_cast<CRntString*>(&text));
}

// The object registered under a name, looked up with the kind `value`.
static inline UnkWeakTarget* FindNamed(UnkGameManager* manager, const CStrId& name, u32 value) {
    u64 key = name.data->Key();
    alignas(8) u32 kind = value;
    return fn_7100debbc8(manager, &key, &kind);
}

// Runs an entity's update for `dt`.
static inline void Advance(UnkCutsceneActorHandle_l7a70e8* const& handle, f32 dt) {
    fn_7100d7b068(dt, reinterpret_cast<UnkEntityUpd_b0220*>(Target(handle)), false);
    fn_7100d7b1c0(Target(handle), 0, dt);
}

void fn_71007a70e8(UnkCutsceneComponent_l7a70e8* self, UnkCutscene_l7a70e8* cutscene, u32 event) {
    if (self->cutscene != cutscene)
        return;
    switch (event) {
    case 1:
        if (cutscene->name == CStrId("0005meleetutorial", true) && self->cutscene->state != 4 &&
            !Manager()->field_0xb13 && self->cutscene->state != 0)
            self->cutscene->field_0x521 = false;
        else if (self->cutscene->IsNamed("0003firstcomunicationfakeadam"))
            self->cutscene->field_0x521 = false;
        break;
    case 3:
        if (self->next) {
            cutscene->field_0x503 = false;
            auto* next = static_cast<UnkCutsceneComponent_l7a70e8*>(fn_71004067a4(self->next));
            next->cutscene->field_0x504 = false;
            next->cutscene->field_0x505 = false;
            self->next_ready = true;
        }
        break;
    case 4: {
        const CStrId* take = cutscene->take ? cutscene->take->name : &CStrId::Empty();
        void* entry = fn_710106cf74(reinterpret_cast<UnkCutsceneObject_cs*>(cutscene), take);
        const UnkVec3_cs& offset = *fn_71000cc374(
            self->offsets, fn_7101068c80(reinterpret_cast<UnkCutsceneObject_cs*>(self->cutscene), entry));
        UnkActor* owner = self->owner;
        UnkVec3_cs base = {owner->field_0x44, owner->field_0x54, owner->field_0x64};
        fn_710106bcfc(reinterpret_cast<UnkCutsceneObject_cs*>(self->cutscene), Add(base, offset));
        fn_71007a7c40(reinterpret_cast<UnkCutsceneComponent_l7a7c40*>(self));
        if (self->cutscene->IsNamed("0005meleetutorial")) {
            u32 index = 0;
            for (; index < self->cutscene->take_count; ++index) {
                if (self->cutscene->take ==
                    reinterpret_cast<UnkCutsceneTake_l7a70e8*>(fn_710106b284(self->cutscene, index)))
                    break;
            }
            if (index == 4)
                SendText(g_unk_7101d47330, 0x80, CRntString("s010_cave.OnMeleeTutorialInputPressed"));
        }
        break;
    }
    case 2: {
        Manager()->SetSection(g_unk_7172a0bc98);
        fn_7101199818(g_unk_7101d47330, self);
        if (UnkCutsceneActor_l7a70e8* actor = Target(self->main_actor))
            SetShown(actor, true);
        u32 actor_count = self->actors.count;
        for (u32 i = 0; i < actor_count; ++i)
            fn_71007a95f8(reinterpret_cast<UnkCutsceneOwner_A5_b69*>(self), i, false, false, true);
        if (self->has_main_actor)
            Show(Target(self->main_actor), self->shows_main_actor);
        if (!self->field_0x216 && !g_unk_71726bc570->field_0xb8) {
            u32 listener_count = self->listener_count;
            for (u32 i = 0; i < listener_count; ++i)
                reinterpret_cast<UnkCutsceneListener_l7a70e8*>(*fn_71007a804c(self->listeners, i))
                    ->vf_0x20(Target(self->main_actor));
        }

        if (self->cutscene->IsNamed("0005meleetutorial")) {
            if (self->cutscene->state != 4 && !Manager()->field_0xb13 && self->cutscene->state != 0) {
                fn_710092e83c(self->main_actor->target->field_0x2f8);
            } else {
                // Skipped: the enemy of the tutorial goes and the player stands as after it.
                UnkWeakTarget* enemy =
                    FindNamed(g_unk_7101d47310, CStrId("SP_Bigfist_TutoMelee_bigfist", true), g_unk_71727bebb8);
                fn_7100232c68(enemy);
                Vector3 angle(0.0f, 1.57f, 0.0f);
                UnkCutsceneMovement_l7a70e8* movement = self->main_actor->target->movement;
                movement->vf_0x1e8(0);
                movement->vf_0x1f0(nullptr, &angle, nullptr);
                Target(self->main_actor)->SetAngle(angle);
                UnkSendAction(self->main_actor->target->animation, StringCrc64("relax", 5), 0xf4061ff25a2163d6, 2,
                              base::global::timeline::AllLayers().bits);
                fn_7101176a88(static_cast<UnkActorTarget*>(self->main_actor->target->animation), true);
                Advance(self->main_actor, 0.1f);
            }
        } else if (self->cutscene->take_count == 0 && self->cutscene->IsNamed("0004quarantinedoorsopen")) {
            Vector3 position(-1719.4f, 726.6f, 0.0f);
            self->main_actor->target->movement->vf_0x1e8(0);
            self->main_actor->target->movement->vf_0x1b0(&position);
            self->main_actor->target->movement->vf_0x1f0(nullptr, &position, nullptr);
            Advance(self->main_actor, 0.23f);
            auto* camera = static_cast<UnkCutsceneCamera_l7a70e8*>(fn_7100defcec(g_unk_7101d47310));
            Vector3 view(-1550.6f, 10720.0f, 2630.0f);
            fn_71010e530c(reinterpret_cast<char*>(camera), reinterpret_cast<char*>(&view));
            fn_7100145388(camera->field_0x40, &view);
            camera->vf_0x98(0.1f);
            camera->vf_0xa8(0.1f);
        } else if (self->cutscene->IsNamed("0003firstcomunicationfakeadam")) {
            self->cutscene->field_0x521 = false;
            if (UnkActor* player = reinterpret_cast<UnkActor*>(fn_7100dec788(g_unk_7101d47310))) {
                auto* life = static_cast<ReflectedObject*>(player->field_0x1b8);
                if (life && fn_710009d50c(life->refl_GetDynamicClass(), fn_7101161bb4()))
                    fn_71011658a8(life);
            }
        }

        if (self->next) {
            auto* next = static_cast<UnkCutsceneComponent_l7a70e8*>(fn_71004067a4(self->next));
            next->field_0x212 = true;
            fn_71007a8280(next);
            if (self->next_ready) {
                Manager()->field_0xb15 = true;
                fn_7101069138(reinterpret_cast<UnkCutscenePlayer_b43a2*>(next->cutscene), true);
                next->cutscene->timer = self->cutscene->timer;
            }
            self->next_ready = false;
            self->next = nullptr;
        } else {
            Manager()->field_0xb15 = false;
        }
        if (self->field_0x215) {
            self->vf_0x110();
            self->field_0x215 = false;
        }
        break;
    }
    }
}
