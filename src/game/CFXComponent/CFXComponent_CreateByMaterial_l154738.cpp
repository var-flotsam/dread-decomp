// CFXComponent's unit: creates the effects a description's path stands for, one per material of the floor. A
// description without a name shows only the current material's; one with a name adds them all, each under the
// name with its material's appended, and records them as a group.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "game/CCollisionMaterialCacheComponent.h"
#include "game/CFXComponent.h"
#include "game/UnkModelManager.h"
#include "game/UnkTU132.h"
#include "game/UnkTU1428.h"
#include "game/UnkTU2739.h"
#include "game/UnkTU57.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntString;
using base::global::CRntVector;
using base::global::CStrId;
using base::math::CVector3D;
using base::math::Vector3;

struct UnkFxList_l78f9a8;
template <class V>
struct UnkIdMap;
struct UnkOwnedList;
void fn_7101157f00(UnkIdMap<UnkOwnedList>* self, u32 capacity);

// The materials' names.
extern const char* const g_unk_7101cb3908[16] __attribute__((visibility("hidden")));

struct UnkCreateEffect_l154738;
struct UnkCreateEffectVtable_l154738 {
    void* unk_0x0[4];
    void (*set_scale)(UnkCreateEffect_l154738* self, const base::math::CVector3D& scale);  // 0x20
    void* unk_0x28[3];
    void (*set_on)(UnkCreateEffect_l154738* self, bool on);  // 0x40
    void* unk_0x48[9];
    void (*vf_0x90)(UnkCreateEffect_l154738* self, u32 value);  // 0x90
    void (*set_rate)(UnkCreateEffect_l154738* self, f32 rate);  // 0x98
    void* unk_0xa0[15];
    void (*start)(UnkCreateEffect_l154738* self);  // 0x118
    void* unk_0x120[4];
    void (*set_delay)(UnkCreateEffect_l154738* self, f32 delay);  // 0x140
};
static_assert(__builtin_offsetof(UnkCreateEffectVtable_l154738, set_delay) == 0x140, "vtable layout");

struct UnkCreateEffect_l154738 {
    UnkCreateEffectVtable_l154738* vtable;
    u32 flags;  // 0x8; the kind in the top byte
    u8 pad_0xc[0x10d];
    u8 on;  // 0x119

    u32 Kind() const { return flags >> 24; }
};
static_assert(__builtin_offsetof(UnkCreateEffect_l154738, on) == 0x119, "UnkCreateEffect_l154738 layout");

// An effect of the path's list and the material it is for.
struct UnkVariant_l154738 {
    s32 material;
    CFilePathStrId path;  // 0x8
};

struct UnkVariantList_l154738 {
    UnkVariant_l154738* data;
    u32 count;

    UnkVariant_l154738* begin() { return data; }
    UnkVariant_l154738* end() { return data + count; }
};

// An id that can be moved from, which leaves it empty.
struct UnkPartName_l154738 : base::global::StrIdBase {
    explicit UnkPartName_l154738(const CStrId& other) : StrIdBase(other) {
        if (&g_string_pool->empty != data)
            ++data->ref_count;
    }
    UnkPartName_l154738(UnkPartName_l154738&& other) : StrIdBase(other) { other.data = &g_string_pool->empty; }
    ~UnkPartName_l154738() {
        if (base::global::StringPool* pool = g_string_pool) {
            if (data && data != &pool->empty) {
                --data->ref_count;
                if (data->ref_count == 0) {
                    StringPool_Release(pool, data);
                    pool = g_string_pool;
                }
            }
            data = &pool->empty;
        }
    }
};

// A part of a group: a material and the name its effect was added under.
struct UnkGroupPart_l154738 {
    s32 material;
    UnkPartName_l154738 name;  // 0x8

    UnkGroupPart_l154738(s32 material, const CStrId& name) : material(material), name(name) {}
    UnkGroupPart_l154738(UnkGroupPart_l154738&& other)
        : material(other.material), name(static_cast<UnkPartName_l154738&&>(other.name)) {}
};

namespace {

// The parts under one name.
struct UnkGroup_l154738 : CRntVector<UnkGroupPart_l154738> {
    using CRntVector::CRntVector;
    UnkGroup_l154738(UnkGroup_l154738&& other) : CRntVector(static_cast<CRntVector&&>(other)) {}
    ~UnkGroup_l154738() { Free(); }
};

// A group being filled.
struct UnkGroupBuilder_l154738 : UnkGroup_l154738 {
    using UnkGroup_l154738::UnkGroup_l154738;

