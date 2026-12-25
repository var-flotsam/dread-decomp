// CMaterialFXComponent unit (tools/tu_map.py): advances one recorded material colour change by a time step,
// blending the colour of the key's slot, and drops the record when the change is over.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/CVector4D.h"
#include "base/math/CVectorOps.h"
#include "game/UnkTU1273.h"
#include "types.h"

using base::math::CVector4D;
using base::math::UnkVector4D;

struct UnkMaterialFXRecord_l9265e0 {
    u32 curve;
    u32 slot;  // 0x4
    u32 kind;  // 0x8
    CVector4D color;   // 0xc: the start colour
    CVector4D target;  // 0x1c
    u8 pad_0x2c[0x4];
    u8 key[0x18];  // 0x30
    f32 elapsed;   // 0x48
    f32 duration;  // 0x4c
    f32 delay;     // 0x50
};

struct UnkMaterialFXTarget_l9265e0 {
    u8 pad_0x0[0x30];
    CVector4D* value;  // 0x30
};

struct UnkMaterialFXSlots_l9265e0 {
    u8 pad_0x0[0x14c];
    CVector4D field_0x14c[10];
    UnkMaterialFXTarget_l9265e0* field_0x1f0[10];
    CVector4D field_0x240[10];
    UnkMaterialFXTarget_l9265e0* field_0x2e0[10];
};

struct UnkMaterialFXList_l9265e0 {
    u8 pad_0x0[0x48];
    u32 count;  // 0x48
    u8 pad_0x4c[0x4];
    UnkMaterialFXRecord_l9265e0* records[50];  // 0x50
};

static inline UnkKey* Key_l9265e0(UnkMaterialFXRecord_l9265e0* record) {
    return reinterpret_cast<UnkKey*>(record->key);
}

static inline UnkMaterialFXSlots_l9265e0* Slots_l9265e0(UnkKey* key) {
    return reinterpret_cast<UnkMaterialFXSlots_l9265e0*>(fn_710080fa28(key));
}

// Applies `color` to the record's slot of its key, by the record's kind.
static inline void ApplyColor_l9265e0(UnkMaterialFXRecord_l9265e0* r, const CVector4D& color) {
    switch (r->kind) {
    case 0: {
        UnkMaterialFXSlots_l9265e0* s = Slots_l9265e0(Key_l9265e0(r));
        u32 n = r->slot;
        Assign(s->field_0x240[n], color);
        if (UnkMaterialFXTarget_l9265e0* t = s->field_0x2e0[n])
            *t->value = color;
        break;
    }
    case 1: {
        UnkMaterialFXSlots_l9265e0* s = Slots_l9265e0(Key_l9265e0(r));
        u32 n = r->slot;
        Assign(s->field_0x14c[n], color);
        if (UnkMaterialFXTarget_l9265e0* t = s->field_0x1f0[n])
            *t->value = color;
        break;
    }
    }
}

// The change is over: its key's slot keeps the target colour.
static inline void ApplyTarget_l9265e0(UnkMaterialFXRecord_l9265e0* r) {
    switch (r->kind) {
    case 0: {
        UnkMaterialFXSlots_l9265e0* s = Slots_l9265e0(Key_l9265e0(r));
        u32 n = r->slot;
        Assign(s->field_0x240[n], r->target);
        if (UnkMaterialFXTarget_l9265e0* t = s->field_0x2e0[n])
            *t->value = r->target;
        break;
    }
    case 1: {
        UnkMaterialFXSlots_l9265e0* s = Slots_l9265e0(Key_l9265e0(r));
        u32 n = r->slot;
        Assign(s->field_0x14c[n], r->target);
        if (UnkMaterialFXTarget_l9265e0* t = s->field_0x1f0[n])
            *t->value = r->target;
        break;
    }
    }
}

// The colour at `k` between `from` (0) and `to` (1).
static inline UnkVector4D Blend_l9265e0(const CVector4D& from, const CVector4D& to, f32 k) {
    if (k >= 1.0f)
        return UnkVector4D(to);
    if (k < 0.0f)
        return UnkVector4D(from);
    return from * (1.0f - k) + to * k;
}

// How far along the change is at `t`.
static inline f32 Ease_l9265e0(u32 curve, f32 t) {
    switch (curve) {
    case 2:  // ease in
        return t * t;
    case 3:  // ease out
        return 1.0f - (1.0f - t) * (1.0f - t);
    }
    return t;
}

void fn_71009265e0(UnkMaterialFXList_l9265e0* self, u32 index, f32 dt) {
    UnkMaterialFXRecord_l9265e0* r = self->records[index];
    if (r->delay > 0.0f) {
        f32 delay = r->delay - dt;
        r->delay = delay > 0.0f ? delay : 0.0f;
        return;
    }
    r->elapsed += dt;
    if (fn_710080fb08(Key_l9265e0(r)) && !(r->elapsed >= r->duration)) {
        // Only the curves 0 (linear), 2 and 3 are blended.
        u32 curve = r->curve;
        if (curve > 3 || curve == 1)
            return;
        f32 t = r->elapsed / r->duration;
        t = t < 1.0f ? t : 1.0f;
        f32 k = Ease_l9265e0(curve, t);
        UnkVector4D color = Blend_l9265e0(r->color, r->target, k);
        ApplyColor_l9265e0(r, color);
        return;
    }
    if (fn_710080fb08(Key_l9265e0(r)))
        ApplyTarget_l9265e0(r);
    u32 last = self->count - 1;
    UnkMaterialFXRecord_l9265e0* moved = self->records[last];
    self->records[last] = self->records[index];
    self->records[index] = moved;
    self->count = last;
}
