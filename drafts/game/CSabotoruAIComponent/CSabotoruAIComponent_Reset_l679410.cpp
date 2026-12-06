// CSabotoruAIComponent's unit (tools/tu_map.py unit 1001): fn_7100679410, run when the state at +0x14778 is 1 or
// on request. It checks the sub-area records at the actor's position against the manager, then puts the
// component back to its idle state: unlocks the linked door, clears the movement, resets the owner's transform
// and flags, and sends the animation track an action. Names and layouts are placeholders.
#include "../../../src/game_s2/UnkSpitSend.h"
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CBossAIComponent.h"
#include "game/CDoorShieldLifeComponent.h"
#include "game/CEnemyMovement.h"
#include "game/CModelUpdaterComponent.h"
#include "game/CSabotoruAIComponent.h"
#include "game/UnkEffectParams_b0117.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU2702.h"
#include "game/UnkTU367.h"
#include "game/behaviortree/CSetAnimDependsOnDirAction.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

struct UnkSabotoruSelf_l679410;
struct UnkObjMgrB_b189;
struct UnkRecB_b189;
struct UnkObjB_b189;
struct UnkNode_710023307c;
struct UnkXformRecord_710023307c;

void fn_71006786ec(UnkSabotoruSelf_l679410* self);
void fn_710023307c(UnkNode_710023307c* self, const UnkXformRecord_710023307c* src, bool notify);
bool fn_7100ee2bd8(UnkObjMgrB_b189* self, base::global::CRntVector<UnkRecB_b189*>* out, const base::math::CVector2D* pos,
                   u32 mask, UnkObjB_b189* skip);
struct UnkGroupIds {
    u8 pad_0x0[0x1bc];
    f32 field_0x1bc;
};
extern UnkGroupIds g_unk_717272fd38;
extern char g_unk_710164a4e8[];
extern char g_unk_710164a4f0[];

struct UnkSabMgrRef_l679410 {
    u64 field_0x0;
};

// The sub-area manager (created on first use), seen through the one pointer this function reads.
struct UnkSabMgr_l679410 {
    u8 pad_0x0[0x3f0];
    UnkSabMgrRef_l679410* field_0x3f0;
};

static UnkSabMgr_l679410* GetSubAreaManager() {
    void* manager = g_unk_7101d47360;
    if (!manager) {
        manager = AllocateObject(0xae8, 0x3f);
        fn_7100ee1f34(manager);
        g_unk_7101d47360 = static_cast<UnkManager*>(manager);
    }
    return static_cast<UnkSabMgr_l679410*>(manager);
}

struct UnkSabRec_l679410 {
    u64 field_0x0;
};

struct UnkSabMove_l679410 {
    void** vtable;
    u8 pad_0x8[0xf1];
    u8 field_0xf9;
};

struct UnkSabLinkOwner_l679410 {
    u8 pad_0x0[0x10];
    u8 pad_0x10[0x3a8];
    u8 link[8];  // 0x3b8
};

struct UnkSabSpawnComp_l679410 {
    void** vtable;
    u8 pad_0x8[0x3b0];
    u8 link[8];  // 0x3b8

    const base::reflection::CClass* vf_0x0() {
        return reinterpret_cast<const base::reflection::CClass* (*)(UnkSabSpawnComp_l679410*)>(vtable[0])(this);
    }
};

struct UnkSabSpawnHolder_l679410 {
    u8 pad_0x0[0x10];
    UnkSabSpawnComp_l679410* component;
};

struct UnkSabState_l679410 {
    void** vtable;

    void SetSpeed(f32 v) { reinterpret_cast<void (*)(UnkSabState_l679410*, f32)>(vtable[0x170 / 8])(this, v); }
    void SetEnabled(f32 v, bool on) {
        reinterpret_cast<void (*)(UnkSabState_l679410*, bool, f32)>(vtable[0x168 / 8])(this, on, v);
    }
};

struct UnkSabOwner_l679410 {
    u8 pad_0x0[0x44];
    f32 field_0x44;
    u8 pad_0x48[0xc];
    f32 field_0x54;
    u8 pad_0x58[0xc];
    f32 field_0x64;
    u8 pad_0x68[0x1b8 - 0x68];
    UnkSabState_l679410* field_0x1b8;
    u8 pad_0x1c0[0x1f0 - 0x1c0];
    UnkSabMove_l679410* field_0x1f0;
    u8 pad_0x1f8[0x220 - 0x1f8];
    void* field_0x220;
    UnkFlagTarget* field_0x228;
    u8 pad_0x230[0x10];
    void* field_0x240;
    u8 pad_0x248[0x398 - 0x248];
    UnkSabSpawnHolder_l679410* field_0x398;
    u8 pad_0x3a0[0x10];
    bool field_0x3b0;
    u8 pad_0x3b1[0xf];
    bool field_0x3c0;
};
static_assert(__builtin_offsetof(UnkSabOwner_l679410, field_0x3c0) == 0x3c0, "owner layout");
static_assert(__builtin_offsetof(UnkSabOwner_l679410, field_0x398) == 0x398, "owner layout");

