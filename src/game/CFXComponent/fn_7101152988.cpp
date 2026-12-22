// CFXComponent's unit (tools/tu_map.py): creates the effect a description names, adds it to the component under
// the description's name and sets it up (attachment, size, colour).
// Names and layouts are placeholders.
#include <new>

#include "base/color/CColor4F.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/UnkZeroVector3.h"
#include "game/CFXComponent.h"
#include "game/UnkModelManager.h"
#include "game/UnkTU132.h"
#include "types.h"

using base::color::CColor4F;
using base::global::CFilePathStrId;
using base::global::CStrId;

struct UnkFXEffect_l152988;
struct UnkFXEffectVtable_l152988 {
    void* unk_0x0[12];
    bool (*is_visible)(UnkFXEffect_l152988* self);  // 0x60
};
struct UnkFXEffect_l152988 {
    UnkFXEffectVtable_l152988* vtable;
};

// What an entry keeps about its effect besides the effect itself.
struct UnkFXEffectInfo_l152988 {
    bool visible;       // 0x0
    bool on;            // 0x1
    u8 field_0x2;
    u8 field_0x3[5];    // unset in the original
    void* field_0x8;
};

struct UnkFXEffectEntry_l152988 {
    UnkFXEffect_l152988* effect;
    UnkFXEffectInfo_l152988 info;  // 0x8
    u8 pad_0x18[8];
};


struct UnkFXEffectList_l152988 {
    UnkFXEffectEntry_l152988* values;
    CStrId* keys;
    u32 count;
    u32 capacity;
    u32 step;

    void Add(const CStrId& key, UnkFXEffect_l152988* effect, const UnkFXEffectInfo_l152988& info) {
        if (count == capacity)
            fn_71011579c8(reinterpret_cast<UnkFXList_l1579c8*>(this), count + step);
        new (&keys[count]) CStrId(key);
        UnkFXEffectEntry_l152988& entry = values[count];
        entry.effect = effect;
        entry.info = info;
        ++count;
    }
    UnkFXEffectEntry_l152988* End() { return &values[count]; }
    UnkFXEffectEntry_l152988* Find(const CStrId& key) {
        for (u64 i = 0; i < count; ++i)
            if (keys[i].data == key.data)
                return &values[i];
        return End();
    }
};

struct UnkFXComponent_l152988 {
    u8 pad_0x0[0x50];
    UnkFXEffectList_l152988 effects;  // 0x50
};

void CFXComponent_AddNamedEffect(UnkRinkaControl_ovb0090* control, UnkFxObject_ovb0041* fx, UnkRinkaEntry_ruc** table,
                   void* a, u32 b) {
    UnkFXComponent_l152988* self = reinterpret_cast<UnkFXComponent_l152988*>(control);
    const CStrId& name = *reinterpret_cast<const CStrId*>(table);
    if (name.data == &g_string_pool->empty) {
        fn_710115596c(reinterpret_cast<UnkRinkaControl_ruc*>(control), fx);
        return;
    }
    UnkFXEffectEntry_l152988* old = self->effects.Find(name);
    if (old != self->effects.End())
        fn_7101153c6c(self, old->effect);

    UnkFXEffect_l152988* effect = reinterpret_cast<UnkFXEffect_l152988*>(fx);
    UnkFXEffectInfo_l152988 info;
    info.on = b & 1;
    info.visible = effect->vtable->is_visible(effect);
    info.field_0x2 = 0;
    info.field_0x8 = a;

    self->effects.Add(name, effect, info);
}

struct UnkFxHandle_ovb0103;
UnkFxHandle_ovb0103* fn_71011a9c2c(UnkModelManager* self, u32 id, const CFilePathStrId* path, u32 kind, u32 flags);
struct UnkMarkerShape_lab8b88;
void fn_71001f751c(UnkMarkerShape_lab8b88* shape, f32 size, f32 scale, f32 limit);

struct UnkCreateEffect_l15439c;
struct UnkCreateEffectVtable_l15439c {
    void* unk_0x0[4];
    void (*set_scale)(UnkCreateEffect_l15439c* self, const base::math::CVector3D& scale);  // 0x20
    void* unk_0x28[3];
    void (*set_on)(UnkCreateEffect_l15439c* self, bool on);  // 0x40
    void* unk_0x48[9];
    void (*vf_0x90)(UnkCreateEffect_l15439c* self, u32 value);  // 0x90
    void (*set_rate)(UnkCreateEffect_l15439c* self, f32 rate);  // 0x98
    void* unk_0xa0[15];
    void (*start)(UnkCreateEffect_l15439c* self);  // 0x118
    void* unk_0x120[4];
    void (*set_delay)(UnkCreateEffect_l15439c* self, f32 delay);  // 0x140
};
static_assert(__builtin_offsetof(UnkCreateEffectVtable_l15439c, set_delay) == 0x140, "vtable layout");

struct UnkCreateEffect_l15439c {
    UnkCreateEffectVtable_l15439c* vtable;
    u32 flags;  // 0x8; the kind in the top byte
    u8 pad_0xc[0x1c];
    u8 shape[0xf1];  // 0x28
    u8 on;  // 0x119
    u8 pad_0x11a[0x46];
    CColor4F color;  // 0x160
    u8 pad_0x170[0x3c];
    u8 field_0x1ac;

