// CGooplotJumpAttack's unit (tools/tu_map.py): the attack's start check (fn_71005944e8) and update
// (fn_71005951fc). The check needs the owner (+8) grounded (fn_7100d7bea0), its AI component (+0x240)
// flag at +0x121e and a landing point (fn_710059462c); a Gooplot with jumps left (+0x147f8) whose
// character class (+0x1610) is in mode 1 then also needs the Gooshocker check (fn_710059edf8) to fail.
// The update waits in state 0 until the lazily created manager (+0x138, fn_710059d7e4) lets the owner
// jump and the jump has lasted longer than +0x7c without a target, then goes to state 1; in state 1 a
// set flag (+0x60) moves it to state 2 (fn_7100594d5c). The start (fn_7100594c08) records a jump time
// of 0 for the owner (fn_7100595e28), takes two tunable words, finds the landing point, stores the
// owner's position in the attack and its AI component (+0x1489c, with the owner's x angle), lets a
// Gooshocker AI know (fn_710059f058) and enters state 0. The copy assignment (fn_7100596304) copies the
// CAttack part and the plain fields as blocks, shares the listener's (+0x38) counted reference to its
// owner's weak handle unless the attack is assigned to itself, and copies the six words at +0x64 one
// by one.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/UnkZeroVector3.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAttack.h"
#include "game/CCharClassGooplotAIComponent.h"
#include "game/CGooplotJumpAttack.h"
#include "game/CGooshockerAIComponent.h"
#include "game/UnkActor.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkAttack.h"
#include "game/UnkCallback_kr.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkTU2523.h"
#include "game/UnkTUProperty.h"
#include "game/UnkXformNode.h"
#include "game_s2/UnkSpitAttack.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkGooplotJump_ovb0123;
bool fn_710059d7e4(void* member, UnkActor* owner);
bool fn_710059edf8(ReflectedObject* ai);

struct UnkGooplotClass_ovb0123 {
    u8 pad_0x0[0x6f0];
    s32 mode;  // 0x6f0
};

struct UnkGooplotJumpAI_ovb0123 {
    u8 pad_0x0[0x121e];
    bool field_0x121e;
    u8 pad_0x121f[0x1610 - 0x121f];
    ReflectedObject* char_class;  // 0x1610
    u8 pad_0x1618[0x147f8 - 0x1618];
    s32 jumps;  // 0x147f8
};

struct UnkGooplotJumpTarget_ovb0123 {
    u8 pad_0x0[0x10];
    void* field_0x10;
};

struct UnkGooplotJumpTargets_ovb0123 {
    u8 pad_0x0[0x680];
    UnkGooplotJumpTarget_ovb0123* field_0x680;
};

struct UnkGooplotJump_ovb0123 {
    void** vtable;
    UnkActor* owner;  // 0x8
    u8 pad_0x10[0x20];
    s32 state;  // 0x30
    u8 pad_0x34[0x24];
    f32 time;  // 0x58
    u8 pad_0x5c[4];
    bool field_0x60;
    u8 pad_0x61[0x1b];
    f32 duration;  // 0x7c
};

static inline UnkGooplotJumpAI_ovb0123* Ai(UnkActor* owner) {
    return static_cast<UnkGooplotJumpAI_ovb0123*>(owner->field_0x240);
}

static inline UnkManager_71726af468* Manager() {
    UnkManager_71726af468* manager = g_unk_71726af468;
    if (!manager) {
        manager = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(manager);
        g_unk_71726af468 = manager;
    }
    return manager;
}

void CGooplotJumpAttack_Update(UnkGooplotJump_ovb0123* self, f32 dt) {
    fn_71003609a8(reinterpret_cast<UnkSpitAttack*>(self), dt);
    switch (self->state) {
    case 0: {
        if (Ai(self->owner)->field_0x121e)
            fn_710059531c(self, 0);
        if (!fn_710059d7e4(Manager()->pad_0x0 + 0x138, self->owner))
            return;
        self->time += dt;
        UnkActor* target = fn_7100d7c990(self->owner);
        auto* targets = static_cast<UnkGooplotJumpTargets_ovb0123*>(target->field_0x2b0);
        if (targets && targets->field_0x680 && targets->field_0x680->field_0x10)
            return;
        if (self->time > self->duration)
            fn_7100594d5c(self, 1);
        return;
    }
    case 1:
        if (self->field_0x60) {
            self->field_0x60 = false;
            fn_7100594d5c(self, 2);
        }
        return;
    }
}

bool CGooplotJumpAttack_CanStart(UnkGooplotJump_ovb0123* self, void* arg, u32 mode) {
    if (!fn_7100360b84(reinterpret_cast<CAttack*>(self), arg, mode))
        return false;
    base::math::CVector3D point = g_unk_710164779c;
    u32 ok = false;
    if (fn_7100d7bea0(self->owner, false) && Ai(self->owner)->field_0x121e &&
        fn_710059462c(reinterpret_cast<UnkGooplotJumpAttack*>(self), &point)) {
        UnkGooplotJumpAI_ovb0123* ai = Ai(self->owner);
        if (!ai) {
            ok = true;
        } else {
            ok = ai->jumps > 0;
            ReflectedObject* cls = ai->char_class;
            auto* gooplot = reinterpret_cast<UnkGooplotClass_ovb0123*>(
                fn_710009d50c(cls->refl_GetDynamicClass(), fn_7100598ca0()) ? cls : nullptr);
            if (gooplot->mode == 1) {
                ReflectedObject* other = static_cast<ReflectedObject*>(self->owner->field_0x240);
                if (other && fn_710009d50c(other->refl_GetDynamicClass(), fn_710059e014()))
                    ok = !fn_710059edf8(other);
            }
        }
    }
    return ok != 0;
}

