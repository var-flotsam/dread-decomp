// Unit 299: renders the shadows of a frame's lights. The lights that cast one are gathered from the frame's
// items, the casters from the scene's objects, and each light's target is drawn with the renderer of its size
// (0x80, 0x100 or 0x200).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/UnkZeroVector3.h"
#include "game/UnkTU179.h"
#include "types.h"

using base::global::CRntVector;
using base::math::CVector3D;

struct UnkUnit227Values;
struct UnkSlotTable_l1ea098;
struct UnkOwner_l1ea098;
struct UnkBinder_l1ea1e8;
struct UnkBoundObj_l1ea1e8;

struct UnkMatrix_l210a04 {
    f32 m[16];

    UnkMatrix_l210a04& operator=(const UnkMatrix_l210a04& other) {
        for (u32 i = 0; i < 16; ++i)
            m[i] = other.m[i];
        return *this;
    }
};

struct UnkShadowInfo_l210a04 {
    u8 pad_0x0[0x110];
    f32 scale;  // 0x110
    u8 pad_0x114[0x4];
    u32 field_0x118;
    u32 field_0x11c;
    u32 field_0x120;
    u32 field_0x124;
    u8 pad_0x128[0x8];
    void* texture;             // 0x130
    UnkMatrix_l210a04 matrix;  // 0x138
    u8 pad_0x178[0x42];
    bool enabled;  // 0x1ba
    u8 pad_0x1bb[0x3];
    bool field_0x1be;  // draws the filtered casters
};
static_assert(__builtin_offsetof(UnkShadowInfo_l210a04, texture) == 0x130, "layout");
static_assert(__builtin_offsetof(UnkShadowInfo_l210a04, enabled) == 0x1ba, "layout");
static_assert(__builtin_offsetof(UnkShadowInfo_l210a04, field_0x1be) == 0x1be, "layout");

struct UnkLight_l210a04 {
    u32 field_0x0;
    u32 size;  // 0x4
    u8 pad_0x8[0x70];
    UnkShadowInfo_l210a04* shadow;  // 0x78
    u8 pad_0x80[0x60];
    bool visible;  // 0xe0
};
static_assert(__builtin_offsetof(UnkLight_l210a04, visible) == 0xe0, "layout");

struct UnkModel_l210a04 {
    u8 pad_0x0[0x35c];
    bool casts;  // 0x35c
    u8 pad_0x35d[0x4];
    bool field_0x361;
};

struct UnkLightItem_l210a04 {
    u32 kind;  // 0x10 for a light
    u8 pad_0x4[0xc];
    UnkLight_l210a04* light;
};
struct UnkModelItem_l210a04 {
    u32 kind;  // 2 for a model
    u8 pad_0x4[0xc];
    UnkModel_l210a04* model;
};

struct UnkObject_l210a04 {
    void** vtable;
    u8 pad_0x8[0xed];
    bool field_0xf5;

    UnkModelItem_l210a04* vf_0x88() {
        return reinterpret_cast<UnkModelItem_l210a04* (*)(UnkObject_l210a04*)>(vtable[0x88 / 8])(this);
    }
};

struct UnkObjectSource_l210a04 {
    void** vtable;

    UnkObject_l210a04** vf_0x68(u32* count) {
        return reinterpret_cast<UnkObject_l210a04** (*)(UnkObjectSource_l210a04*, u32*)>(vtable[0x68 / 8])(this, count);
    }
};

struct UnkInstance_l210a04 {
    UnkModel_l210a04* model;
};
struct UnkInstanceList_l210a04 {
    UnkInstance_l210a04** data;
    u8 pad_0x8[0xa8];
    u32 count;       // 0xb0
    u32 used_count;  // 0xb4
};
struct UnkScene_l210a04 {
    u8 pad_0x0[0x588048];
    UnkInstance_l210a04* used[50000];  // 0x588048
    UnkInstanceList_l210a04 instances;  // 0x5e9ac8
};
static_assert(__builtin_offsetof(UnkScene_l210a04, instances) == 0x5e9ac8, "layout");

template <class T>
struct UnkSpan_l210a04 {
    T* data;
    u32 count;

    void Set(T* d, u32 n) {
        data = d;
        count = n;
    }
};

struct UnkViewport_l210a04 {
    u32 x = 0;
    u32 y = 0;
    u32 width = 0;
    u32 height = 0;
    f32 min_depth = 0.0f;
    f32 max_depth = 1.0f;
};

