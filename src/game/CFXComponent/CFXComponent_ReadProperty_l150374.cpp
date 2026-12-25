// CFXComponent's unit (tools/tu_map.py unit 2712): the component's property handler. Reads the settings an actor
// definition gives its effects (create, link, scale, switch on or off, preload) from the property's stream; any
// other one goes to the base handler (fn_71010c4250).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CFilePathStrId.h"
#include "base/global/CName.h"
#include "base/global/CRntFile.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "game/CActorComponent.h"
#include "game/CDemolitionBlockSonarTargetComponent.h"
#include "game/CFXComponent.h"
#include "game/CPlasmaBeamGun.h"
#include "game/UnkComponent.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkModelManager.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU132.h"
#include "game/UnkTU247.h"
#include "game/UnkTU2739.h"
#include "game/UnkTU56.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CName;
using base::global::CRntFile;
using base::global::CStrId;
using base::math::Vector3;

struct UnkBinderNames_71001bbfa8;

extern CFilePathStrId g_unk_7172a098a0 __attribute__((visibility("hidden")));  // the default dissolve model

// The id table's slots that name the settings read here.
struct UnkIdTableSlots_l150374 {
    u8 pad_0x0[0x10e0];
    CStrId fx_create_and_link;         // 0x10e0
    CStrId fx_create_custom_material;  // 0x10e8
    CStrId fx_create_pool;             // 0x10f0
    u8 pad_0x10f8[0x8];
    CStrId fx_disable_on_start;  // 0x1100
    CStrId fx_enable_culling;    // 0x1108
    u8 pad_0x1110[0x8];
    CStrId fx_hit_type;                   // 0x1118
    CStrId fx_inherit_father_visibility;  // 0x1120
    CStrId fx_link;                       // 0x1128
    CStrId fx_set_node_count;             // 0x1130
    CStrId fx_set_scale;                  // 0x1138
    u8 pad_0x1140[0x1460 - 0x1140];
    CStrId init_damage_fx;   // 0x1460
    CStrId init_disolve_fx;  // 0x1468
    u8 pad_0x1470[0x2018 - 0x1470];
    CStrId set_scene_idx;            // 0x2018
    CStrId set_selected_fx_enabled;  // 0x2020
    CStrId set_selected_fx_radius;   // 0x2028
};
static_assert(__builtin_offsetof(UnkIdTableSlots_l150374, set_selected_fx_radius) == 0x2028, "layout");

static inline UnkIdTableSlots_l150374& Ids() {
    return *reinterpret_cast<UnkIdTableSlots_l150374*>(&GameManagerIdTable());
}

struct UnkFXPropName_l150374 {
    u8 pad_0x0[0x30];
    u64 hash;  // 0x30
};

// Where a setting comes from.
struct UnkFXPropSource_l150374 {
    u8 pad_0x0[0x10];
    bool field_0x10;
};

struct UnkFXProp_l150374 {
    u8 pad_0x0[0x8];
    UnkFXPropName_l150374* name;  // 0x8
    u8 pad_0x10[0x28];
    CRntFile stream;                  // 0x38
    UnkFXPropSource_l150374* source;  // 0x70
    bool set;                         // 0x78: the value is read from the stream

    bool Is(const CStrId& id) const {
        const u64 key = id.data->Key();
        return name->hash == key;
    }
    bool HasMore() const { return stream.position < stream.size; }
    bool SourceFlag() const { return source ? source->field_0x10 : false; }
};
static_assert(__builtin_offsetof(UnkFXProp_l150374, set) == 0x78, "layout");

struct UnkFXEffect_l150374 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void SetScale(const Vector3* scale);  // 0x20
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void SetOn(bool on);  // 0x40
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void SetCulling(bool on);  // 0x80
    virtual void vf_0x88();
    virtual void vf_0x90(u32 value);
    virtual void SetRate(f32 rate);  // 0x98
    virtual void vf_0xa0();
    virtual void vf_0xa8();
    virtual void SetInheritVisibility(bool on);  // 0xb0
    virtual void vf_0xb8();
    virtual void vf_0xc0();
    virtual void vf_0xc8();
    virtual void vf_0xd0();
    virtual void vf_0xd8();
    virtual void vf_0xe0();
    virtual void vf_0xe8();
    virtual void vf_0xf0();
    virtual void vf_0xf8();
    virtual void vf_0x100();
    virtual void vf_0x108();
    virtual void vf_0x110();
    virtual void vf_0x118();
    virtual void vf_0x120();
    virtual void vf_0x128();
    virtual void SetNodeCount(u32 count);  // 0x130
    virtual void vf_0x138();
    virtual void vf_0x140();
    virtual void vf_0x148();
    virtual void vf_0x150();
    virtual void vf_0x158();

    u32 flags;  // 0x8; the kind in the top byte
    u8 pad_0xc[0x119 - 0xc];
    u8 on;  // 0x119
    u8 pad_0x11a[0x150 - 0x11a];
    UnkBinderNames_71001bbfa8* nodes;  // 0x150

    u32 Kind() const { return flags >> 24; }
};
static_assert(__builtin_offsetof(UnkFXEffect_l150374, nodes) == 0x150, "layout");

