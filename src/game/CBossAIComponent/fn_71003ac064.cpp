// CBossAIComponent unit: the constructor. The behaviour-tree base constructor (fn_710036932c), the
// vtable, then the boss's members from +0x146c8: an empty array, two landmark names, the landmark
// positions, five game links, timers and flags, the life bar (fn_710035d4e0) and an empty string id.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/ErasedValueVector.h"
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/global/CStrId.h"
#include "base/global/UnkTwoStepStrId.h"
#include "game/CBehaviorTreeAIComponent.h"
#include "game/CBossAIComponent.h"
#include "game/UnkTU341.h"
#include "game/UnkTU441.h"
#include "types.h"

using base::global::CStrId;
using base::global::StringPoolEntry;

struct UnkBossGameLinkBase_l3ac064 {
    void** vtable;
    OwnedErasedValueVector callables;
    u32 field_0x30;

    UnkBossGameLinkBase_l3ac064() : vtable(g_unk_7101a20998 + 2), field_0x30(0) {}
};

struct UnkBossGameLink_l3ac064 : UnkBossGameLinkBase_l3ac064 {
    void* owner;

    UnkBossGameLink_l3ac064() {
        vtable = g_unk_7101a20950 + 2;
        owner = nullptr;
    }
};
static_assert(sizeof(UnkBossGameLink_l3ac064) == 0x40, "layout");

struct UnkBossAI_l3ac064 {
    void** vtable;
    u8 pad_0x8[0x146c8 - 0x8];
    base::global::CRntVector<void*> field_0x146c8;
    CStrId landmark_id_0;                         // 0x146f0
    CStrId landmark_id_1;
    f32 fArenaLimitDist;                          // 0x14700
    bool landmark_found_0;                        // 0x14704
    base::math::CVector3D landmark_pos_0;
    bool landmark_found_1;
    base::math::CVector3D landmark_pos_1;
    f32 near_limit_time;                          // 0x14724
    UnkBossGameLink_l3ac064 wpBossCamera;         // 0x14728
    UnkBossGameLink_l3ac064 wpBossCameraFloorLandmark;
    UnkBossGameLink_l3ac064 wpBossCameraCeilingLandmark;
    bool field_0x147e8;
    bool field_0x147e9;
    f32 field_0x147ec;
    f32 field_0x147f0;
    bool field_0x147f4;
    u64 field_0x147f8;
    u32 field_0x14800;
    s32 field_0x14804;
    bool field_0x14808;
    f32 field_0x1480c;
    u32 field_0x14810;
    u32 field_0x14814;
    u8 pad_0x14818[0x148d8 - 0x14818];
    bool field_0x148d8;
    f32 field_0x148dc;
    bool field_0x148e0;
    u32 field_0x148e4;
    u32 field_0x148e8;
    u8 pad_0x148ec[0x4];
    u8 life_bar[0x18];                         // 0x148f0
    void* field_0x14908;
    UnkBossGameLink_l3ac064 wpStartCombatCheckpointStartPoint;    // 0x14910
    UnkEmptyStrId id;                 // 0x14950
    UnkBossGameLink_l3ac064 wpDeadCheckpointStartPoint;    // 0x14958
    bool bSaveGameOnAfterDead;
};
static_assert(__builtin_offsetof(UnkBossAI_l3ac064, near_limit_time) == 0x14724, "layout");
static_assert(__builtin_offsetof(UnkBossAI_l3ac064, field_0x14808) == 0x14808, "layout");
static_assert(__builtin_offsetof(UnkBossAI_l3ac064, life_bar) == 0x148f0, "layout");
static_assert(__builtin_offsetof(UnkBossAI_l3ac064, bSaveGameOnAfterDead) == 0x14998, "layout");

void fn_71003ac064(UnkBossAI_l3ac064* self) {
    fn_710036932c(reinterpret_cast<UnkComponent_71004076e4*>(self));
    self->vtable = g_unk_7101a29438 + 2;
    new (&self->field_0x146c8) base::global::CRntVector<void*>(0xf);
    new (&self->landmark_id_0) CStrId(g_empty_text, true);
    new (&self->landmark_id_1) CStrId(g_empty_text, true);
    self->fArenaLimitDist = 0.0f;
    self->landmark_found_0 = false;
    self->landmark_pos_0 = {};
    self->landmark_found_1 = false;
    self->landmark_pos_1 = {};
    self->near_limit_time = 0.0f;
    new (&self->wpBossCamera) UnkBossGameLink_l3ac064;
    new (&self->wpBossCameraFloorLandmark) UnkBossGameLink_l3ac064;
    new (&self->wpBossCameraCeilingLandmark) UnkBossGameLink_l3ac064;
    self->field_0x147e8 = true;
    self->field_0x147e9 = false;
    self->field_0x147ec = 0.0f;
    self->field_0x147f0 = 0.0f;
    self->field_0x147f4 = false;
    self->field_0x147f8 = 0;
    self->field_0x14800 = 0;
    self->field_0x14804 = -1;
    self->field_0x1480c = -1.0f;
    self->field_0x14810 = 0;
    self->field_0x14814 = 0;
    self->field_0x148d8 = false;
    self->field_0x148dc = 0.0f;
    self->field_0x148e0 = false;
    self->field_0x148e4 = 0;
    self->field_0x148e8 = 0;
    fn_710035d4e0(self->life_bar);
    self->field_0x14908 = nullptr;
    new (&self->wpStartCombatCheckpointStartPoint) UnkBossGameLink_l3ac064;
    new (&self->id) UnkEmptyStrId;
    new (&self->wpDeadCheckpointStartPoint) UnkBossGameLink_l3ac064;
    self->bSaveGameOnAfterDead = true;
}