struct UnkRenderer_l210a04 {
    void** vtable;
    bool field_0x8;
    u8 pad_0x9[0xf];
    UnkSpan_l210a04<UnkLightItem_l210a04*> items;       // 0x18
    UnkSpan_l210a04<UnkInstance_l210a04*> instances;    // 0x28
    UnkSpan_l210a04<UnkModelItem_l210a04*> models;      // 0x38
    UnkSpan_l210a04<UnkInstance_l210a04*> casters;      // 0x48
    u8 pad_0x58[0x14];
    UnkMatrix_l210a04 matrix;  // 0x6c
    u8 pad_0xac[0x4];
    UnkBoundTarget* target;  // 0xb0
    u32 field_0xb8;
    u32 field_0xbc;
    u32 width;   // 0xc0
    u32 height;  // 0xc4
    bool field_0xc8;

    void Draw(void* context, void* arg, const UnkViewport_l210a04* viewport, u32 a, bool b, const CVector3D& color,
              f32 depth) {
        reinterpret_cast<void (*)(UnkRenderer_l210a04*, void*, void*, const UnkViewport_l210a04*, u32, bool,
                                  const CVector3D&, f32)>(vtable[0x20 / 8])(this, context, arg, viewport, a, b, color,
                                                                            depth);
    }
    void vf_0x50() { reinterpret_cast<void (*)(UnkRenderer_l210a04*)>(vtable[0x50 / 8])(this); }
    void SetLight(UnkLight_l210a04* light) {
        reinterpret_cast<void (*)(UnkRenderer_l210a04*, UnkLight_l210a04*)>(vtable[0x90 / 8])(this, light);
    }
    void* Texture() { return field_0x8 ? nullptr : fn_710015c450(target); }
};
static_assert(__builtin_offsetof(UnkRenderer_l210a04, matrix) == 0x6c, "layout");
static_assert(__builtin_offsetof(UnkRenderer_l210a04, target) == 0xb0, "layout");

struct UnkContext_l210a04 {
    u8 pad_0x0[0x108];
    void* field_0x108;
};

struct UnkShadows_l210a04 {
    u8 pad_0x0[0x8];
    UnkContext_l210a04* context;
    u8 pad_0x10[0x18];
    CRntVector<UnkLightItem_l210a04*> items;       // 0x28
    CRntVector<UnkLight_l210a04*> lights;          // 0x50
    CRntVector<UnkLight_l210a04*> kept_lights;     // 0x78
    CRntVector<UnkModelItem_l210a04*> models;      // 0xa0
    CRntVector<UnkModelItem_l210a04*> kept_models;  // 0xc8
    CRntVector<UnkInstance_l210a04*> kept_instances;  // 0xf0
    u8 pad_0x118[0x8];
    UnkRenderer_l210a04* medium;  // 0x120
    UnkRenderer_l210a04* small;   // 0x128
    UnkRenderer_l210a04* large;   // 0x130
};
static_assert(__builtin_offsetof(UnkShadows_l210a04, medium) == 0x120, "layout");

// How many lights each renderer drew.
struct UnkShadowCounts_l210a04 {
    u32 large;
    u32 medium;
    u32 small;
};
__attribute__((visibility("hidden"))) extern UnkShadowCounts_l210a04 g_unk_716e598e9c;
__attribute__((visibility("hidden"))) extern char g_unk_716e598ed0[];  // the targets kept between frames
__attribute__((visibility("hidden"))) extern f32 g_unk_7101a20088;

bool fn_710019fd3c(const UnkUnit227Values* self);
void fn_71001ea1e8(UnkBinder_l1ea1e8& self, const CRntVector<UnkBoundObj_l1ea1e8*>* objs);
bool fn_71001ea098(UnkSlotTable_l1ea098* table, UnkOwner_l1ea098* owner);
UnkBoundTarget* fn_71001ea0ec(UnkSlotTable_l1ea098* table, UnkOwner_l1ea098* owner);
// CRntVector::GrowAt, out of line.
UnkLightItem_l210a04** fn_71002112f0(CRntVector<UnkLightItem_l210a04*>* self, u32 index);
UnkLight_l210a04** fn_7100211440(CRntVector<UnkLight_l210a04*>* self, u32 index);

static inline UnkSlotTable_l1ea098* Targets() { return reinterpret_cast<UnkSlotTable_l1ea098*>(g_unk_716e598ed0); }

