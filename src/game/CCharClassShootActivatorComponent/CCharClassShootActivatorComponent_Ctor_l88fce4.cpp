// CCharClassShootActivatorComponent unit: the shoot activator's constructor (fn_710088fce4).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/ErasedValueVector.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CCentralUnitAIComponent.h"
#include "game/CCharClassShootActivatorComponent.h"
#include "game/CItemLifeComponent.h"
#include "game/UnkTU341.h"
#include "game/UnkShootActivatorCtor.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntVector;
using base::global::CStrId;

struct UnkLifeComponent_A5_b71;

u32 fn_7100896404();

// A callback set's base: its vtable, an owned array of callbacks and a count.
struct UnkShootSetBase_l88fce4 {
    char* vtable;
    OwnedErasedValueVector callbacks;
    u32 field_0x30;

    UnkShootSetBase_l88fce4()
        : vtable(reinterpret_cast<char*>(g_unk_7101a20998) + 0x10), field_0x30(0) {}
};

struct UnkShootSet_l88fce4 : UnkShootSetBase_l88fce4 {
    void* owner;

    UnkShootSet_l88fce4() {
        vtable = reinterpret_cast<char*>(g_unk_7101a33fa0) + 0x10;
        owner = nullptr;
    }
};

struct UnkShootCallbackRef_l88fce4 {
    u64 field_0x0;
    void* owner;
    u32 (*callback)();
    u64 field_0x18;
    u64 field_0x20;
};

struct UnkShootActivator {
    char* vtable;
    u8 pad_0x8[0x380];
    CRntVector<void*> field_0x388;
    CRntVector<void*> field_0x3b0;
    CRntVector<u64> field_0x3d8;
    CRntVector<u64> field_0x400;
    UnkShootCallbackRef_l88fce4 field_0x428;
    CStrId field_0x450;
    CFilePathStrId field_0x458;
    u64 field_0x460;
    u64 field_0x468;
    s64 field_0x470;
    char list[0x38];  // 0x478
    f32 field_0x4b0;
    f32 field_0x4b4;
    u32 field_0x4b8;
    u32 field_0x4bc[5];
    CStrId field_0x4d0;
    CStrId field_0x4d8;
    CRntVector<void*> field_0x4e0;
    CRntVector<void*> field_0x508;
    UnkShootSet_l88fce4 field_0x530;
    u8 field_0x570;
    u32 field_0x574;
};

static_assert(__builtin_offsetof(UnkShootActivator, field_0x450) == 0x450, "layout");
static_assert(__builtin_offsetof(UnkShootActivator, field_0x4bc) == 0x4bc, "layout");
static_assert(__builtin_offsetof(UnkShootActivator, field_0x574) == 0x574, "layout");

// CLEANUP(steering): fixed-store: one memset clears the words from 0x4bc with the original's wide stores
void fn_710088fce4(UnkShootActivator* self) {
    fn_71008e04e8(reinterpret_cast<UnkLifeComponent_A5_b71*>(self));
    self->vtable = reinterpret_cast<char*>(g_unk_7101a7c540) + 0x10;
    new (&self->field_0x388) CRntVector<void*>(0xf);
    new (&self->field_0x3b0) CRntVector<void*>(0xf);
    new (&self->field_0x3d8) CRntVector<u64>(0xf);
    new (&self->field_0x400) CRntVector<u64>(0xf);
    self->field_0x428.field_0x0 = 0;
    self->field_0x428.owner = self;
    self->field_0x428.callback = fn_7100896404;
    self->field_0x428.field_0x18 = 0;
    self->field_0x428.field_0x20 = 0;
    new (&self->field_0x450) CStrId(g_empty_str_id);
    new (&self->field_0x458) CFilePathStrId(g_empty_file_path_id);
    self->field_0x460 = 0;
    self->field_0x468 = 0;
    self->field_0x470 = -1;
    fn_7100893a1c(self->list);
    self->field_0x4b0 = 2.0f;
    self->field_0x4b4 = 0.3f;
    __builtin_memset(self->field_0x4bc, 0, sizeof(self->field_0x4bc));
    new (&self->field_0x4d0) CStrId();
    new (&self->field_0x4d8) CStrId();
    new (&self->field_0x4e0) CRntVector<void*>(0xf);
    new (&self->field_0x508) CRntVector<void*>(0xf);
    new (&self->field_0x530) UnkShootSet_l88fce4;
    self->field_0x570 = 0;
    self->field_0x574 = 0;
}
