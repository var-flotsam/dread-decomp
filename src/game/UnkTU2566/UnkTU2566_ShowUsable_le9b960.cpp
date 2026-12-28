// Unit 2566 (minimap manager): for a usable object (save station, teleporter, recharge stations, map
// station, thermal device, elevators, train...), takes the minimap icon kinds it shows out of the hidden
// ones, then refreshes the map.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkTU2564.h"
#include "game/UnkTU2566.h"
#include "types.h"

using base::global::CRntVector;
using base::global::CStrId;
using base::reflection::CClass;
using base::reflection::ReflectedObject;

struct UnkMinimapView_e9b960 {
    u8 pad_0x0[0x110];
    CStrId scenario;  // 0x110
    u8 pad_0x118[0xd641b0];
    CRntVector<CStrId> hidden_kinds;  // 0xd642c8
};

template <const CClass* (*Getter)()>
static inline bool IsA(ReflectedObject* object) {
    return fn_710009d50c(object->refl_GetDynamicClass(), Getter());
}

bool fn_7100e9b960(UnkMinimapView_e9b960* self, ReflectedObject* object) {
    if (object) {
        if (IsA<fn_7100a896c8>(object)) {  // save station
            fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c82a0);
            fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c82a8);
        } else if (IsA<fn_7100a8d6d4>(object)) {  // teleporter
            fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c82d8);
            fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c82e0);
            fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c82e8);
            fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c82f0);
            fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c82f8);
            fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c8300);
            fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c8308);
            fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c8310);
        } else if (IsA<fn_7100a76ec4>(object)) {  // ammo recharge
            fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c8280);
            fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c8288);
        } else if (IsA<fn_7100a82b10>(object)) {  // life recharge
            fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c8270);
            fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c8278);
        } else if (IsA<fn_7100a969f4>(object)) {  // total recharge
            fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c8290);
            fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c8298);
        } else if (IsA<fn_7100a849c8>(object)) {  // map acquisition
            fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c82b0);
            fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c82b8);
        } else if (IsA<fn_7100a8fbdc>(object)) {  // thermal device
            if (self->scenario.data == g_unk_71727c7fe8.data) {
                fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c81c0);
                fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c81c8);
            }
            if (self->scenario.data == g_unk_71727c7ff0.data) {
                fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c81d0);
                fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c81d8);
            }
        } else if (IsA<fn_7100aa4b78>(object)) {  // water platform
            fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c8240);
            fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c8238);
            fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c8248);
            fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c83c8);
        } else if (IsA<fn_7100a811f0>(object)) {  // elevator
            if (IsA<fn_7100a77c64>(object)) {  // capsule
                fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c8258);
            } else {
                fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c8260);
                fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c8268);
            }
        } else if (IsA<fn_7100a802e4>(object)) {  // elevator commander
            fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c8260);
        } else if (IsA<fn_7100a98cd0>(object)) {  // train
            fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c8250);
        }
    }
    fn_7100e957a8(reinterpret_cast<UnkMinimapOwner*>(self));
    return false;
}