bool fn_7100210a04(UnkShadows_l210a04* self, UnkObjectSource_l210a04* source, UnkScene_l210a04* scene) {
    g_unk_716e598e9c.large = 0;
    g_unk_716e598e9c.medium = 0;
    g_unk_716e598e9c.small = 0;
    self->medium->SetLight(nullptr);
    self->large->SetLight(nullptr);
    self->small->SetLight(nullptr);

    self->lights.count = 0;
    self->kept_lights.count = 0;
    u32 item_count = self->items.count;
    for (u32 i = 0; i < item_count; ++i) {
        UnkLightItem_l210a04* item = *fn_71002112f0(&self->items, i);
        if (item->kind != 0x10)
            continue;
        UnkLight_l210a04* light = item->light;
        if (light->visible && light->shadow->enabled &&
            fn_710019fd3c(reinterpret_cast<const UnkUnit227Values*>(light->shadow))) {
            self->lights.PushBack(light);
            if (light->shadow->field_0x1be)
                self->kept_lights.PushBack(light);
        }
    }

    u32 light_count = self->lights.count;
    if (light_count == 0)
        return false;
    fn_71001ea1e8(reinterpret_cast<UnkBinder_l1ea1e8&>(g_unk_716e598ed0),
                  reinterpret_cast<const CRntVector<UnkBoundObj_l1ea1e8*>*>(&self->kept_lights));

    UnkInstanceList_l210a04* instances = &scene->instances;
    self->models.count = 0;
    self->kept_models.count = 0;
    {
        u32 count = 0;
        UnkObject_l210a04** objects = source->vf_0x68(&count);
        for (u32 i = 0; i < count; ++i) {
            if (!objects[i]->field_0xf5)
                continue;
            UnkModelItem_l210a04* item = objects[i]->vf_0x88();
            if (item->kind == 2 && item->model->casts) {
                self->models.PushBack(item);
                if (!item->model->field_0x361)
                    self->kept_models.PushBack(item);
            }
        }
    }
    self->kept_instances.count = 0;
    u32 used_count = instances->used_count;
    for (u32 i = 0; i < used_count; ++i) {
        UnkInstance_l210a04* instance = scene->used[i];
        if (!instance->model->field_0x361)
            self->kept_instances.PushBack(instance);
    }

    for (u32 i = 0; i < light_count; ++i) {
        UnkLight_l210a04* light = *fn_7100211440(&self->lights, i);
        light->shadow->texture = nullptr;
        UnkRenderer_l210a04* renderer;
        switch (light->size) {
        case 0x100:
            renderer = self->medium;
            ++g_unk_716e598e9c.medium;
            break;
        case 0x80:
            renderer = self->small;
            ++g_unk_716e598e9c.small;
            break;
        case 0x200:
            renderer = self->large;
            ++g_unk_716e598e9c.large;
            break;
        default:
            continue;
        }
        if (!renderer)
            continue;
        bool kept = fn_71001ea098(Targets(), reinterpret_cast<UnkOwner_l1ea098*>(light));
        UnkBoundTarget* target = fn_71001ea0ec(Targets(), reinterpret_cast<UnkOwner_l1ea098*>(light));
        if (!target)
            continue;
        if (kept) {
            light->shadow->texture = fn_710015c450(target);
            continue;
        }
        renderer->target = target;
        fn_710015c420(target, &renderer->width, &renderer->height);
        renderer->SetLight(light);
        renderer->items.Set(self->items.data, self->items.count);
        renderer->instances.Set(instances->data, instances->count);
        f32 scale;
        if (light->shadow->field_0x1be) {
            renderer->models.Set(self->kept_models.data, self->kept_models.count);
            renderer->casters.Set(self->kept_instances.data, self->kept_instances.count);
            scale = light->shadow->scale;
        } else {
            renderer->models.Set(self->models.data, self->models.count);
            renderer->casters.Set(instances->data, instances->count);
            scale = g_unk_7101a20088 * light->shadow->scale;
        }
        UnkViewport_l210a04 viewport;
        fn_710015c420(target, &viewport.width, &viewport.height);
        viewport.width = static_cast<u32>(scale * static_cast<f32>(viewport.width));
        viewport.height = static_cast<u32>(scale * static_cast<f32>(viewport.height));
        renderer->field_0xc8 = false;
        renderer->Draw(self->context->field_0x108, nullptr, &viewport, 0, true, CVector3D(g_unk_710164779c), 1.0f);

        void* texture = renderer->Texture();
        u32 b8 = renderer->field_0xb8;
        u32 bc = renderer->field_0xbc;
        u32 width = renderer->width;
        u32 height = renderer->height;
        light->shadow->texture = texture;
        light->shadow->matrix = renderer->matrix;
        UnkShadowInfo_l210a04* shadow = light->shadow;
        shadow->field_0x118 = bc;
        shadow->field_0x11c = b8;
        shadow = light->shadow;
        shadow->field_0x120 = width;
        shadow->field_0x124 = height;
        renderer->vf_0x50();
    }
    return true;
}
