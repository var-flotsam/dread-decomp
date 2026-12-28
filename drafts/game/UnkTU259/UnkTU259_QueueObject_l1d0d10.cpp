// Unit 259 (the graphics system): queues the draw entries of one scene object, by the kind of object it is,
// and sorts each entry into the pass lists its material asks for.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/math/Matrix44.h"
#include "game/UnkTU258.h"
#include "game/UnkTU259.h"
#include "types.h"

struct UnkArg_71001931dc;
struct UnkBillboardDrawable;
struct UnkFlagOwner;
struct UnkGfxSubmit;
struct UnkGfxSubmitIdentity;
struct Unk_71001931dc;

void fn_71001931dc(Unk_71001931dc* self, UnkArg_71001931dc* arg);
bool fn_71001932dc(UnkFlagOwner* self);
bool fn_710019b534(UnkBillboardDrawable* self, u32 index);

// What draws each kind of entry.
void fn_71001c4720(UnkGfxSubmit* self);
void fn_71001c47c0(UnkGfxSubmitIdentity* self);
void fn_71001c4880(UnkGfxSubmit* self);
void fn_71001c49e0(UnkGfxSubmit* self);
void fn_71001c5100(UnkGfxSubmit* self);
void fn_71001c52c0(UnkGfxSubmit* self);
void fn_71001c54c0(UnkGfxSubmit* self);
void fn_71001c5a60(UnkGfxSubmit* self);
void fn_71001c5b60(UnkGfxSubmit* self);
void fn_71001c5da0(UnkGfxSubmit* self);
void fn_71001c5f30(UnkGfxSubmit* self);

struct UnkQueuedMaterial_l1d0d10 {
    u8 pad_0x0[0x18];
    u32 passes;  // 0x18
    u32 kind;    // 0x1c
    u8 pad_0x20[0x10];
    bool field_0x30;
    u8 pad_0x31[0x7f];
    u8 slot;  // 0xb0
    u8 pad_0xb1[0x9b];
    f32 color[4];  // 0x14c
};
static_assert(__builtin_offsetof(UnkQueuedMaterial_l1d0d10, color) == 0x14c, "UnkQueuedMaterial_l1d0d10 layout");

// A drawable with its material.
struct UnkQueuedPart_l1d0d10 {
    UnkBillboardDrawable* drawable;
    UnkQueuedMaterial_l1d0d10* material;
    void* field_0x10;
    u64 field_0x18;

    bool IsReady() { return fn_7100196e80(reinterpret_cast<UnkRenderCmd_b0247*>(this)); }
};
static_assert(sizeof(UnkQueuedPart_l1d0d10) == 0x20, "UnkQueuedPart_l1d0d10 layout");

struct UnkDrawEntry_l1d0d10 {
    u32 kind;
    void* source;                         // 0x8
    u32 passes;                           // 0x10
    UnkQueuedPart_l1d0d10* part;          // 0x18
    UnkQueuedMaterial_l1d0d10* material;  // 0x20
    s32 slot;                             // 0x28
    const base::math::Matrix44* matrix;   // 0x30
    u32 layer;                            // 0x38
    void (*draw)(UnkGfxSubmit* self);     // 0x40
    bool sorted;                          // 0x48
};
static_assert(sizeof(UnkDrawEntry_l1d0d10) == 0x50, "UnkDrawEntry_l1d0d10 layout");

struct UnkCamera_l1d0d10 {
    u8 pad_0x0[0xb4];
    u8 position[1];  // 0xb4
};

struct UnkGfxQueue_l1d0d10 {
    u8 pad_0x0[0x30];
    UnkCamera_l1d0d10* camera;  // 0x30
    u8 pad_0x38[0xa0];
    void* first_objects[4];  // 0xd8
    u32 first_object_count;  // 0xf8
    u8 pad_0xfc[4];
    void* second_objects[4];  // 0x100
    u32 second_object_count;  // 0x120
    u8 pad_0x124[4];
    UnkDrawEntry_l1d0d10 entries[0x2000];  // 0x128
    u32 entry_count;                       // 0xa0128
    UnkDrawEntry_l1d0d10* opaque[0x2000];  // 0xa0130
    u32 opaque_count;
    UnkDrawEntry_l1d0d10* blended[0x2000];  // 0xb0138
    u32 blended_count;
    UnkDrawEntry_l1d0d10* field_0xc0140[0x2000];
    u32 field_0xc0140_count;
    UnkDrawEntry_l1d0d10* field_0xd0148[0x2000];
    u32 field_0xd0148_count;
    UnkDrawEntry_l1d0d10* field_0xe0150[0x2000];
    u32 field_0xe0150_count;
    UnkDrawEntry_l1d0d10* field_0xf0158[0x2000];
    u32 field_0xf0158_count;
    UnkDrawEntry_l1d0d10* field_0x100160[0x2000];
    u32 field_0x100160_count;
    u8 pad_0x110164[0x317a99c - 0x110164];
    u32 mode;  // 0x317a99c
    u8 pad_0x317a9a0[0x3183658 - 0x317a9a0];
    u32 enabled_mask;  // 0x3183658

