// CCharClassShootActivatorHidrogigaComponent unit (tools/tu_map.py unit 1347): the update. It ends a hit once the
// cooldown has passed, fades a value, tints the model by the charge and, for a pending shot, restarts the owner's
// AI and sends the linked part to state 2. Names and layouts are placeholders.
#include "../../../src/game/UnkSmRequest_A5_b73.h"
#include "base/CountedRef.h"
#include "base/UnkDestructors.h"
#include "base/math/CVector4D.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CCharClassShootActivatorHidrogigaComponent.h"
#include "game/CTeamManager/CTunableTeamManager.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkTU437.h"
#include "game/UnkTU883.h"
#include "types.h"

using base::math::CVector4D;

struct UnkShootActivator_ovb0126;
void fn_7100891690(UnkShootActivator_ovb0126* self, f32 dt);  // the base update

struct UnkHydrogigaAI_b57a3;
s32 fn_71005c0f2c(UnkHydrogigaAI_b57a3* self);
f32 fn_71005befec(char* p0);
char* fn_71005befd8(char* p0);
void fn_7100a68480(char* object, bool flag);
char* fn_7100a6777c(char* p0);

struct UnkSteamJetParts_b49;
struct UnkSteamJetPart_b49;
UnkSteamJetPart_b49** fn_71008921a0(UnkSteamJetParts_b49* self, u32 index);

struct UnkCounted_l89754c : base::RefCounted {
    void* object;  // 0x10
};

// A lazily resolved reference: while the state is 1 the source is looked up into the handle.
struct UnkLazyRef_l89754c {
    u8 source[0x28];
    u32 state;
    u32 pad_0x2c;
    base::CountedRef handle;

    void* Object() {
        if (state == 1) {
            {
                base::UnkRefPtrMember fresh = fn_7100353be8(source);
                fn_710031d208(&handle, reinterpret_cast<const base::CountedRef*>(&fresh));
            }
            state = 2;
        }
        auto* counted = static_cast<UnkCounted_l89754c*>(handle.ptr);
        return counted && counted->object ? counted->object : nullptr;
    }
};

// The owner's AI as this component drives it.
struct UnkShooterAI_l89754c {
    u8 pad_0x0[0xb0];
    UnkLazyRef_l89754c target;  // 0xb0
    u8 pad_0xe8[0x168 - 0xe8];
    f32 field_0x168;
};

struct UnkHydrogigaState_l89754c {
    u8 pad_0x0[0x10];
    u32 id;
};

struct UnkHydrogigaAI_l89754c {
    void** vtable;
    u8 pad_0x8[0x149c4 - 0x8];
    u32 field_0x149c4;
    u8 pad_0x149c8[0x14cb8 - 0x149c8];
    UnkHydrogigaState_l89754c* field_0x14cb8;

    const base::reflection::CType* vf_0x0() {
        return reinterpret_cast<const base::reflection::CType* (*)(UnkHydrogigaAI_l89754c*)>(vtable[0])(this);
    }
};

struct UnkHydrogigaActor_l89754c {
    u8 pad_0x0[0x240];
    UnkHydrogigaAI_l89754c* ai;  // 0x240
};

struct UnkHydrogigaHolder_l89754c {
    u8 pad_0x0[0x10];
    UnkHydrogigaActor_l89754c* actor;  // 0x10
};

struct UnkHydrogigaRegistry_l89754c {
    u8 pad_0x0[0x100];
    UnkHydrogigaHolder_l89754c* hydrogiga;  // 0x100
};

struct UnkShot_l89754c {
    void** vtable;

    void SetScale(f32 scale) { reinterpret_cast<void (*)(UnkShot_l89754c*, f32)>(vtable[0x168 / 8])(this, scale); }
};

struct UnkHydrogigaModelTint_l89754c {
    u8 pad_0x0[0x30];
    CVector4D* color;  // 0x30
};

struct UnkHydrogigaModel_l89754c {
    u8 pad_0x0[0x14c];
    CVector4D color;  // 0x14c
    u8 pad_0x15c[0x1f0 - 0x15c];
    UnkHydrogigaModelTint_l89754c* tint;  // 0x1f0
};

struct UnkHydrogigaShooter_l89754c {
    u8 pad_0x0[0x30];
    u64 owner;  // 0x30
    u8 pad_0x38[0x3d8 - 0x38];
    u8 shots[0x8];   // 0x3d8
    u32 shot_count;  // 0x3e0
    u8 pad_0x3e4[0x448 - 0x3e4];
    UnkHydrogigaModel_l89754c* model;  // 0x448
    u8 pad_0x450[0x4b0 - 0x450];
    f32 field_0x4b0;
    u8 pad_0x4b4[0x8];
    f32 field_0x4bc;
    u8 pad_0x4c0[0x588 - 0x4c0];
    UnkLazyRef_l89754c target;  // 0x588
    u8 pad_0x5c0[0x8];
    UnkLazyRef_l89754c part;  // 0x5c8
    bool shot_pending;        // 0x600
    bool hit;                 // 0x601
    u8 pad_0x602[0x1];
    bool tinted;   // 0x603
    f32 value;     // 0x604
    f32 from;      // 0x608
    f32 to;        // 0x60c
    f32 duration;  // 0x610
    f32 time;      // 0x614
};
static_assert(__builtin_offsetof(UnkHydrogigaShooter_l89754c, part) == 0x5c8, "layout");
static_assert(__builtin_offsetof(UnkHydrogigaShooter_l89754c, time) == 0x614, "layout");