    void Push(UnkGroupPart_l154738&& part) {
        const u32 n = count;
        u32 grown = capacity;
        if (grown <= n && step != 0)
            grown = GrownCapacity(n);
        if (static_cast<s32>(n) >= static_cast<s32>(grown))
            for (;;) {
            }
        Reserve(grown);
        new (&data[count]) UnkGroupPart_l154738(static_cast<UnkGroupPart_l154738&&>(part));
        ++count;
    }
};

}  // namespace

// The groups by name.
struct UnkGroups_l154738 {
    UnkGroup_l154738* values;
    CStrId* keys;
    u32 count;
    u32 capacity;
    u32 step;

    void Add(const CStrId& key, UnkGroup_l154738&& value) {
        if (count == capacity)
            fn_7101157f00(reinterpret_cast<UnkIdMap<UnkOwnedList>*>(this), count + step);
        new (&keys[count]) CStrId(key);
        new (&values[count]) UnkGroup_l154738(static_cast<UnkGroup_l154738&&>(value));
        ++count;
    }
};

struct UnkCreateScene_l154738 {
    u8 pad_0x0[0x50];
    void* scene;  // 0x50
};

struct UnkCreateOwner_l154738 {
    u8 pad_0x0[0x1b5];
    bool blocked;  // 0x1b5
    u8 pad_0x1b6[0x72];
    UnkCreateScene_l154738* scene_holder;  // 0x228
};

struct UnkCreateComponent_l154738 {
    u8 pad_0x0[0x30];
    UnkCreateOwner_l154738* owner;  // 0x30
    u8 pad_0x38[0x8];
    u32 field_0x40;
    u8 pad_0x44[0x8];
    f32 scale;  // 0x4c
    u8 pad_0x50[0x28];
    UnkGroups_l154738 groups;  // 0x78
    u8 pad_0x98[0x8];
    UnkCreateEffect_l154738* current;  // 0xa0
};
static_assert(__builtin_offsetof(UnkCreateComponent_l154738, current) == 0xa0, "UnkCreateComponent_l154738 layout");

