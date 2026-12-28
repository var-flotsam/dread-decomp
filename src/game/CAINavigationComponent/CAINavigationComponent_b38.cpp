// Navigation component handler: when the flags allow it and the current target value holds an
// object of the expected class with its flag at +0x14 set, sends the navigation target a query
// whose direction is the third column of the argument's matrix.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector.h"
#include "base/math/Matrix44.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/behaviortree/CSwitchBetweenAIModesAction.h"
#include "game_s2/UnkParams.h"
#include "types.h"

using base::reflection::CType;
using base::reflection::UnkReflValue;

extern base::reflection::CClass g_unk_717270d1c0;

struct UnkQuery_b38 {
    void** vtable;
    base::math::CVector3D field_0x8;
    bool field_0x14;
    u8 pad_0x15[7];
    u8 field_0x1c;
    u8 pad_0x1d[3];
    void* field_0x20;
    void* field_0x28;
    u8 field_0x30;
    u8 pad_0x31[3];
    u32 field_0x34;

    UnkQuery_b38() {
        vtable = g_unk_7101a24b58 + 2;
        field_0x8 = {};
        field_0x14 = false;
        field_0x1c = 0;
        field_0x20 = nullptr;
        field_0x28 = nullptr;
        field_0x30 = 0;
        field_0x34 = 0;
    }
};

struct UnkNavValue {
    u8 pad_0x0[0x14];
    u8 field_0x14;
};

struct UnkNavEntry {
    u8 pad_0x0[0x18];
    UnkReflValue value;
};

struct UnkNavState {
    u8 pad_0x0[0x10];
    UnkNavEntry* entry;
};

struct UnkNavSelf {
    u8 pad_0x0[0xb0];
    UnkNavState** state;
};

void fn_71006f4d84(UnkNavSelf* self, const base::math::Matrix44* xform, const u8* flags) {
    if (!(flags[0] & 2) || !self->state)
        return;
    UnkNavState* state = *self->state;
    if (!state || !state->entry)
        return;
    UnkReflValue* v = &state->entry->value;
    const CType* type = v->type;
    if (!type || !fn_710009d50c(type, reinterpret_cast<const CType*>(&g_unk_717270d1c0)))
        return;
    if (!v->type)
        return;
    const UnkNavValue* value = base::reflection::refl_ArgValue<UnkNavValue>(v);
    if (!value || !value->field_0x14)
        return;
    UnkQuery_b38 query;
    const base::math::Matrix44& m = fn_710002614c(xform);
    f32 x = m.m[2];
    f32 y = m.m[6];
    f32 z = m.m[10];
    query.field_0x8 = {x, y, z};
    query.field_0x14 = true;
    fn_71006f4b0c(self, &query, 0);
}