    // The entry's fields, by its index.
    void SetKind(u32 index, u32 kind) { entries[index].kind = kind; }
    void SetSource(u32 index, void* source) { entries[index].source = source; }
    void SetPasses(u32 index, u32 passes) { entries[index].passes = passes; }
    void SetPart(u32 index, UnkQueuedPart_l1d0d10* part) { entries[index].part = part; }
    void SetMaterial(u32 index, UnkQueuedMaterial_l1d0d10* material) { entries[index].material = material; }
    void SetSlot(u32 index, s32 slot) { entries[index].slot = slot; }
    void SetMatrix(u32 index, const base::math::Matrix44* matrix) { entries[index].matrix = matrix; }
    void SetLayer(u32 index, u32 layer) { entries[index].layer = layer; }
    void SetDraw(u32 index, void (*draw)(UnkGfxSubmit* self)) { entries[index].draw = draw; }
    void SetSorted(u32 index, bool sorted) { entries[index].sorted = sorted; }
    void SetDecalDraw(u32 index, bool flag) {
        if (flag)
            entries[index].draw = fn_71001c5b60;
        else
            entries[index].draw = fn_71001c5a60;
    }
    UnkDrawEntry_l1d0d10* Entry(u32 index) { return &entries[index]; }

    // The lists outside the material's passes.
    void AddTo_0xd0148(UnkDrawEntry_l1d0d10* entry) { field_0xd0148[field_0xd0148_count++] = entry; }
    void AddTo_0xe0150(UnkDrawEntry_l1d0d10* entry) { field_0xe0150[field_0xe0150_count++] = entry; }
    void AddTo_0xf0158(UnkDrawEntry_l1d0d10* entry) { field_0xf0158[field_0xf0158_count++] = entry; }
    void AddTo_0x100160(UnkDrawEntry_l1d0d10* entry) { field_0x100160[field_0x100160_count++] = entry; }

    // Lists the entry in the passes it draws in.
    void AddToPasses(u32 index) {
        if (entries[index].passes & 1)
            opaque[opaque_count++] = &entries[index];
        if (entries[index].passes & 0x10)
            opaque[opaque_count++] = &entries[index];
        if (entries[index].passes & 0xe)
            blended[blended_count++] = &entries[index];
    }
};
static_assert(__builtin_offsetof(UnkGfxQueue_l1d0d10, field_0x100160) == 0x100160, "UnkGfxQueue_l1d0d10 layout");
static_assert(__builtin_offsetof(UnkGfxQueue_l1d0d10, enabled_mask) == 0x3183658, "UnkGfxQueue_l1d0d10 layout");

// The scene object as the graphics system registers it.
struct UnkSceneObject_l1d0d10 {
    u32 kind;      // one bit
    u32 sub_kind;  // 0x4: one bit
    u32 layer;     // 0x8
    void* object;  // 0x10
    u32 mask;      // 0x18
};

struct UnkModel_l1d0d10 {
    u8 pad_0x0[0x34];
    u32 part_count;                // 0x34
    UnkQueuedPart_l1d0d10* parts;  // 0x38
    u8 pad_0x40[0x48];
    base::math::Matrix44 matrix;  // 0x88
    u8 pad_0xc8[0x28e8];
    bool field_0x29b0;
};
static_assert(__builtin_offsetof(UnkModel_l1d0d10, field_0x29b0) == 0x29b0, "UnkModel_l1d0d10 layout");

struct UnkModelObject_l1d0d10 {
    u8 pad_0x0[0x78];
    UnkModel_l1d0d10* model;  // 0x78
};

