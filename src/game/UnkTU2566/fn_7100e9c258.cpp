// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkTU2564.h"
#include "game/UnkTU2566.h"
#include "reflected/CHyperBeamBlockLifeComponent.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"

struct UnkMinimapOwnerView_7100e9c258 {
    u8 pad_0x0[0xd642c8];
    base::global::CRntVector<base::global::CStrId> field_0xd642c8;  // 0xd642c8
};

struct UnkShieldData_7100e9c258 {
    u8 pad_0x0[0x124];
    u32 field_0x124;  // 0x124
};

struct UnkLifeComponent_7100e9c258 {
    virtual const base::reflection::CType* vf_0x0();
    u8 pad_0x8[0x480];
    UnkShieldData_7100e9c258* field_0x488;  // 0x488
};

// Removes the ids that go with the component's class (and, for the first class, its kind at +0x124)
// from the hidden kinds at +0xd642c8, then refreshes the owner (fn_7100e957a8).
bool fn_7100e9c258(UnkMinimapOwnerView_7100e9c258* self, UnkLifeComponent_7100e9c258* obj) {
    if (!obj)
        return false;
    if (fn_710009d50c(obj->vf_0x0(), fn_71008ddcf0())) {
        switch (obj->field_0x488->field_0x124) {
        case 0:
            fn_7100e9565c(&self->field_0xd642c8, &g_unk_71727c81e8);
            fn_7100e9565c(&self->field_0xd642c8, &g_unk_71727c81f0);
            break;
        case 1:
            fn_7100e9565c(&self->field_0xd642c8, &g_unk_71727c81f8);
            fn_7100e9565c(&self->field_0xd642c8, &g_unk_71727c8200);
            break;
        case 3:
            fn_7100e9565c(&self->field_0xd642c8, &g_unk_71727c8208);
            fn_7100e9565c(&self->field_0xd642c8, &g_unk_71727c8210);
            break;
        case 4:
            fn_7100e9565c(&self->field_0xd642c8, &g_unk_71727c8218);
            fn_7100e9565c(&self->field_0xd642c8, &g_unk_71727c8220);
            break;
        case 5:
            fn_7100e9565c(&self->field_0xd642c8, &g_unk_71727c8188);
            fn_7100e9565c(&self->field_0xd642c8, &g_unk_71727c8190);
            break;
        default:
            break;
        }
    } else if (fn_710009d50c(obj->vf_0x0(), fn_71008a5a9c())) {
        fn_7100e9565c(&self->field_0xd642c8, &g_unk_71727c83a0);
        fn_7100e9565c(&self->field_0xd642c8, &g_unk_71727c8398);
    } else if (fn_710009d50c(obj->vf_0x0(), CHyperBeamBlockLifeComponent::refl_GetClass())) {
        fn_7100e9565c(&self->field_0xd642c8, &g_unk_71727c8390);
    } else {
        return false;
    }
    fn_7100e957a8(reinterpret_cast<UnkMinimapOwner*>(self));
    return false;
}