    u32 Kind() const { return flags >> 24; }
};
static_assert(__builtin_offsetof(UnkCreateEffect_l15439c, field_0x1ac) == 0x1ac, "UnkCreateEffect_l15439c layout");

struct UnkCreateScene_l15439c {
    u8 pad_0x0[0x50];
    void* scene;  // 0x50
};

struct UnkCreateOwner_l15439c {
    u8 pad_0x0[0x1b5];
    bool blocked;  // 0x1b5
    u8 pad_0x1b6[0x72];
    UnkCreateScene_l15439c* scene_holder;  // 0x228
};

struct UnkCreateComponent_l15439c {
    u8 pad_0x0[0x30];
    UnkCreateOwner_l15439c* owner;  // 0x30
    u8 pad_0x38[0x8];
    u32 field_0x40;
    u8 pad_0x44[0x8];
    f32 scale;  // 0x4c
    u8 pad_0x50[0x50];
    UnkCreateEffect_l15439c* current;  // 0xa0
};
static_assert(__builtin_offsetof(UnkCreateComponent_l15439c, current) == 0xa0, "UnkCreateComponent_l15439c layout");

struct UnkCreateDesc_l15439c {
    u8 pad_0x0[0x10];
    CStrId name;  // 0x10
    CFilePathStrId path;  // 0x18
    u32 field_0x20;
    CStrId anchor;  // 0x28
    CColor4F color;  // 0x30
    f32 size;  // 0x40
    f32 field_0x44;
    f32 field_0x48;
    u8 field_0x4c;
    f32 field_0x50;
    f32 delay;  // 0x54
    base::math::CVector3D offset;  // 0x58
};
static_assert(__builtin_offsetof(UnkCreateDesc_l15439c, offset) == 0x58, "UnkCreateDesc_l15439c layout");

static inline UnkModelManager* ModelManager() {
    if (!g_unk_71726b0cd8) {
        UnkModelManager* m = static_cast<UnkModelManager*>(AllocateObject(0x1e8, 0x3f));
        fn_71011a870c(m);
        g_unk_71726b0cd8 = m;
    }
    return g_unk_71726b0cd8;
}

// Whether the description names an effect file.
static inline bool HasPath(CFilePathStrId path) {
    return path.data != &g_file_path_pool->empty;
}

// Has the model manager load the effect at `id` and gives it the component's size.
static inline UnkCreateEffect_l15439c* NewEffect(UnkCreateComponent_l15439c* self, CFilePathStrId path) {
    UnkCreateEffect_l15439c* effect =
        reinterpret_cast<UnkCreateEffect_l15439c*>(fn_71011a9c2c(ModelManager(), 8, &path, self->field_0x40, 1));
    if (effect) {
        effect->vtable->vf_0x90(effect, 0);
        effect->vtable->set_rate(effect, 1.0f);
        const f32 s = self->scale;
        const base::math::CVector3D scale{s, s, s};
        effect->vtable->set_scale(effect, scale);
    }
    return effect;
}

static inline f32 NonNegative(f32 v) {
    return v <= 0.0f ? 0.0f : v;
}

// A colour with every component clamped to be non-negative.
static inline CColor4F NonNegative(const CColor4F& v) {
    CColor4F out;
    out.r = NonNegative(v.r);
    out.g = NonNegative(v.g);
    out.b = NonNegative(v.b);
    out.a = NonNegative(v.a);
    return out;
}

static inline base::math::CVector3D Copy(const base::math::CVector3D& v) {
    return v;
}

void fn_710115439c(UnkCreateComponent_l15439c* self, UnkCreateDesc_l15439c* desc) {
    if (self->owner->blocked)
        return;
    if (!HasPath(desc->path))
        return;
    UnkCreateEffect_l15439c* effect = NewEffect(self, desc->path);
    if (!effect)
        return;

    const u32 part = desc->field_0x20;
    const base::math::CVector3D offset = Copy(desc->offset);
    const base::math::CVector3D rotation = g_unk_710164779c;
    {
        const CStrId anchor = desc->anchor;
        fn_710115217c(self, effect, 0, part, &g_empty_str_id, offset, rotation,
                      const_cast<char*>(anchor.Text()));
    }
    {
        const CStrId name = desc->name;
        CFXComponent_AddNamedEffect(reinterpret_cast<UnkRinkaControl_ovb0090*>(self),
                                    reinterpret_cast<UnkFxObject_ovb0041*>(effect),
                                    reinterpret_cast<UnkRinkaEntry_ruc**>(const_cast<CStrId*>(&name)), nullptr, 0);
    }

    if (effect->Kind() == 4 && !effect->on) {
        void* scene = self->owner->scene_holder->scene;
        if (scene)
            fn_71001457fc(effect, scene, 1);
    }
    effect->vtable->set_on(effect, true);
    effect->vtable->start(effect);
    if (desc->delay > 0.0f)
        effect->vtable->set_delay(effect, desc->delay);

    fn_71001f751c(reinterpret_cast<UnkMarkerShape_lab8b88*>(effect->shape), desc->size, desc->field_0x48,
                  desc->field_0x44);
    effect->color = NonNegative(CColor4F(desc->color));
    effect->field_0x1ac = desc->field_0x4c;
    effect->field_0x1ac = desc->field_0x50 != 0.0f;
    self->current = effect;
}
