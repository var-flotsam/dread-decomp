// Unit 2553 (CGameManager::CTunableGameManager): attaches the game manager to the entity its id at +0x550 names:
// finds it, keeps a weak handle to its component, and either moves the first handle's object to it (with an
// optional drop to the floor) and sends it an animation action, or runs the attach callbacks. Names and layouts
// are placeholders.
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflStatics.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/UnkCallback_kr.h"
#include "game/UnkGameManager.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU0.h"
#include "game/UnkTU1730.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU2656.h"
#include "game/UnkTU2730.h"
#include "game/UnkTU341.h"
#include "game_s2/UnkRefPtr.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector3D;
using base::reflection::ReflectedObject;
using base::reflection::UnkReflTypeIdArg;

struct UnkMovement_71010d08d4;
struct UnkMovementVec_71010d08d4;
void fn_71010d08d4(UnkMovement_71010d08d4*, const UnkMovementVec_71010d08d4*, bool);
void fn_71007aa604(void* component);
void fn_71007aa7e4(void* target);
void fn_71007aa7d0(void* target);
void* fn_7100d78508(void* target);
void fn_7100e0620c();
UnkWeakTarget* fn_71007e4924(void* owner);

struct UnkSubAreaMgr_lded93c {
    u8 pad_0x0[0x10c];
    s32 field_0x10c;
};

// The object a handle holds: it moves with two virtual calls.
struct UnkHandleTarget_lded93c {
    virtual void vf_0x0(); virtual void vf_0x8(); virtual void vf_0x10(); virtual void vf_0x18(); virtual void vf_0x20(); virtual void vf_0x28(); virtual void vf_0x30(); virtual void vf_0x38(); virtual void vf_0x40(); virtual void vf_0x48(); virtual void vf_0x50(); virtual void vf_0x58(); virtual void vf_0x60(); virtual void vf_0x68(); virtual void vf_0x70(); virtual void vf_0x78(); virtual void vf_0x80(); virtual void vf_0x88(); virtual void vf_0x90(); virtual void vf_0x98(); virtual void vf_0xa0(); virtual void vf_0xa8(); virtual void vf_0xb0(); virtual void vf_0xb8(); virtual void vf_0xc0(); virtual void vf_0xc8();
    virtual void vf_0xd0(const CVector3D* position, bool flag);
    virtual void vf_0xd8(const CVector3D* rotation, bool flag);
    u8 pad_0x8[0x64 - 0x8];
    f32 field_0x64;
};

struct UnkHandle_lded93c {
    u8 pad_0x0[0x10];
    UnkHandleTarget_lded93c* target;
};

struct UnkFollowed_lded93c {
    u8 pad_0x0[0x44];
    f32 field_0x44;
    u8 pad_0x48[0x54 - 0x48];
    f32 field_0x54;
};

struct UnkAttachComponent_lded93c {
    u8 pad_0x0[0x216];
    u8 field_0x216;
};

// A collision hit (0x48 bytes): two references, an id and the point at +0x14.
struct UnkHit_lded93c {
    UnkRefPtr slot_a;
    UnkRefPtr slot_b;
    u32 field_0x10[13];
    UnkHit_lded93c() {
        field_0x10[0] = 0xffffffff;
        for (u32 i = 1; i < 13; i++)
            field_0x10[i] = 0;
    }
    const CVector3D& Point() const { return *reinterpret_cast<const CVector3D*>(&field_0x10[1]); }
};

struct UnkFollowManager_lded93c {
    u8 pad_0x0[0x4a1];
    bool field_0x4a1;
    bool field_0x4a2;
    bool field_0x4a3;
    bool field_0x4a4;
    bool field_0x4a5;
    bool field_0x4a6;
    bool field_0x4a7;
    WeakHandle* field_0x4a8;
    u8 pad_0x4b0[0x550 - 0x4b0];
    CStrId field_0x550;
    CStrId field_0x558;
    u8 pad_0x560[0x568 - 0x560];
    f32 field_0x568;
    f32 field_0x56c;
    u8 pad_0x570[0x5c8 - 0x570];
    bool field_0x5c8;
    u8 pad_0x5c9[7];
    base::global::CRntString field_0x5d0;
    u64 field_0x600;
    u8 pad_0x608[0x1040 - 0x608];
    u8 field_0x1040[1];
    u8 pad_0x1041[0x29b8 - 0x1041];
    UnkHandle_lded93c* field_0x29b8;
};
static_assert(__builtin_offsetof(UnkFollowManager_lded93c, field_0x600) == 0x600, "layout");
static_assert(__builtin_offsetof(UnkFollowManager_lded93c, field_0x29b8) == 0x29b8, "layout");

static inline UnkHandleTarget_lded93c* TargetOf(UnkHandle_lded93c* handle) {
    return handle ? handle->target : nullptr;
}

