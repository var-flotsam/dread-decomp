// CLifeComponent's unit (tools/tu_map.py unit 2715): the life component's base constructor (fn_710115f7bc):
// the component base, the vtable, cleared life values, the root name "DC_Root", an empty string, cleared
// state, two empty sets and an array.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/DeferredSet.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/UnkEmptyRntString_710007e6c4.h"
#include "base/math/CVector.h"
#include "game/CComponent.h"
#include "game/CLifeComponent.h"
#include "types.h"

using base::global::CRntString;
using base::global::CRntVector;

namespace {

struct UnkLifeComponentBase_l15f7bc {
    void** vtable;
    u8 pad_0x8[0x38];

    UnkLifeComponentBase_l15f7bc() {
        fn_71010c4148(reinterpret_cast<UnkStateObject*>(this));
        vtable = &g_unk_7101cb3db0[2];
    }
};

// CLifeComponent's members (include/reflected/CLifeComponent.h) with the values they start with.
struct UnkLifeComponent_l15f7bc : UnkLifeComponentBase_l15f7bc {
    void* field_0x40;
    void* field_0x48 = nullptr;
    f32 fMaxLife = -1.0f;      // 0x50
    f32 fCurrentLife = -1.0f;  // 0x54
    f32 field_0x58 = 0.0f;
    bool bCurrentLifeLocked = false;  // 0x5c
    f32 field_0x60 = 0.0f;
    bool field_0x64 = false;
    f32 field_0x68 = 0.0f;
    bool field_0x6c = false;
    u32 field_0x70 = 0;
    f32 field_0x74 = 0.0f;
    f32 field_0x78 = 0.0f;
    CRntString root_name{"DC_Root"};  // 0x80
    UnkEmptyRntString_710007e6c4 field_0xb0;
    bool bWantsCameraFXPreset = true;  // 0xe0
    base::math::CVector3D field_0xe4 = {0.0f, 0.0f, 0.0f};
    f32 field_0xf0 = 0.0f;
    base::math::CVector3D field_0xf4 = {0.0f, 0.0f, 0.0f};
    base::math::CVector3D field_0x100 = {0.0f, 0.0f, 0.0f};
    bool field_0x10c = false;
    u32 field_0x110 = 0;
    base::DeferredSet<void> field_0x118 = {CRntVector<void*>(0xf), CRntVector<void*>(0xf), CRntVector<void*>(0xf),
                                           false};
    base::DeferredSet<void> field_0x198 = {CRntVector<void*>(0xf), CRntVector<void*>(0xf), CRntVector<void*>(0xf),
                                           false};
    CRntVector<void*> field_0x218{0xf};
};
static_assert(__builtin_offsetof(UnkLifeComponent_l15f7bc, root_name) == 0x80, "layout");
static_assert(__builtin_offsetof(UnkLifeComponent_l15f7bc, field_0x10c) == 0x10c, "layout");
static_assert(__builtin_offsetof(UnkLifeComponent_l15f7bc, field_0x118) == 0x118, "layout");
static_assert(__builtin_offsetof(UnkLifeComponent_l15f7bc, field_0x218) == 0x218, "layout");

}  // namespace

void fn_710115f7bc(CLifeComponent* self) {
    new (self) UnkLifeComponent_l15f7bc;
}