struct UnkFXEntry_l150374 {
    UnkFXEffect_l150374* effect;
    bool visible;            // 0x8
    bool active;             // 0x9
    bool disabled_on_start;  // 0xa
    u8 pad_0xb[0xd];
    bool on;  // 0x18
    u8 pad_0x19[0x7];
};
static_assert(sizeof(UnkFXEntry_l150374) == 0x20, "layout");

struct UnkFXEntries_l150374 {
    UnkFXEntry_l150374* values;
    UnkFXPropName_l150374** names;
    u32 count;

    UnkFXEntry_l150374* End() { return &values[count]; }
    UnkFXEntry_l150374* Find(u64 hash) {
        for (u64 i = 0; i < count; ++i)
            if (names[i]->hash == hash)
                return &values[i];
        return End();
    }
    UnkFXEntry_l150374* Find(const CStrId& name) {
        for (u64 i = 0; i < count; ++i) {
            const u64 key = name.data->Key();
            if (names[i]->hash == key)
                return &values[i];
        }
        return End();
    }
    // The entry of the effect of that name, or null.
    UnkFXEntry_l150374* Get(const char* name) {
        UnkFXEntry_l150374* entry = Find(CName(name).hash);
        return entry == End() ? nullptr : entry;
    }
    UnkFXEntry_l150374* Get(const CStrId& name) {
        UnkFXEntry_l150374* entry = Find(name);
        return entry == End() ? nullptr : entry;
    }
};

struct UnkFXSceneHolder_l150374 {
    u8 pad_0x0[0x50];
    void* scene;  // 0x50
};

struct UnkFXOwner_l150374 {
    u8 pad_0x0[0x228];
    UnkFXSceneHolder_l150374* scene_holder;  // 0x228
};

struct UnkFXComponent_l150374 {
    u8 pad_0x0[0x30];
    UnkFXOwner_l150374* owner;  // 0x30
    u8 pad_0x38[0x8];
    u32 scene_index;  // 0x40
    u8 pad_0x44[0x8];
    f32 scale;                     // 0x4c
    UnkFXEntries_l150374 effects;  // 0x50
    u8 pad_0x68[0x40];
    CFilePathStrId hit_type;  // 0xa8
    u8 pad_0xb0[0x30];
    UnkOverlayModel* disolve_model;    // 0xe0
    UnkOverlayModel* disolve_model_b;  // 0xe8
    CFilePathStrId disolve_material;   // 0xf0
    bool field_0xf8;
    u8 pad_0xf9[0x13];
    s32 selected;           // 0x10c: -1 for none
    bool selected_enabled;  // 0x110
    u8 pad_0x111[0x3];
    f32 selected_low_radius;   // 0x114
    f32 selected_high_radius;  // 0x118
    f32 low_radius;            // 0x11c
    f32 high_radius;           // 0x120
    u8 pad_0x124[0x24];
    CStrId* damage_names;   // 0x148, from new[]
    u32 damage_name_count;  // 0x150
};
static_assert(__builtin_offsetof(UnkFXComponent_l150374, damage_name_count) == 0x150, "layout");

static inline UnkModelManager* ModelManager_l150374() {
    UnkModelManager* manager = g_unk_71726b0cd8;
    if (!manager) {
        manager = static_cast<UnkModelManager*>(AllocateObject(0x1e8, 0x3f));
        fn_71011a870c(manager);
        g_unk_71726b0cd8 = manager;
    }
    return manager;
}

// Has the model manager keep `count` effects of the file at `path` ready.
static inline void PoolEffect(UnkModelManager* manager, const CFilePathStrId& path, const u32& count) {
    fn_7100851bc0(reinterpret_cast<UnkFxCache*>(manager), &path, count, false);
}