void fn_7100ded93c(UnkGameManager* manager) {
    auto* self = reinterpret_cast<UnkFollowManager_lded93c*>(manager);
    if (self->field_0x550.data == &g_string_pool->empty)
        return;
    if (self->field_0x4a1) {
        auto* sub = reinterpret_cast<UnkSubAreaMgr_lded93c*>(g_unk_7101d47360);
        if (!sub) {
            sub = static_cast<UnkSubAreaMgr_lded93c*>(AllocateObject(0xae8, 0x3f));
            fn_7100ee1f34(sub);
            g_unk_7101d47360 = reinterpret_cast<UnkManager*>(sub);
        }
        if (sub->field_0x10c != 0)
            return;
    } else {
        if (!self->field_0x4a5)
            return;
        self->field_0x550.Reset();
        base::global::CRntString mode("MAINMENU");
        CRntString_Assign(&self->field_0x5d0, &mode);
        self->field_0x5c8 = true;
        self->field_0x600 = 0x200000000ull;
        return;
    }

    void* found;
    {
        u64 key = self->field_0x550.data->Key();
        u32 kind = g_unk_71727bebb8;
        found = fn_7100deba8c(manager, &key, &kind);
    }
    if (!found)
        return;
    if (!fn_710009d50c(static_cast<ReflectedObject*>(found)->refl_GetDynamicClass(), fn_7100d70c20()))
        return;
    UnkWeakTarget* component = static_cast<UnkWeakTarget*>(fn_71004067a4(found));
    if (component) {
        AssignRef(&self->field_0x4a8, GetWeakHandle(component));
        if (self->field_0x29b8 && self->field_0x29b8->target) {
            if (self->field_0x4a3) {
                auto* entity = static_cast<UnkFollowed_lded93c*>(found);
                f32 zero = 0.0f;
                {
                    base::math::CVector3D origin;
                    origin.x = 0.0f;
                    origin.y = 0.0f;
                    origin.z = 0.0f;
                    fn_7101053850(&self->field_0x1040, reinterpret_cast<UnkVec_710048a194*>(&origin), 0, zero, 1.0f);
                }
                CVector3D position;
                f32 px = entity->field_0x44 + self->field_0x568;
                f32 py = entity->field_0x54 + self->field_0x56c;
                void* tree = static_cast<UnkGameManagerSub_0x608*>(g_unk_7101d47310->field_0x608)->field_0x820;
                position.x = px;
                position.y = py;
                position.z = self->field_0x29b8->target->field_0x64;
                if (self->field_0x4a4) {
                    UnkHit_lded93c hit;
                    CVector3D to = {position.x, position.y + -9.9e12f, position.z};
                    if (fn_7100d5b714(tree, 1, reinterpret_cast<const base::math::Vector3*>(&position),
                                      reinterpret_cast<const base::math::Vector3*>(&to),
                                      reinterpret_cast<UnkFloorRef_ovb0048*>(&hit), true, false, 0.1f)) {
                        position.x = hit.Point().x + zero;
                        position.y = hit.Point().y + 200.0f;
                        position.z = hit.Point().z + zero;
                    }
                }
                UnkHandleTarget_lded93c* moved = TargetOf(self->field_0x29b8);
                void* entity2 = fn_7100d78508(moved);
                if (entity2) {
                    TargetOf(self->field_0x29b8)->vf_0xd0(&position, true);
                    base::math::CVector3D none = {0.0f, 0.0f, 0.0f};
                    fn_71010d08d4(static_cast<UnkMovement_71010d08d4*>(entity2),
                                  reinterpret_cast<const UnkMovementVec_71010d08d4*>(&none), true);
                    UnkWeakTarget* owner = fn_71007e4924(TargetOf(self->field_0x29b8));
                    if (owner) {
                        UnkReflTypeIdArg mode;
                        mode.id = 1;
                        UnkReflTypeIdArg layers;
                        layers.id = base::global::timeline::AllLayers().bits;
                        CAnimationComponent_SendActionToTrack(owner, GameManagerIdTable().field_0x1d78.data->Key(),
                                                              0xf4061ff25a2163d6, &mode,
                                                              &g_action_blend_time_default, &g_anim_time_ref_start,
                                                              &layers);
                    }
                } else {
                    fn_7100232864(reinterpret_cast<UnkEntityState*>(moved), false);
                    self->field_0x29b8->target->vf_0xd0(&position, true);
                    base::math::CVector3D rotation = {0.0f, 1.5707964f, 0.0f};
                    TargetOf(self->field_0x29b8)->vf_0xd8(&rotation, true);
                    fn_7100232864(reinterpret_cast<UnkEntityState*>(TargetOf(self->field_0x29b8)), true);
                }
                self->field_0x4a3 = false;
                return;
            }
            if (self->field_0x4a2)
                fn_71007aa604(component);
            if (self->field_0x558.data != &g_string_pool->empty)
                fn_7100000790(self->field_0x558.Text(), g_empty_text, false);
            if (self->field_0x4a6)
                fn_71007aa7e4(component);
            if (self->field_0x4a7)
                reinterpret_cast<UnkAttachComponent_lded93c*>(component)->field_0x216 = 1;
            fn_71007aa7d0(component);
            base::math::CVector3D color = {0.0f, 0.0f, 0.0f};
            fn_7101053c14(&self->field_0x1040, 0.032869f, 1.0f, &color, 1.0f);
            UnkCallback_kr callback = {manager, fn_7100e0620c};
            fn_71011995c0(g_unk_7101d47330, callback);
        }
    }
    self->field_0x4a1 = false;
}