struct UnkAttackBase;

struct UnkGooplotKeys_ovb0123 {
    u8 pad_0x0[0x30];
    u64 jump_time;  // 0x30
};

struct UnkGooplotRecords_ovb0123;
void fn_7100595e28(UnkGooplotRecords_ovb0123* self, const u64* key, f32 value);

struct UnkGooplotTunable_ovb0123 {
    u8 pad_0x0[0x34];
    u32 field_0x34;
    u32 field_0x38;
};

struct UnkGooplotStartAI_ovb0123 {
    u8 pad_0x0[0x1489c];
    base::math::Vector3 position;  // 0x1489c
    f32 angle_x;        // 0x148a8
};

struct UnkGooplotStartOwner_ovb0123 {
    u8 pad_0x0[0x38];
    Transform transform;  // 0x38
    u8 pad_0x94[0x18c];
    UnkGooplotRecords_ovb0123* records;  // 0x220
};

struct UnkGooplotStart_ovb0123 {
    void** vtable;
    UnkGooplotStartOwner_ovb0123* owner;  // 0x8
    u8 pad_0x10[0x50];
    bool field_0x60;
    u8 pad_0x61[3];
    base::math::CVector3D point;  // 0x64
    base::math::Vector3 position;            // 0x70
    u32 field_0x7c;
    u32 field_0x80;
};

void CGooplotJumpAttack_StartJump(UnkGooplotStart_ovb0123* self) {
    fn_71003608ac(reinterpret_cast<UnkAttackBase*>(self));
    {
        auto* records = reinterpret_cast<UnkGooplotRecords_ovb0123*>(
            reinterpret_cast<UnkAnimationComponent*>(self->owner->records)->field_0x80);
        u64 key = g_unk_71726e7000->jump_time;
        fn_7100595e28(records, &key, 0.0f);
    }
    self->field_0x60 = false;
    auto* tunable = reinterpret_cast<UnkGooplotTunable_ovb0123*>(&g_tunable_char_class_gooplot_ai_component);
    self->field_0x7c = tunable->field_0x34;
    self->field_0x80 = tunable->field_0x38;
    fn_710059462c(reinterpret_cast<UnkGooplotJumpAttack*>(self), &self->point);
    UnkActor* owner = reinterpret_cast<UnkActor*>(self->owner);
    self->position = base::math::Vector3(owner->field_0x44, owner->field_0x54, owner->field_0x64);
    if (auto* ai = static_cast<UnkGooplotStartAI_ovb0123*>(owner->field_0x240)) {
        ai->position = base::math::Vector3(owner->field_0x44, owner->field_0x54, owner->field_0x64);
        f32 angle_x = self->owner->transform.GetAngle().x;
        ai->angle_x = angle_x;
        ReflectedObject* other = static_cast<ReflectedObject*>(reinterpret_cast<UnkActor*>(self->owner)->field_0x240);
        if (other && fn_710009d50c(other->refl_GetDynamicClass(), fn_710059e014()))
            fn_710059f058(other);
    }
    fn_7100594d5c(reinterpret_cast<UnkGooplotJump_ovb0123*>(self), 0);
}

struct UnkGooplotListener_ovb0123 {
    virtual ~UnkGooplotListener_ovb0123();
    UnkCallback_kr callback;  // 0x8
    WeakHandle* owner;        // 0x18

    inline UnkGooplotListener_ovb0123& operator=(const UnkGooplotListener_ovb0123& other) {
        callback = other.callback;
        if (this != &other)
            CopyWeakRef(&owner, other.owner);
        return *this;
    }
};

struct UnkGooplotJumpCopy_ovb0123 : CAttack {
    ~UnkGooplotJumpCopy_ovb0123() override;
    UnkGooplotJumpCopy_ovb0123& operator=(const UnkGooplotJumpCopy_ovb0123& other) asm("_Z13fn_7100596304P26UnkGooplotJumpCopy_ovb0123PKS_");
    u64 field_0x28;
    s32 state;  // 0x30
    UnkGooplotListener_ovb0123 listener;  // 0x38
    f32 time;  // 0x58
    u32 field_0x5c;
    bool field_0x60;
    base::math::Vector3 point;     // 0x64
    base::math::Vector3 position;  // 0x70
    f32 duration;  // 0x7c
    u32 field_0x80;
};
static_assert(__builtin_offsetof(UnkGooplotJumpCopy_ovb0123, field_0x80) == 0x80, "layout");

UnkGooplotJumpCopy_ovb0123& UnkGooplotJumpCopy_ovb0123::operator=(const UnkGooplotJumpCopy_ovb0123& other) = default;
