// CCharClassSetMaterialPropertyTransitionEvent's unit: applies the event's colour (scaled by its intensity and
// clamped to be non-negative) to one named material or to every material of the actor's model, through the
// actor's material table.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/color/CColor4F.h"
#include "base/global/CStrId.h"
#include "base/math/CVector4D.h"
#include "game/CMaterialFXComponent.h"
#include "game/UnkTU218.h"
#include "game/UnkTU253.h"
#include "types.h"

using base::global::CStrId;
using base::math::CVector4D;

struct UnkKey {
    u64 field_0x0;
    CStrId field_0x8;
    u32 field_0x10;
    u32 field_0x14;
};

struct UnkTable_926874;

struct UnkMaterialList_lcd5904 {
    u8 pad_0x0[0x2c];
    u32 count;  // 0x2c
};

struct UnkModel_lcd5904 {
    u8 pad_0x0[0x78];
    UnkMaterialList_lcd5904* materials;  // 0x78
};

struct UnkShape_lcd5904 {
    u8 pad_0x0[0x138];
    UnkModel_lcd5904* model;  // 0x138
};

struct UnkActorSub_lcd5904 {
    u8 pad_0x0[0x50];
    UnkShape_lcd5904* shape;  // 0x50
};

struct UnkActor_lcd5904 {
    u8 pad_0x0[0x228];
    UnkActorSub_lcd5904* field_0x228;
    u8 pad_0x230[0x58];
    UnkTable_926874* field_0x288;
};

struct UnkActorRef_lcd5904 {
    UnkActor_lcd5904* actor;
};

struct UnkMaterialName_lcd5904 {
    u8 pad_0x0[0x18];
    u32 isSet;  // 0x18
    u8 pad_0x1c[0x14];
    u64 key;  // 0x30
};

struct UnkMaterialEvent_lcd5904 {
    u8 pad_0x0[0x10];
    UnkMaterialName_lcd5904* material;  // 0x10
    u32 field_0x18;
    u32 field_0x1c;
    base::color::CColor4F colour;  // 0x20
    f32 intensity;                 // 0x30
    f32 fTime;                     // 0x34
};

struct UnkModelUpdater_l173bb8;
struct UnkColorMsg_l173bb8;
void fn_7101173bb8(UnkModelUpdater_l173bb8* self, const UnkColorMsg_l173bb8* msg);

// The table's key for a material slot of the model.
static inline UnkKey MaterialKey(u32 index) {
    return UnkKey{0, CStrId::Empty(), index, 1};
}

static inline bool GetSlotColour(UnkShape_lcd5904* shape, u32 index, u32 slot, base::color::CColor4F* out, u32 mode) {
    return fn_71001c287c(shape->model, index, slot, reinterpret_cast<CVector4D*>(out), mode);
}

static inline f32 NonNegative(f32 v) {
    return v <= 0.0f ? 0.0f : v;
}

// A colour with every component clamped to be non-negative.
static inline base::color::CColor4F NonNegative(const base::color::CColor4F& v) {
    base::color::CColor4F out;
    out.r = NonNegative(v.r);
    out.g = NonNegative(v.g);
    out.b = NonNegative(v.b);
    out.a = NonNegative(v.a);
    return out;
}

void fn_7100cd5904(UnkMaterialEvent_lcd5904* self, UnkActorRef_lcd5904* ref) {
    UnkActor_lcd5904* actor = ref->actor;
    if (!actor)
        return;
    UnkTable_926874* table = actor->field_0x288;
    UnkActorSub_lcd5904* sub = actor->field_0x228;
    if (!table || !sub) {
        if (sub)
            fn_7101173bb8(reinterpret_cast<UnkModelUpdater_l173bb8*>(sub), reinterpret_cast<const UnkColorMsg_l173bb8*>(self));
        return;
    }
    UnkShape_lcd5904* shape = sub->shape;
    if (!shape)
        return;

    base::color::CColor4F target = NonNegative(base::color::CColor4F(self->colour.r * self->intensity, self->colour.g * self->intensity, self->colour.b * self->intensity, self->colour.a));

    if (self->material->isSet) {
        u32 index = -1;
        {
            u64 name = self->material->key;
            if (!fn_7100199d88(shape->model->materials, &name, &index))
                return;
        }
        base::color::CColor4F current(1.0f, 1.0f, 1.0f, 1.0f);
        GetSlotColour(shape, index, self->field_0x18, &current, self->field_0x1c);
        UnkKey key = MaterialKey(index);
        u32 id = self->field_0x18;
        base::math::UnkVector4D from = fn_7100030878(&current);
        base::math::UnkVector4D to = fn_7100030878(&target);
        fn_7100926874(table, key, id, from, to, self->field_0x1c, self->fTime, 0);
        return;
    }

    for (u32 i = 0; i < shape->model->materials->count; ++i) {
        base::color::CColor4F current(1.0f, 1.0f, 1.0f, 1.0f);
        if (!GetSlotColour(shape, i, self->field_0x18, &current, self->field_0x1c))
            continue;
        UnkKey key = MaterialKey(i);
        u32 id = self->field_0x18;
        base::math::UnkVector4D from = fn_7100030878(&current);
        base::math::UnkVector4D to = fn_7100030878(&target);
        fn_7100926874(table, key, id, from, to, self->field_0x1c, self->fTime, 0);
    }
}