// The effect to create.
struct UnkPlacedEffectDesc_l154738 {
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
static_assert(__builtin_offsetof(UnkPlacedEffectDesc_l154738, anchor) == 0x60, "layout");
static_assert(__builtin_offsetof(UnkPlacedEffectDesc_l154738, delay) == 0x6c, "layout");

static inline UnkModelManager* ModelManager() {
    if (!g_unk_71726b0cd8) {
        UnkModelManager* m = static_cast<UnkModelManager*>(AllocateObject(0x1e8, 0x3f));
        fn_71011a870c(m);
        g_unk_71726b0cd8 = m;
    }
    return g_unk_71726b0cd8;
}

// Has the model manager load the effect at `path` and gives it the component's size.
static inline UnkCreateEffect_l154738* NewEffect(UnkCreateComponent_l154738* self, u32 id, const CFilePathStrId& path) {
    UnkCreateEffect_l154738* effect =
        reinterpret_cast<UnkCreateEffect_l154738*>(fn_71011a9c2c(ModelManager(), id, &path, self->field_0x40, 1));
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

static inline const CRntString& StringOf(const CStrId& id) {
    ++id.data->reads;
    return id.data->String();
}

static inline bool IsEmpty(const CRntString& string) {
    return !string.data || !*string.data;
}

static inline const char* MaterialName(s32 material) {
    return static_cast<u32>(material) < 16 ? g_unk_7101cb3908[material] : g_empty_text;
}

static inline CRntString Concat(const CRntString& a, const char* b) {
    return CRntString_ConcatCString(&a, b);
}

static inline void SetScale(UnkCreateEffect_l154738* effect, CVector3D scale) {
    effect->vtable->set_scale(effect, scale);
}

static inline void Place(UnkCreateComponent_l154738* self, UnkCreateEffect_l154738* effect, u32 part, Vector3 offset,
                         Vector3 rotation, const char* anchor) {
    fn_7101154024(self, effect, part, reinterpret_cast<const CVector3D&>(offset),
                  reinterpret_cast<const CVector3D&>(rotation), anchor);
}

static inline void PlaceAt(UnkCreateComponent_l154738* self, UnkCreateEffect_l154738* effect, u32 part,
                           const CStrId& place, Vector3 offset, Vector3 rotation, const char* anchor) {
    fn_710115217c(self, effect, 0, part, &place, reinterpret_cast<const CVector3D&>(offset),
                  reinterpret_cast<const CVector3D&>(rotation), const_cast<char*>(anchor));
}

static inline void AddNamed(UnkCreateComponent_l154738* self, UnkCreateEffect_l154738* effect, CStrId* name) {
    CFXComponent_AddNamedEffect(reinterpret_cast<UnkRinkaControl_ovb0090*>(self),
                                reinterpret_cast<UnkFxObject_ovb0041*>(effect),
                                reinterpret_cast<UnkRinkaEntry_ruc**>(name), nullptr, 0);
}

// Shows the effect, attaching a scene-bound one to the owner's scene.
static inline void Show(UnkCreateComponent_l154738* self, UnkCreateEffect_l154738* effect) {
    if (effect->Kind() == 4 && !effect->on) {
        if (void* scene = self->owner->scene_holder->scene)
            fn_71001457fc(effect, scene, 1);
    }
    effect->vtable->set_on(effect, true);
}

// Hides it, detaching it.
static inline void Hide(UnkCreateComponent_l154738* self, UnkCreateEffect_l154738* effect) {
    if (effect->Kind() == 4 && effect->on) {
        if (void* scene = self->owner->scene_holder->scene)
            fn_710014580c(effect, scene);
    }
    effect->vtable->set_on(effect, false);
}

struct UnkLandingWorld_ovb0131;
struct UnkMaterialFXLinkEvent_ovb0131;

void fn_7101154738(UnkLandingWorld_ovb0131* component, UnkMaterialFXLinkEvent_ovb0131* event) {
    auto* self = reinterpret_cast<UnkCreateComponent_l154738*>(component);
    auto* desc = reinterpret_cast<UnkPlacedEffectDesc_l154738*>(event);
    if (self->owner->blocked)
        return;
    const CFilePathStrId& path = desc->path;
    if (path.data == &g_file_path_pool->empty)
        return;
    if (!fn_710094c9ac(reinterpret_cast<UnkEventOwner_m_ovb0137*>(self->owner)))
        return;

    const u32 current = fn_7100798e88();
    ModelManager();
    auto* variants = reinterpret_cast<UnkVariantList_l154738*>(fn_71011a7fcc(&path));
    const CRntString& name = StringOf(desc->name);
    const bool unnamed = IsEmpty(name);
    const Vector3 offset = desc->offset;
    const Vector3 rotation = desc->rotation;
    UnkGroupBuilder_l154738 group(0xf);
    if (unnamed) {
        const u32 count = variants->count;
        UnkVariant_l154738* const end = variants->data + count;
        for (UnkVariant_l154738* variant = variants->data; variant != end; ++variant) {
            if (static_cast<u32>(variant->material) != current)
                continue;
            UnkCreateEffect_l154738* effect = NewEffect(self, desc->id, variant->path);
            if (effect) {
                if (desc->field_0x68)
                    Place(self, effect, desc->part, offset, rotation, TextOrNull(desc->anchor));
                else
                    PlaceAt(self, effect, desc->part, desc->place, offset, rotation, TextOrNull(desc->anchor));
                SetScale(effect, desc->scale);
                AddNamed(self, effect, &desc->name);
                Show(self, effect);
                effect->vtable->start(effect);
                if (desc->delay > 0.0f)
                    effect->vtable->set_delay(effect, desc->delay);
            }
            self->current = effect;
        }
    } else {
        for (UnkVariant_l154738& variant : *variants) {
            UnkCreateEffect_l154738* effect = NewEffect(self, desc->id, variant.path);
            if (effect) {
                if (desc->field_0x68)
                    Place(self, effect, desc->part, offset, rotation, TextOrNull(desc->anchor));
                else
                    PlaceAt(self, effect, desc->part, desc->place, offset, rotation, TextOrNull(desc->anchor));
                SetScale(effect, desc->scale);
                CStrId part_name(Concat(Concat(name, "_"), MaterialName(variant.material)), true);
                AddNamed(self, effect, &part_name);
                if (static_cast<u32>(variant.material) == current)
                    Show(self, effect);
                else
                    Hide(self, effect);
                effect->vtable->start(effect);
                group.Push(UnkGroupPart_l154738(variant.material, part_name));
                if (desc->delay > 0.0f)
                    effect->vtable->set_delay(effect, desc->delay);
            }
            self->current = effect;
        }
        if (group.count != 0)
            self->groups.Add(desc->name, static_cast<UnkGroup_l154738&&>(group));
    }
}