struct UnkSabotoruSelf_l679410 {
    void** vtable;
    u8 pad_0x8[0x28];
    UnkSabOwner_l679410* owner;  // 0x30
    u8 pad_0x38[6];
    bool field_0x3e;
    u8 pad_0x3f[0x146e8 - 0x3f];
    bool field_0x146e8;
    u8 pad_0x146e9[0x14710 - 0x146e9];
    u8 field_0x14710[0x68];
    s32 field_0x14778;

    void vf_0x3d8() { reinterpret_cast<void (*)(UnkSabotoruSelf_l679410*)>(vtable[0x3d8 / 8])(this); }
};
static_assert(__builtin_offsetof(UnkSabotoruSelf_l679410, field_0x14778) == 0x14778, "self layout");

void fn_7100679410(base::reflection::ReflectedObject* ai, u32 value) {
    UnkSabotoruSelf_l679410* self = reinterpret_cast<UnkSabotoruSelf_l679410*>(ai);
    bool run = self->field_0x14778 == 1 || (value & 1);
    if (!run)
        return;

    base::math::CVector3D actorPos = {self->owner->field_0x44, self->owner->field_0x54, self->owner->field_0x64};
    if (GetSubAreaManager()->field_0x3f0) {
        bool clear = true;
        {
            base::global::CRntVector<UnkRecB_b189*> records(0xf);
            base::math::CVector2D pos;
            UnkSabMgr_l679410* manager = GetSubAreaManager();
            fn_710007b430(&pos, &actorPos);
            if (fn_7100ee2bd8(reinterpret_cast<UnkObjMgrB_b189*>(manager), &records, &pos, 4, nullptr) && records.count) {
                for (u32 i = 0; i < records.count; ++i) {
                    UnkSabRec_l679410* rec = reinterpret_cast<UnkSabRec_l679410*>(records.data[i]);
                    if (rec->field_0x0 == GetSubAreaManager()->field_0x3f0->field_0x0) {
                        clear = false;
                        break;
                    }
                }
            }
            records.Free();
        }
        if (!clear)
            return;
    }

    self->field_0x14778 = 0;
    fn_71010fa790(self->owner->field_0x240);
    self->owner->field_0x1b8->SetSpeed(g_unk_717272fd38.field_0x1bc);
    self->owner->field_0x1b8->SetEnabled(g_unk_717272fd38.field_0x1bc, true);
    self->field_0x3e = false;
    fn_71006786ec(self);

    if (UnkSabSpawnHolder_l679410* spawn = self->owner->field_0x398) {
        if (UnkSabSpawnComp_l679410* point = spawn->component) {
            if (fn_710009d50c(point->vf_0x0(), fn_7100a1b7b4())) {
                UnkZiplineLink_b49* link = reinterpret_cast<UnkZiplineLink_b49*>(point->link);
                WeakHandle* handle = *reinterpret_cast<WeakHandle**>(fn_71003b0c4c(link));
                if (handle && handle->target) {
                    handle = *reinterpret_cast<WeakHandle**>(fn_71003b0c4c(link));
                    UnkDoorLock* door;
                    if (handle)
                        door = fn_71002af860(handle->target);
                    else
                        door = fn_71002af860(nullptr);
                    if (door) {
                        fn_71008db24c(door, nullptr);
                        fn_71008db440(door, nullptr);
                    }
                }
            }
        }
    }

    if (UnkSabMove_l679410* movement = self->owner->field_0x1f0) {
        if (fn_710009d50c(reinterpret_cast<const base::reflection::CClass* (*)(void*)>(movement->vtable[0])(movement),
                          fn_71010c74e0())) {
            UnkEffectParams_b0117 effect;
            effect.field_0xc = 0;
            effect.field_0x14 = 0;
            __builtin_memset(effect.field_0x18, 0, 13);
            __builtin_memset(effect.field_0x28, 0, 13);
            effect.vtable = g_unk_7101a24db8 + 2;
            effect.field_0x3d = 0;
            effect.field_0x3f = 0;
            effect.field_0x41 = 0;
            effect.field_0x52 = 0;
            __builtin_memset(effect.field_0x44, 0, 13);
            effect.field_0x38 = 1;
            fn_71010c7e6c(reinterpret_cast<UnkEffectSink*>(movement), &effect, 1);
            if (movement->field_0xf9) {
                movement->field_0xf9 = 0;
                reinterpret_cast<void (*)(UnkSabMove_l679410*)>(movement->vtable[0x260 / 8])(movement);
            }
        }
    }

    UnkSabOwner_l679410* owner = self->owner;
    fn_710023307c(reinterpret_cast<UnkNode_710023307c*>(owner),
                  reinterpret_cast<const UnkXformRecord_710023307c*>(self->field_0x14710), true);
    owner->field_0x3c0 = true;
    owner->field_0x3b0 = true;
    self->vf_0x3d8();
    self->field_0x146e8 = false;

    if (UnkFlagTarget* flags = self->owner->field_0x228) {
        fn_7101172780(flags, g_unk_710164a4e8);
        fn_7101172764(flags, g_unk_710164a4f0);
    }
    if (void* track = self->owner->field_0x220) {
        base::reflection::refl_EmitU32(track, 0xe2ea001660c8ac66, 0xf4061ff25a2163d6, 3, &g_action_blend_time_default,
                                       &g_anim_time_ref_start);
    }
}