struct UnkEffect_l1d0d10 {
    u8 pad_0x0[0x28];
    u32 part_count;  // 0x28
    u8 pad_0x2c[0x44];
    UnkQueuedPart_l1d0d10** parts;  // 0x70
    u8 pad_0x78[0x50];
    u32 passes;  // 0xc8
    u8 pad_0xcc[0x18d];
    bool field_0x259;
};
static_assert(__builtin_offsetof(UnkEffect_l1d0d10, field_0x259) == 0x259, "UnkEffect_l1d0d10 layout");

struct UnkEffectObject_l1d0d10 {
    u8 pad_0x0[0x78];
    UnkEffect_l1d0d10* effect;  // 0x78
    u8 pad_0x80[0x60];
    bool field_0xe0;
};

struct UnkBillboardObject_l1d0d10 {
    u8 pad_0x0[0x80];
    UnkQueuedPart_l1d0d10 part;  // 0x80: material at 0x88, a count at 0x98
};

struct UnkBatch_l1d0d10 {
    u8 pad_0x0[0x130];
    u32 count;  // 0x130
};

struct UnkBatchObject_l1d0d10 {
    u8 pad_0x0[0x80];
    UnkBatch_l1d0d10* batch;  // 0x80
};

struct UnkDecalObject_l1d0d10 {
    u8 pad_0x0[0x1b0];
    UnkQueuedPart_l1d0d10 part;  // 0x1b0
    u8 pad_0x1d0[8];
    u32 field_0x1d8;
    u8 pad_0x1dc[0x194];
    bool field_0x370;
};
static_assert(__builtin_offsetof(UnkDecalObject_l1d0d10, field_0x370) == 0x370, "UnkDecalObject_l1d0d10 layout");

struct UnkMeshObject_l1d0d10 {
    u8 pad_0x0[0xa4];
    base::math::Matrix44 matrix;  // 0xa4
    u8 pad_0xe4[0xc];
    u8 mesh[8];       // 0xf0
    u32 index_count;  // 0xf8
    u8 pad_0xfc[0x1c];
    UnkQueuedMaterial_l1d0d10* material;  // 0x118
    bool ready;                           // 0x120
    bool visible;                         // 0x121
};
static_assert(__builtin_offsetof(UnkMeshObject_l1d0d10, material) == 0x118, "UnkMeshObject_l1d0d10 layout");

struct UnkOverlay_l1d0d10 {
    u8 pad_0x0[0x20];
    UnkQueuedMaterial_l1d0d10* material;  // 0x20
    base::math::Matrix44 matrix;  // 0x28
    u8 pad_0x68[4];
    s32 stage;  // 0x6c
    f32 alpha;  // 0x70
};

struct UnkOverlayObject_l1d0d10 {
    u8 pad_0x0[0x78];
    UnkOverlay_l1d0d10* overlay;  // 0x78
    u8 pad_0x80[8];
    bool visible;  // 0x88
};

