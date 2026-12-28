// CFXComponent's unit (tools/tu_map.py unit 2712): creates the effect a description names at its place on the
// owner, adds it to the component under the description's name, sizes it and starts it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/color/CColor4F.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "game/CFXComponent.h"
#include "game/UnkModelManager.h"
#include "game/UnkTU132.h"
#include "game/UnkTU2739.h"
#include "types.h"

using base::color::CColor4F;
using base::global::CFilePathStrId;
using base::global::CStrId;
using base::math::CVector3D;
using base::math::Vector3;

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

// The effect to create.
struct UnkPlacedEffectDesc_l153d78 {
    u8 pad_0x0[0x10];
    CStrId name;          // 0x10
    u32 id;               // 0x18
    CFilePathStrId path;  // 0x20
    u32 part;             // 0x28
    CStrId place;         // 0x30
    Vector3 offset;       // 0x38
    Vector3 rotation;     // 0x44
    CVector3D scale;      // 0x50
    CStrId anchor;        // 0x60
    bool field_0x68;      // the place's name is not used
    f32 delay;            // 0x6c
};
static_assert(__builtin_offsetof(UnkPlacedEffectDesc_l153d78, anchor) == 0x60, "layout");
static_assert(__builtin_offsetof(UnkPlacedEffectDesc_l153d78, delay) == 0x6c, "layout");

static inline UnkModelManager* ModelManager() {
    if (!g_unk_71726b0cd8) {
        UnkModelManager* m = static_cast<UnkModelManager*>(AllocateObject(0x1e8, 0x3f));
        fn_71011a870c(m);
        g_unk_71726b0cd8 = m;
    }
    return g_unk_71726b0cd8;
}

// Has the model manager load the effect at `path` and gives it the component's size.
static inline UnkCreateEffect_l15439c* NewEffect(UnkCreateComponent_l15439c* self, u32 id, const CFilePathStrId& path) {
    UnkCreateEffect_l15439c* effect =
        reinterpret_cast<UnkCreateEffect_l15439c*>(fn_71011a9c2c(ModelManager(), id, &path, self->field_0x40, 1));
    if (effect) {
        effect->vtable->vf_0x90(effect, 0);
        effect->vtable->set_rate(effect, 1.0f);
        const f32 s = self->scale;
        const CVector3D scale{s, s, s};
        effect->vtable->set_scale(effect, scale);
    }
    return effect;
}

// The id's text, null for the empty id.
static inline const char* TextOrNull(const CStrId& id) {
    return id.data != &g_string_pool->empty ? id.Text() : nullptr;
}

static inline CVector3D Copy(const CVector3D& v) {
    return v;
}

static inline void Place(UnkCreateComponent_l15439c* self, UnkCreateEffect_l15439c* effect, u32 part, Vector3 offset,
                         Vector3 rotation, const char* anchor) {
    fn_7101154024(self, effect, part, reinterpret_cast<const CVector3D&>(offset),
                  reinterpret_cast<const CVector3D&>(rotation), anchor);
}

static inline void PlaceAt(UnkCreateComponent_l15439c* self, UnkCreateEffect_l15439c* effect, u32 part,
                           const CStrId& place, Vector3 offset, Vector3 rotation, const char* anchor) {
    fn_710115217c(self, effect, 0, part, &place, reinterpret_cast<const CVector3D&>(offset),
                  reinterpret_cast<const CVector3D&>(rotation), const_cast<char*>(anchor));
}

void fn_7101153d78(UnkCreateComponent_l15439c* self, UnkPlacedEffectDesc_l153d78* desc) {
    if (self->owner->blocked)
        return;
    const CFilePathStrId& path = desc->path;
    if (path.data == &g_file_path_pool->empty)
        return;

    UnkCreateEffect_l15439c* effect = NewEffect(self, desc->id, path);
    if (effect) {
        const Vector3 offset = desc->offset;
        const Vector3 rotation = desc->rotation;
        if (desc->field_0x68)
            Place(self, effect, desc->part, offset, rotation, TextOrNull(desc->anchor));
        else
            PlaceAt(self, effect, desc->part, desc->place, offset, rotation, TextOrNull(desc->anchor));

        const CVector3D scale = Copy(desc->scale);
        effect->vtable->set_scale(effect, scale);
        CFXComponent_AddNamedEffect(reinterpret_cast<UnkRinkaControl_ovb0090*>(self),
                                    reinterpret_cast<UnkFxObject_ovb0041*>(effect),
                                    reinterpret_cast<UnkRinkaEntry_ruc**>(&desc->name), nullptr, 0);

        if (effect->Kind() == 4 && !effect->on) {
            void* scene = self->owner->scene_holder->scene;
            if (scene)
                fn_71001457fc(effect, scene, 1);
        }
        effect->vtable->set_on(effect, true);
        effect->vtable->start(effect);
        if (desc->delay > 0.0f)
            effect->vtable->set_delay(effect, desc->delay);
    }
    self->current = effect;
}
