// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/global/CRntVector.h"
#include "game/CBossAIComponent.h"
#include "game/CChozoRobotSoldierAIComponent.h"
#include "game/UnkCameraCallbackBase_ovb0070.h"
#include "game/UnkTU341.h"
#include "game/navmesh/SNavMeshPath.h"

struct UnkCannonShotAttack;

void CChozoRobotSoldierCannonShotAttack_Construct(UnkCannonShotAttack* self);

struct UnkShot_710046eefc {
    u8 pad_0x0[0x70];
};
struct UnkAttackA_710046eefc {
    u8 pad_0x0[0x48];
};
struct UnkAttackB_710046eefc {
    u8 pad_0x0[0x30];
};
struct UnkAttackC_710046eefc {
    u8 pad_0x0[0x48];
};
struct UnkPath_710046eefc {
    u8 pad_0x0[0x12a88];
};
struct UnkHolder_710046eefc {
    u8 pad_0x0[0x68];
};
struct UnkEntry_710046eefc;
struct UnkHit_710046eefc;

void fn_7100468210(UnkAttackA_710046eefc* self);
void fn_710046968c(UnkAttackB_710046eefc* self);
void fn_710046a190(UnkAttackC_710046eefc* self);
void fn_71002c5320(UnkHolder_710046eefc* self);

// The callback set's base: vtable, the callbacks and the state.
struct Unk3_710046eefc {
    void** vtable;                                    // 0x0
    base::global::CRntVector<UnkHalf_cu> field_0x8;   // 0x8
    u32 field_0x30;                                   // 0x30
    Unk3_710046eefc() : vtable(&g_unk_7101a20998[2]), field_0x8(0xf), field_0x30(0) {}
};

struct UnkCallbacks_710046eefc : Unk3_710046eefc {
    void* field_0x38;  // 0x38
    UnkCallbacks_710046eefc() {
        vtable = &g_unk_7101a20950[2];
        field_0x38 = nullptr;
    }
};

struct UnkChozoRobotSoldierAIComponent_710046eefc {
    void** vtable;                                              // 0x0
    u8 pad_0x8[0x149a0];
    UnkShot_710046eefc field_0x149a8;                           // 0x149a8
    UnkAttackA_710046eefc field_0x14a18;                        // 0x14a18
    UnkAttackB_710046eefc field_0x14a60;                        // 0x14a60
    UnkAttackC_710046eefc field_0x14a90;                        // 0x14a90
    UnkCallbacks_710046eefc field_0x14ad8;                      // 0x14ad8
    float field_0x14b18;                                        // 0x14b18
    float field_0x14b1c;                                        // 0x14b1c
    bool field_0x14b20;                                         // 0x14b20
    u8 pad_0x14b21[0x7];
    base::global::CRntVector<UnkEntry_710046eefc*> field_0x14b28;  // 0x14b28
    base::global::CRntVector<UnkHit_710046eefc*> field_0x14b50;    // 0x14b50
    bool field_0x14b78;                                         // 0x14b78
    bool field_0x14b79;                                         // 0x14b79
    u8 pad_0x14b7a[0x2];
    float field_0x14b7c;                                        // 0x14b7c
    float field_0x14b80;                                        // 0x14b80
    float field_0x14b84;                                        // 0x14b84
    float field_0x14b88;                                        // 0x14b88
    u32 field_0x14b8c;                                          // 0x14b8c
    UnkPath_710046eefc field_0x14b90;                           // 0x14b90
    u64 field_0x27618;                                          // 0x27618
    u32 field_0x27620;                                          // 0x27620
    u8 pad_0x27624[0x4];
    UnkHolder_710046eefc field_0x27628;                         // 0x27628
    UnkHolder_710046eefc field_0x27690;                         // 0x27690
    UnkHolder_710046eefc field_0x276f8;                         // 0x276f8
    u64 field_0x27760;                                          // 0x27760
    base::global::CRntVector<u8> field_0x27768;                 // 0x27768
    bool field_0x27790;                                         // 0x27790
    u8 pad_0x27791[0x3];
    u32 field_0x27794;                                          // 0x27794
};

// CChozoRobotSoldierAIComponent's constructor.
void fn_710046eefc(UnkChozoRobotSoldierAIComponent_710046eefc* self) {
    fn_71003ac064(reinterpret_cast<UnkBossAI_l3ac064*>(self));
    self->vtable = &g_unk_7101a38c68[2];
    CChozoRobotSoldierCannonShotAttack_Construct(reinterpret_cast<UnkCannonShotAttack*>(&self->field_0x149a8));
    fn_7100468210(&self->field_0x14a18);
    fn_710046968c(&self->field_0x14a60);
    fn_710046a190(&self->field_0x14a90);
    new (&self->field_0x14ad8) UnkCallbacks_710046eefc();
    self->field_0x14b18 = -1.0f;
    self->field_0x14b1c = -1.0f;
    self->field_0x14b20 = false;
    new (&self->field_0x14b28) base::global::CRntVector<UnkEntry_710046eefc*>(0xf);
    new (&self->field_0x14b50) base::global::CRntVector<UnkHit_710046eefc*>(0xf);
    self->field_0x14b78 = false;
    self->field_0x14b79 = false;
    self->field_0x14b7c = -1.0f;
    self->field_0x14b80 = -1.0f;
    self->field_0x14b84 = 0.0f;
    self->field_0x14b88 = 0.0f;
    self->field_0x14b8c = 0;
    fn_71002acfe4(&self->field_0x14b90);
    self->field_0x27618 = 0;
    self->field_0x27620 = 0;
    fn_71002c5320(&self->field_0x27628);
    fn_71002c5320(&self->field_0x27690);
    fn_71002c5320(&self->field_0x276f8);
    self->field_0x27760 = 0;
    new (&self->field_0x27768) base::global::CRntVector<u8>(0xf);
    self->field_0x27790 = false;
    self->field_0x27794 = 0;
}