// Has the model manager load the effect at `path` and gives it the component's size.
static inline UnkFXEffect_l150374* NewEffect(UnkFXComponent_l150374* self, u32 kind, const CFilePathStrId& path,
                                             bool pooled) {
    UnkFXEffect_l150374* effect = reinterpret_cast<UnkFXEffect_l150374*>(
        fn_71011a9c2c(ModelManager_l150374(), kind, &path, self->scene_index, pooled));
    if (effect) {
        effect->vf_0x90(0);
        effect->SetRate(1.0f);
        const f32 s = self->scale;
        const Vector3 scale(s, s, s);
        effect->SetScale(&scale);
    }
    return effect;
}

// Links the effect to a part of the owner, at an offset and a rotation from it.
static inline void PlaceAt(UnkFXComponent_l150374* self, UnkFXEffect_l150374* effect, u32 mode, u32 part,
                           const CStrId& place, Vector3 offset, Vector3 rotation, const char* anchor) {
    fn_710115217c(self, effect, mode, part, &place, reinterpret_cast<const base::math::CVector3D&>(offset),
                  reinterpret_cast<const base::math::CVector3D&>(rotation), const_cast<char*>(anchor));
}

static inline void AddEffect(UnkFXComponent_l150374* self, UnkFXEffect_l150374* effect, const CStrId& name,
                             UnkFXPropSource_l150374* source, bool flag) {
    CFXComponent_AddNamedEffect(reinterpret_cast<UnkRinkaControl_ovb0090*>(self),
                                reinterpret_cast<UnkFxObject_ovb0041*>(effect),
                                reinterpret_cast<UnkRinkaEntry_ruc**>(const_cast<CStrId*>(&name)), source, flag);
}

// Switches the effect on or off; one of kind 4 is attached to the owner's scene while it is on.
static inline void Switch(UnkFXComponent_l150374* self, UnkFXEffect_l150374* effect, bool on) {
    if (effect->Kind() == 4 && effect && on != (effect->on != 0)) {
        void* scene = self->owner->scene_holder->scene;
        if (on && scene)
            fn_71001457fc(effect, scene, 1);
        else if (scene)
            fn_710014580c(effect, scene);
    }
    effect->SetOn(on);
}

static inline void SwitchNamed(UnkFXComponent_l150374* self, const CStrId& name, bool on) {
    if (UnkFXEntry_l150374* entry = self->effects.Get(name))
        Switch(self, entry->effect, on);
}

// A new overlay model of the file at `path`, on the scene layer `layer`.
static inline UnkOverlayModel* NewModel(UnkRenderManager* render, const CFilePathStrId& path, u32 layer) {
    UnkOverlayModel* model = nullptr;
    fn_7100a0feac(render->field_0x218, const_cast<CFilePathStrId*>(&path), &model, &CStrId::Empty());
    fn_7100219ae0(render, model ? &model->node : nullptr, layer);
    return model;
}

// Turns the effect of the selected object on or off; turned off, a selected one lets go of it.
static inline void EnableSelectedEffect(UnkFXComponent_l150374* self, bool enabled) {
    if (self->selected_enabled == enabled)
        return;
    self->selected_enabled = enabled;
    if (!enabled && self->selected != -1) {
        self->selected = -1;
        UnkFXSceneHolder_l150374* holder = self->owner->scene_holder;
        if (holder && holder->scene)
            fn_710014580c(ModelManager_l150374()->models[2], holder->scene);
    }
}

