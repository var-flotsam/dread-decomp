// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/global/CRntVector.h"
#include "game/CAbilityGhostAura.h"
#include "game/CBossAIComponent.h"
#include "game/CChozoWarriorAIComponent.h"
#include "game/CChozoWarriorDeflectorShieldAttack.h"
#include "game/CChozoWarriorGlaiveSpinAttack.h"
#include "game/CChozoWarriorGlaiveWalljumpAttack.h"
#include "game/UnkCameraCallbackBase_ovb0070.h"
#include "game/UnkTU341.h"

// The callback set's base: its vtable, the callbacks and the state.
struct Unk1_7100498694 {
    void** vtable = g_unk_7101a20998 + 2;         // 0x0
    base::global::CRntVector<void*> callbacks{0xf};  // 0x8
    u32 state = 0;                                // 0x30
};

struct UnkCallbacks_7100498694 : Unk1_7100498694 {
    u64 field_0x38 = 0;  // 0x38

    UnkCallbacks_7100498694() { vtable = g_unk_7101a20950 + 2; }
};

struct UnkAttack_7100498694 {
    void** vtable;
    u8 pad_0x8[0x40];
};

struct UnkListeningAttack_7100498694 {
    void** vtable;
    u8 pad_0x8[0x60];
};

struct Unk3_7100498694 {
    void** vtable;    // 0x0
    u64 field_0x8;    // 0x8
    u64 field_0x10;   // 0x10
    u64 field_0x18;   // 0x18
};

struct Unk5_7100498694 {
    void** vtable;                           // 0x0
    u8 pad_0x8[0x14991];
    bool field_0x14999;                      // 0x14999
    bool field_0x1499a;                      // 0x1499a
    u8 pad_0x1499b[0x1];
    f32 field_0x1499c;                       // 0x1499c
    bool field_0x149a0;                      // 0x149a0
    bool field_0x149a1;                      // 0x149a1
    u8 pad_0x149a2[0x2];
    f32 field_0x149a4;                       // 0x149a4
    f32 field_0x149a8;                       // 0x149a8
    f32 field_0x149ac;                       // 0x149ac
    f32 field_0x149b0;                       // 0x149b0
    f32 field_0x149b4;                       // 0x149b4
    f32 field_0x149b8;                       // 0x149b8
    f32 field_0x149bc;                       // 0x149bc
    f32 field_0x149c0;                       // 0x149c0
    f32 field_0x149c4;                       // 0x149c4
    bool field_0x149c8;                      // 0x149c8
    u8 pad_0x149c9[0x3];
    u32 field_0x149cc;                       // 0x149cc
    u8 pad_0x149d0[0x8];
    UnkCallbacks_7100498694 field_0x149d8;   // 0x149d8
    bool field_0x14a18;                      // 0x14a18
    bool field_0x14a19;                      // 0x14a19
    u8 pad_0x14a1a[0x2];
    u32 field_0x14a1c;                       // 0x14a1c
    void* field_0x14a20;                     // 0x14a20
    u32 field_0x14a28;                       // 0x14a28
    u32 field_0x14a2c;                       // 0x14a2c
    UnkAttack_7100498694 field_0x14a30;      // 0x14a30
    UnkListeningAttack_7100498694 field_0x14a78;  // 0x14a78
    UnkAttack_7100498694 field_0x14ae0;      // 0x14ae0
    u8 pad_0x14b28[0x8];
    u64 field_0x14b30;                       // 0x14b30
    u32 field_0x14b38;                       // 0x14b38
    bool field_0x14b3c;                      // 0x14b3c
    u8 pad_0x14b3d[0x3];
    u64 field_0x14b40;                       // 0x14b40
    u32 field_0x14b48;                       // 0x14b48
    u8 pad_0x14b4c[0x4];
    Unk3_7100498694 field_0x14b50;    // 0x14b50
};

// CChozoWarriorAIComponent's constructor.
void fn_7100498694(Unk5_7100498694* self) {
    fn_71003ac064(reinterpret_cast<UnkBossAI_l3ac064*>(self));
    self->vtable = g_unk_7101a3cbc8 + 2;
    self->field_0x14999 = true;
    self->field_0x1499a = false;
    self->field_0x1499c = 300.0f;
    self->field_0x149a0 = true;
    self->field_0x149a1 = true;
    self->field_0x149a4 = 0.0f;
    self->field_0x149a8 = 0.0f;
    self->field_0x149ac = 0.0f;
    self->field_0x149b0 = 0.0f;
    self->field_0x149b4 = 0.0f;
    self->field_0x149b8 = 0.0f;
    self->field_0x149bc = 0.0f;
    self->field_0x149c0 = 0.0f;
    self->field_0x149c4 = 0.0f;
    self->field_0x149c8 = true;
    self->field_0x149cc = 0;
    new (&self->field_0x149d8) UnkCallbacks_7100498694();
    self->field_0x14a18 = false;
    self->field_0x14a19 = false;
    self->field_0x14a1c = 0;
    self->field_0x14a20 = nullptr;
    self->field_0x14a28 = 0;
    self->field_0x14a2c = 0;
    fn_7100494c00(&self->field_0x14a30);
    fn_7100495430(&self->field_0x14a78);
    fn_7100494158(&self->field_0x14ae0);
    self->field_0x14b30 = 0;
    self->field_0x14b38 = 0;
    self->field_0x14b3c = false;
    self->field_0x14b40 = ~0ull;
    self->field_0x14b48 = 0;
    self->field_0x14b50.vtable = g_unk_7101a22d48 + 2;
    self->field_0x14b50.field_0x8 = 0;
    self->field_0x14b50.field_0x10 = 0;
    self->field_0x14b50.field_0x18 = 0;
}