void fn_71001d0d10(void* system, UnkMaskedEntry_b67a1* masked) {
    UnkGfxQueue_l1d0d10* self = static_cast<UnkGfxQueue_l1d0d10*>(system);
    const UnkSceneObject_l1d0d10* scene = reinterpret_cast<const UnkSceneObject_l1d0d10*>(masked);
    if ((scene->mask & self->enabled_mask) == scene->mask) {
        switch (scene->kind) {
            case 0x2: {
                UnkModel_l1d0d10* model = static_cast<UnkModelObject_l1d0d10*>(scene->object)->model;
                u32 count = model->part_count;
                for (u32 i = 0; i < count; ++i) {
                    UnkQueuedPart_l1d0d10* part = &model->parts[i];
                    if (!part->IsReady())
                        continue;
                    u32 index = self->entry_count++;
                    UnkDrawEntry_l1d0d10* entry = self->Entry(index);
                    UnkQueuedMaterial_l1d0d10* material = part->material;
                    self->SetKind(index, 0);
                    self->SetSource(index, model);
                    self->SetPasses(index, material->passes);
                    self->SetSorted(index, true);
                    self->SetDraw(index, fn_71001c4720);
                    self->SetMatrix(index, &model->matrix);
                    self->SetPart(index, part);
                    self->SetMaterial(index, material);
                    self->SetSlot(index, -1);
                    self->SetLayer(index, scene->layer);
                    if (material->kind >= 0x37 && material->kind <= 0x3c && material->passes == 1 && material->field_0x30)
                        self->AddTo_0xd0148(entry);
                    else
                        self->AddToPasses(index);
                    if (model->field_0x29b0)
                        self->AddTo_0x100160(entry);
                }
                break;
            }
            case 0x20:
                switch (scene->sub_kind) {
                    case 0x800: {
                        if (self->mode != 0)
                            break;
                        UnkEffectObject_l1d0d10* object = static_cast<UnkEffectObject_l1d0d10*>(scene->object);
                        UnkEffect_l1d0d10* effect = object->effect;
                        if (!fn_71001932dc(reinterpret_cast<UnkFlagOwner*>(effect)) || !effect->field_0x259)
                            break;
                        if (!object->field_0xe0)
                            fn_71001931dc(reinterpret_cast<Unk_71001931dc*>(effect),
                                          reinterpret_cast<UnkArg_71001931dc*>(self->camera->position));
                        u32 count = effect->part_count;
                        u32 passes = effect->passes;
                        for (u32 i = 0; i < count; ++i) {
                            UnkQueuedPart_l1d0d10* part = effect->parts[i];
                            UnkBillboardDrawable* drawable = part->drawable;
                            if (!part->IsReady() || !fn_710019b534(drawable, 0))
                                continue;
                            u32 index = self->entry_count++;
                            self->SetKind(index, 5);
                            self->SetSource(index, effect);
                            self->SetPasses(index, passes);
                            self->SetMatrix(index, nullptr);
                            self->SetSorted(index, false);
                            self->SetDraw(index, reinterpret_cast<void (*)(UnkGfxSubmit*)>(fn_71001c47c0));
                            self->SetPart(index, part);
                            self->SetMaterial(index, part->material);
                            self->SetSlot(index, -1);
                            self->SetLayer(index, scene->layer);
                            self->AddToPasses(index);
                        }
                        break;
                    }
                    case 0x4000: {
                        UnkBillboardObject_l1d0d10* object = static_cast<UnkBillboardObject_l1d0d10*>(scene->object);
                        if ((u32)object->part.field_0x18 == 0)
                            break;
                        UnkQueuedMaterial_l1d0d10* material = object->part.material;
                        if (material->color[0] > 0.001f || material->color[1] > 0.001f || material->color[2] > 0.001f ||
                            material->color[3] > 0.001f) {
                            UnkQueuedPart_l1d0d10* part = &object->part;
                            u32 passes = material->passes;
                            u32 index = self->entry_count++;
                            self->SetKind(index, 6);
                            self->SetSource(index, part);
                            self->SetPasses(index, passes);
                            self->SetPart(index, nullptr);
                            self->SetMaterial(index, nullptr);
                            self->SetSlot(index, material->slot - 1);
                            self->SetMatrix(index, nullptr);
                            self->SetSorted(index, false);
                            self->SetDraw(index, fn_71001c4880);
                            self->SetLayer(index, scene->layer);
                            self->AddToPasses(index);
                        }
                        break;
                    }
                }
                break;
            case 0x80: {
                u32 index = self->entry_count++;
                UnkDrawEntry_l1d0d10* entry = self->Entry(index);
                UnkModel_l1d0d10* model = static_cast<UnkModelObject_l1d0d10*>(scene->object)->model;
                entry->kind = 3;
                self->SetSource(index, model);
                self->SetPasses(index, 2);
                self->SetMatrix(index, nullptr);
                self->SetPart(index, nullptr);
                self->SetMaterial(index, nullptr);
                self->SetSlot(index, 0);
                self->SetDraw(index, fn_71001c49e0);
                self->SetSorted(index, false);
                self->SetLayer(index, scene->layer);
                self->AddToPasses(index);
                break;
            }
            case 0x100: {
                u32 index = self->entry_count++;
                UnkDrawEntry_l1d0d10* entry = self->Entry(index);
                UnkModel_l1d0d10* model = static_cast<UnkModelObject_l1d0d10*>(scene->object)->model;
                entry->kind = 4;
                self->SetSource(index, model);
                self->SetPasses(index, 2);
                self->SetMatrix(index, nullptr);
                self->SetSorted(index, false);
                self->SetSlot(index, 0);
                self->SetPart(index, nullptr);
                self->SetMaterial(index, nullptr);
                self->SetDraw(index, fn_71001c52c0);
                self->SetLayer(index, scene->layer);
                self->AddToPasses(index);
                break;
            }
            case 0x200: {
                u32 index = self->entry_count++;
                UnkDrawEntry_l1d0d10* entry = self->Entry(index);
                UnkModel_l1d0d10* model = static_cast<UnkModelObject_l1d0d10*>(scene->object)->model;
                entry->kind = 7;
                self->SetSource(index, model);
                self->SetPasses(index, 2);
                self->SetMatrix(index, nullptr);
                self->SetSorted(index, false);
                self->SetSlot(index, 0);
                self->SetPart(index, nullptr);
                self->SetMaterial(index, nullptr);
                self->SetDraw(index, fn_71001c54c0);
                self->SetLayer(index, scene->layer);
                self->AddToPasses(index);
                break;
            }
            case 0x800: {
                UnkDecalObject_l1d0d10* object = static_cast<UnkDecalObject_l1d0d10*>(scene->object);
                if (object->field_0x1d8 == 0 || !object->part.IsReady())
                    break;
                u32 index = self->entry_count++;
                UnkDrawEntry_l1d0d10* entry = self->Entry(index);
                u32 passes = object->part.material->passes;
                entry->kind = 9;
                self->SetSource(index, &object->part);
                self->SetPasses(index, passes);
                self->SetPart(index, &object->part);
                self->SetMaterial(index, object->part.material);
                self->SetSlot(index, -1);
                self->SetMatrix(index, nullptr);
                self->SetSorted(index, false);
                self->SetLayer(index, scene->layer);
                self->AddToPasses(index);
                self->SetDecalDraw(index, object->field_0x370);
                break;
            }
            case 0x1000: {
                UnkBatch_l1d0d10* batch = static_cast<UnkBatchObject_l1d0d10*>(scene->object)->batch;
                if (batch->count == 0)
                    break;
                u32 index = self->entry_count++;
                UnkDrawEntry_l1d0d10* entry = self->Entry(index);
                entry->kind = 2;
                self->SetSource(index, batch);
                self->SetPasses(index, 2);
                self->SetMatrix(index, nullptr);
                self->SetPart(index, nullptr);
                self->SetMaterial(index, nullptr);
                self->SetSlot(index, 0);
                self->SetDraw(index, fn_71001c5100);
                self->SetSorted(index, false);
                self->SetLayer(index, scene->layer);
                self->AddToPasses(index);
                break;
            }
            case 0x2000: {
                UnkMeshObject_l1d0d10* object = static_cast<UnkMeshObject_l1d0d10*>(scene->object);
                if (!object->visible || !object->ready || object->index_count == 0)
                    break;
                void* mesh = object->mesh;
                const base::math::Matrix44* matrix = &object->matrix;
                u32 index = self->entry_count++;
                UnkDrawEntry_l1d0d10* entry = self->Entry(index);
                UnkQueuedMaterial_l1d0d10* material = object->material;
                entry->kind = 0xb;
                self->SetSource(index, mesh);
                self->SetPasses(index, material->passes);
                self->SetSorted(index, true);
                self->SetDraw(index, fn_71001c5da0);
                self->SetMatrix(index, matrix);
                self->SetPart(index, nullptr);
                self->SetMaterial(index, material);
                self->SetSlot(index, -1);
                self->SetLayer(index, scene->layer);
                self->AddToPasses(index);
                break;
            }
            case 0x4000:
                if (self->first_object_count < 4) {
                    self->first_objects[self->first_object_count] = scene->object;
                    ++self->first_object_count;
                }
                break;
            case 0x8000:
                self->second_objects[self->second_object_count] = scene->object;
                ++self->second_object_count;
                break;
            case 0x10000: {
                UnkOverlayObject_l1d0d10* object = static_cast<UnkOverlayObject_l1d0d10*>(scene->object);
                if (!object || !object->visible)
                    break;
                UnkOverlay_l1d0d10* overlay = object->overlay;
                if (overlay->alpha > 0.0f) {
                    const base::math::Matrix44* matrix = &overlay->matrix;
                    u32 index = self->entry_count++;
                    UnkDrawEntry_l1d0d10* entry = self->Entry(index);
                    UnkQueuedMaterial_l1d0d10* material = overlay->material;
                    self->SetKind(index, 0xc);
                    self->SetSource(index, overlay);
                    self->SetPasses(index, material->passes);
                    self->SetSorted(index, true);
                    self->SetDraw(index, fn_71001c5f30);
                    self->SetMatrix(index, matrix);
                    self->SetPart(index, nullptr);
                    self->SetMaterial(index, material);
                    self->SetSlot(index, -1);
                    self->SetLayer(index, scene->layer);
                    switch (overlay->stage) {
                        case 1:
                            self->AddTo_0xf0158(entry);
                            break;
                        case 0:
                            self->AddTo_0xe0150(entry);
                            break;
                    }
                }
                break;
            }
        }
    }
}