u32 fn_7101150374(UnkFXComponent_l150374* self, UnkFXProp_l150374* prop) {
    if (prop->Is(Ids().set_scene_idx)) {
        s32 index = -1;
        CRntFile_Read(&prop->stream, &index, 4, 1);
        self->scene_index = index;
        return true;
    }
    if (prop->Is(Ids().set_selected_fx_enabled) && prop->set) {
        bool enabled;
        CRntFile_Read(&prop->stream, &enabled, 1, 1);
        EnableSelectedEffect(self, enabled);
        return true;
    }
    if (prop->Is(Ids().set_selected_fx_radius) && prop->set) {
        CRntFile_Read(&prop->stream, &self->selected_high_radius, 4, 1);
        CRntFile_Read(&prop->stream, &self->selected_low_radius, 4, 1);
        self->high_radius = self->selected_high_radius;
        self->low_radius = self->selected_low_radius;
        return true;
    }
    if (prop->Is(Ids().fx_create_and_link) && prop->set) {
        const char* name;
        const char* path;
        const char* place;
        const char* anchor;
        Vector3 offset(0.0f, 0.0f, 0.0f);
        Vector3 rotation(0.0f, 0.0f, 0.0f);
        Vector3 scale(1.0f, 1.0f, 1.0f);
        u32 kind;
        u32 part;
        bool enabled = true;
        bool visible = true;
        CRntFile_ReadCString(&prop->stream, &name);
        CRntFile_ReadCString(&prop->stream, &path);
        CRntFile_ReadCString(&prop->stream, &place);
        CRntFile_ReadCString(&prop->stream, &anchor);
        CRntFile_Read(&prop->stream, &kind, 4, 1);
        CRntFile_Read(&prop->stream, &part, 4, 1);
        if (prop->HasMore())
            CRntFile_Read(&prop->stream, &offset, sizeof(offset), 1);
        if (prop->HasMore())
            CRntFile_Read(&prop->stream, &rotation, sizeof(rotation), 1);
        if (prop->HasMore())
            CRntFile_Read(&prop->stream, &enabled, 1, 1);
        if (prop->HasMore())
            CRntFile_Read(&prop->stream, &visible, 1, 1);
        if (prop->HasMore())
            CRntFile_Read(&prop->stream, &scale, sizeof(scale), 1);

        const bool flag = prop->SourceFlag();
        UnkFXEffect_l150374* effect = NewEffect(self, kind, CFilePathStrId(path, true), !flag);
        if (effect) {
            CStrId id(name, true);
            PlaceAt(self, effect, 0, part, CStrId(place, true), offset, rotation, anchor);
            AddEffect(self, effect, id, prop->source, flag);
            if (UnkFXEntry_l150374* entry = self->effects.Get(name))
                entry->on = enabled && visible;
            if (!fn_710024fbc8(self))
                effect->vf_0x158();
            SwitchNamed(self, id, enabled && visible);
            effect->SetScale(&scale);
        }
        return true;
    }
    if (prop->Is(Ids().fx_disable_on_start)) {
        const char* name;
        CRntFile_ReadCString(&prop->stream, &name);
        if (UnkFXEntry_l150374* entry = self->effects.Get(name))
            entry->disabled_on_start = true;
    } else if (prop->Is(Ids().fx_link) && prop->set) {
        const char* name;
        const char* place;
        const char* anchor;
        u32 mode;
        u32 part;
        Vector3 offset(0.0f, 0.0f, 0.0f);
        Vector3 rotation(0.0f, 0.0f, 0.0f);
        CRntFile_ReadCString(&prop->stream, &name);
        CRntFile_ReadCString(&prop->stream, &place);
        CRntFile_ReadCString(&prop->stream, &anchor);
        CRntFile_Read(&prop->stream, &mode, 4, 1);
        CRntFile_Read(&prop->stream, &part, 4, 1);
        if (prop->HasMore())
            CRntFile_Read(&prop->stream, &offset, sizeof(offset), 1);
        if (prop->HasMore())
            CRntFile_Read(&prop->stream, &rotation, sizeof(rotation), 1);
        UnkFXEntry_l150374* entry = self->effects.Get(name);
        if (entry && entry->effect)
            PlaceAt(self, entry->effect, mode, part, CStrId(place, true), offset, rotation, anchor);
        return true;
    } else if (prop->Is(Ids().fx_create_pool) && prop->set) {
        const char* path;
        u32 count;
        CRntFile_ReadCString(&prop->stream, &path);
        CRntFile_Read(&prop->stream, &count, 4, 1);
        PoolEffect(ModelManager_l150374(), CFilePathStrId(path, true), count);
    } else if (prop->Is(Ids().fx_hit_type) && prop->set) {
        const char* path;
        CRntFile_ReadCString(&prop->stream, &path);
        CFilePathStrId id(path, true);
        self->hit_type = id;
        return true;
    } else if (prop->Is(Ids().fx_set_node_count) && prop->set) {
        const char* name;
        u32 count;
        CRntFile_ReadCString(&prop->stream, &name);
        CRntFile_Read(&prop->stream, &count, 4, 1);
        UnkFXEntry_l150374* entry = self->effects.Get(name);
        if (entry && entry->effect)
            entry->effect->SetNodeCount(count);
        return true;
    } else if (prop->Is(Ids().init_disolve_fx) && prop->set) {
        const u32 layer = fn_710024fbc8(self) ? self->scene_index : ~0u;
        CRntFile* stream = &prop->stream;
        if (prop->HasMore()) {
            const char* path;
            CRntFile_ReadCString(stream, &path);
            if (!self->disolve_model && *path)
                self->disolve_model = NewModel(g_unk_7101d47300, CFilePathStrId(path, true), layer);
        }
        if (prop->HasMore()) {
            const char* path;
            CRntFile_ReadCString(stream, &path);
            if (!self->disolve_model_b && *path)
                self->disolve_model_b = NewModel(g_unk_7101d47300, CFilePathStrId(path, true), layer);
        }
        if (!self->disolve_model)
            self->disolve_model = NewModel(g_unk_7101d47300, CFilePathStrId(g_unk_7172a098a0), layer);
        if (prop->HasMore()) {
            const char* path;
            CRntFile_ReadCString(stream, &path);
            self->disolve_material = CFilePathStrId(path, true);
            if (!*path)
                self->field_0xf8 = false;
        }
        fn_7100145818(self->disolve_model, false);
        if (self->disolve_model_b)
            fn_7100145818(self->disolve_model_b, false);
        return true;
    } else if (prop->Is(Ids().fx_create_custom_material) && prop->set) {
        const char* name;
        const char* path;
        s32 node_count = 0;
        bool on = false;
        CRntFile_ReadCString(&prop->stream, &name);
        CRntFile_ReadCString(&prop->stream, &path);
        CRntFile_Read(&prop->stream, &node_count, 4, 1);
        const bool flag = prop->SourceFlag();
        UnkFXEffect_l150374* effect = NewEffect(self, 4, CFilePathStrId(path, true), !flag);
        for (s32 i = 0; i < node_count; ++i) {
            const char* node;
            CRntFile_ReadCString(&prop->stream, &node);
            CStrId id(node, true);
            fn_71001bbfa8(effect->nodes, &id);
        }
        CRntFile_Read(&prop->stream, &on, 1, 1);
        Switch(self, effect, on);
        AddEffect(self, effect, CStrId(name, true), prop->source, flag);
        if (UnkFXEntry_l150374* entry = self->effects.Get(name))
            entry->on = on;
        return true;
    } else if (prop->Is(Ids().init_damage_fx) && prop->set) {
        self->damage_name_count = 0;
        CRntFile_Read(&prop->stream, &self->damage_name_count, 4, 1);
        if (self->damage_name_count != 0) {
            const u32 count = self->damage_name_count;
            u64* block = static_cast<u64*>(AllocateArray((u64)count * sizeof(CStrId) + 8, 5));
            *block = count;
            self->damage_names = new (block + 1) CStrId[count];
            const char* name;
            for (u64 i = 0; i < self->damage_name_count; ++i) {
                CRntFile_ReadCString(&prop->stream, &name);
                CStrId id(name, true);
                self->damage_names[i].ReleaseAndTake(id);
            }
        }
        return true;
    } else if (prop->Is(Ids().fx_set_scale) && prop->set) {
        const char* name;
        Vector3 scale(0.0f, 0.0f, 0.0f);
        CRntFile_ReadCString(&prop->stream, &name);
        CRntFile_Read(&prop->stream, &scale, sizeof(scale), 1);
        UnkFXEntry_l150374* entry = self->effects.Get(name);
        if (entry && entry->effect)
            entry->effect->SetScale(&scale);
        return true;
    } else if (prop->Is(Ids().fx_inherit_father_visibility) && prop->set) {
        const char* name;
        bool on = true;
        CRntFile_ReadCString(&prop->stream, &name);
        CRntFile_Read(&prop->stream, &on, 1, 1);
        UnkFXEntry_l150374* entry = self->effects.Get(name);
        if (entry && entry->effect)
            entry->effect->SetInheritVisibility(on);
        return true;
    } else if (prop->Is(Ids().fx_enable_culling) && prop->set) {
        const char* name;
        bool on;
        CRntFile_ReadCString(&prop->stream, &name);
        CRntFile_Read(&prop->stream, &on, 1, 1);
        UnkFXEntry_l150374* entry = self->effects.Get(name);
        if (entry && entry->effect)
            entry->effect->SetCulling(on);
        return true;
    }
    return fn_71010c4250(reinterpret_cast<UnkBaseComponent*>(self), reinterpret_cast<UnkComponentProp*>(prop));
}