static inline UnkHydrogigaRegistry_l89754c* Registry() {
    if (!g_unk_71726b2398) {
        char* instance = static_cast<char*>(AllocateObject(0x108, 0x3f));
        fn_71011a664c(instance);
        g_unk_71726b2398 = instance;
    }
    return reinterpret_cast<UnkHydrogigaRegistry_l89754c*>(g_unk_71726b2398);
}

static inline UnkHydrogigaAI_l89754c* Component() {
    UnkHydrogigaHolder_l89754c* holder = Registry()->hydrogiga;
    return holder && holder->actor ? holder->actor->ai : nullptr;
}

static inline UnkShooterAI_l89754c* OwnerAI(UnkHydrogigaShooter_l89754c* self) {
    return reinterpret_cast<UnkShooterAI_l89754c*>(fn_71005c1008(self->owner));
}

static inline f32 RecoveryTime(UnkHydrogigaAI_l89754c* ai) {
    return fn_71005befec(reinterpret_cast<char*>(ai)) < 0.5f ? 6.0f : 3.0f;
}

static inline void StopTargetAttack(UnkHydrogigaShooter_l89754c* self) {
    if (self->target.Object()) {
        if (char* target = fn_71005c1008(reinterpret_cast<u64>(self->target.Object())))
            fn_7100a6777c(target);
    }
}

static inline void Fade(UnkHydrogigaShooter_l89754c* self, f32 dt) {
    self->time += dt;
    if (self->time < self->duration) {
        f32 t = self->time / self->duration;
        t = !(t >= 1.0f) ? t : 1.0f;
        self->value = self->from + t * (self->to - self->from);
    } else {
        self->value = self->to;
    }
}

static inline void Tint(UnkHydrogigaShooter_l89754c* self) {
    f32 charge = self->field_0x4bc / self->field_0x4b0;
    f32 red, green;
    f32 blue = 0.0f;
    if (charge > 0.0f) {
        f32 c = !(charge >= 1.0f) ? charge : 1.0f;
        if (c <= 0.5f) {
            red = c * 2.0f;
            green = 1.0f;
        } else {
            red = 1.0f;
            green = 1.0f - (c - 0.5f) * 2.0f;
        }
    } else {
        red = blue;
        green = 1.0f;
    }
    f32 value = self->value;
    f32 k = value * (value * (value * value));
    UnkHydrogigaModel_l89754c* model = self->model;
    CVector4D color = {red * k, green * k, k * blue, 1.0f};
    fn_710007b518(&model->color, &color);
    if (model->tint)
        *model->tint->color = color;
}

void fn_710089754c(UnkHydrogigaShooter_l89754c* self, f32 dt) {
    fn_7100891690(reinterpret_cast<UnkShootActivator_ovb0126*>(self), dt);

    bool is_hydrogiga = false;
    UnkHydrogigaAI_l89754c* ai = nullptr;
    if (UnkHydrogigaAI_l89754c* component = Component()) {
        is_hydrogiga = fn_710009d50c(component->vf_0x0(), fn_71005ba098());
        ai = is_hydrogiga ? component : nullptr;
    }
    if (is_hydrogiga && self->hit) {
        f32 elapsed = self->field_0x4b0 - self->field_0x4bc;
        f32 limit = fn_71005befec(reinterpret_cast<char*>(ai)) < 0.5f ? 0.3f : 1.0f;
        if (elapsed >= limit || self->field_0x4bc <= 0.0f) {
            self->hit = false;
            if (UnkShooterAI_l89754c* owner_ai = OwnerAI(self)) {
                owner_ai->field_0x168 = RecoveryTime(ai);
                fn_7100a68480(reinterpret_cast<char*>(owner_ai), false);
                StopTargetAttack(self);
            }
        }
    }

    Fade(self, dt);

    if (self->tinted)
        Tint(self);

    if (UnkShooterAI_l89754c* owner_ai = OwnerAI(self))
        owner_ai->target.Object();

    if (!is_hydrogiga || !self->shot_pending)
        return;
    if (!(reinterpret_cast<u64>(fn_71005befd8(reinterpret_cast<char*>(ai))) & 1) ||
        static_cast<u32>(fn_71005c0f2c(reinterpret_cast<UnkHydrogigaAI_b57a3*>(ai))) <= 1) {
        if (ai->field_0x14cb8 && ai->field_0x14cb8->id == 2)
            ai->field_0x149c4 = 0;
        if (UnkShooterAI_l89754c* owner_ai = OwnerAI(self)) {
            owner_ai->field_0x168 = RecoveryTime(ai);
            fn_7100a68480(reinterpret_cast<char*>(owner_ai), true);
            self->shot_pending = false;
            for (u32 i = 0; i < self->shot_count; ++i) {
                auto* shot = reinterpret_cast<UnkShot_l89754c*>(
                    *fn_71008921a0(reinterpret_cast<UnkSteamJetParts_b49*>(self->shots), i));
                shot->SetScale(1.0f);
            }
            StopTargetAttack(self);
        }
    }
    if (self->part.Object()) {
        if (auto* part = reinterpret_cast<UnkSmOwner_A5_b73<0x40>*>(fn_7100897b0c(self->part.Object())))
            RequestState_A5_b73<4, 5>(&part->machine, 2);
    }
}
