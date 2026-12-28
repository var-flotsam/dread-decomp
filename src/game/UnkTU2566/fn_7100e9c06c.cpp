// Unit 2566 (minimap manager): for an object of the class fn_71008cb078, takes the "DoorPresenceL/R" kinds
// (when fn_71008d2684 holds) or, for a "doorshutter" definition, the "DoorShutter" and "PropFootstepPlatform"
// kinds out of the hidden ones and refreshes the map; then whether neither "DoorPresenceL" nor "DoorShutter"
// is still hidden.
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

struct UnkMinimapOwnerView_e9c06c {
    u8 unk_0x0[0xd642c8];
    CRntVector<CStrId> hidden_kinds;
};

bool fn_71008d2684(ReflectedObject* object);

struct UnkActorDef_j : ReflectedObject {
    u8 unk_0x8[0x90];
    base::global::StringPoolEntry* field_0x98;
};

struct UnkDoorOwner_j {
    u8 unk_0x0[0x18];
    struct {
        u8 unk_0x0[0x28];
        UnkActorDef_j* field_0x28;
    }* field_0x18;
};

template <const CClass* (*Getter)()>
__attribute__((always_inline)) static inline bool IsA(ReflectedObject* object) {
    return fn_710009d50c(object->refl_GetDynamicClass(), Getter());
}

bool fn_7100e9c06c(UnkMinimapOwnerView_e9c06c* self, ReflectedObject* object) {
    if (object && IsA<fn_71008cb078>(object)) {
        static CStrId s_doorshutter("doorshutter", true);
        if (fn_71008d2684(object)) {
            fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c8198);
            fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c81a0);
            fn_7100e957a8(reinterpret_cast<UnkMinimapOwner*>(self));
        } else {
            UnkActorDef_j* def = reinterpret_cast<UnkDoorOwner_j*>(object)->field_0x18->field_0x28;
            // a checked cast: null when the definition is not of the class
            def = IsA<fn_7100254b14>(def) ? def : nullptr;
            if (def->field_0x98 == s_doorshutter.data) {
                fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c81a8);
                fn_7100e9565c(&self->hidden_kinds, &g_unk_71727c83b0);
                fn_7100e957a8(reinterpret_cast<UnkMinimapOwner*>(self));
            }
        }
    }
    CRntVector<CStrId>* kinds = &self->hidden_kinds;
    u64 n = kinds->count;
    CStrId* it = kinds->data;
    for (; n != 0; --n, ++it)
        if (it->data == g_unk_71727c8198.data)
            return false;
    n = kinds->count;
    it = kinds->data;
    for (; n != 0; --n, ++it)
        if (it->data == g_unk_71727c81a8.data)
            return false;
    return true;
}
