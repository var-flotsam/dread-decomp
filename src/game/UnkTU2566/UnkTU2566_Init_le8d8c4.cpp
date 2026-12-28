// Unit 2566 (CMinimapManager::CTunableMinimapManager): sets the minimap up: takes the default view, registers
// itself as the factory of the "minimap" and "mmapdef" resources, sets the style of each icon kind, watches the
// tunable's group and loads the map's definition.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_aca57c/UnkBufferString.h"
#include "base/DeferredSet.h"
#include "base/UnkAssetResRef.h"
#include "base/UnkTimedCurve.h"
#include "base/animation/CBlendSpace1D.h"
#include "base/core/AssetID.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/tunable/CTunableManager.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkTU2563.h"
#include "game/UnkTU2564.h"
#include "game/UnkTU2566.h"
#include "game/UnkTU27.h"
#include "game/UnkTU39.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;

// A rectangle, copied side by side.
struct UnkRect_le96824 {
    f32 x;
    f32 y;
    f32 width;
    f32 height;

    UnkRect_le96824(f32 x_, f32 y_, f32 width_, f32 height_) : x(x_), y(y_), width(width_), height(height_) {}
    UnkRect_le96824& operator=(const UnkRect_le96824& other) {
        x = other.x;
        y = other.y;
        width = other.width;
        height = other.height;
        return *this;
    }
};

// The minimap's view settings.
struct UnkMinimapView_le96824 {
    base::math::CVector3D position;
    UnkRect_le96824 rect;  // 0xc
    f32 field_0x1c;
    f32 field_0x20;
    u32 field_0x24;
    u32 field_0x28;
    u32 field_0x2c;
    u32 field_0x30;
    bool field_0x34;
};

// The registry's entry for a kind of resource, built inline with the default id, the default path and the two
// default callbacks.
struct UnkRegistration_le8d8c4 {
    const void* desc;
    void* factory;
    CStrId id;
    CFilePathStrId path;
    CFilePathStrId path_0x20;
    void* field_0x28;
    void (*callback_0x30)(void* context, void* arg);
    void* field_0x38;
    void (*callback_0x40)(void* context, void* arg);

    UnkRegistration_le8d8c4(const void* desc, void* factory)
        : desc(desc), factory(factory), id(g_empty_str_id), path(g_empty_file_path_id), field_0x28(nullptr),
          callback_0x30(fn_71000204c4), field_0x38(nullptr), callback_0x40(fn_71000204cc) {}
};

static inline void RegisterFactory_le8d8c4(const void* desc, void* factory) {
    UnkRegistry_7100d92158* registry = g_unk_7101d4bbc0;
    UnkRegistration_le8d8c4 entry(desc, factory);
    fn_710002002c(registry, reinterpret_cast<const UnkEntry_7100d92158&>(entry));
}

// How an icon is drawn: a colour (white unless given), a name and a word.
struct UnkIconLook_le8d8c4 {
    base::math::CVector3D color = {1.0f, 1.0f, 1.0f};
    UnkBufferString<0x20, g_unk_7101a1b5a0> name;  // 0x10
    u32 field_0x78 = 0;
};
static_assert(sizeof(UnkIconLook_le8d8c4) == 0x80, "UnkIconLook_le8d8c4 layout");

// An icon kind's style: its two looks.
struct UnkIconStyle_le8d8c4 {
    UnkIconLook_le8d8c4 first;
    UnkIconLook_le8d8c4 second;

    explicit UnkIconStyle_le8d8c4(const UnkIconLook_le8d8c4& a) : first(a), second() {}
    UnkIconStyle_le8d8c4(const UnkIconLook_le8d8c4& a, const UnkIconLook_le8d8c4& b) : first(a), second(b) {}
};

struct UnkRecord100_le8e8bc;
void fn_7100e8e8bc(u32 key, const UnkRecord100_le8e8bc* value);
static inline void SetStyle_le8d8c4(u32 kind, const UnkIconStyle_le8d8c4& style) {
    fn_7100e8e8bc(kind, reinterpret_cast<const UnkRecord100_le8e8bc*>(&style));
}

extern UnkIconLook_le8d8c4 g_unk_71727cbd90;
extern UnkIconLook_le8d8c4 g_unk_71727cbe10;
extern UnkIconLook_le8d8c4 g_unk_71727cbe90;
extern UnkIconLook_le8d8c4 g_unk_71727cc090;
extern UnkIconLook_le8d8c4 g_unk_71727cc110;
extern UnkIconLook_le8d8c4 g_unk_71727cc190;
extern UnkIconLook_le8d8c4 g_unk_71727cc210;
extern UnkIconLook_le8d8c4 g_unk_71727cc290;
extern UnkIconLook_le8d8c4 g_unk_71727cc310;
extern UnkIconLook_le8d8c4 g_unk_71727cc390;
extern UnkIconLook_le8d8c4 g_unk_71727cc410;
extern UnkIconLook_le8d8c4 g_unk_71727cc490;
extern UnkIconLook_le8d8c4 g_unk_71727cc510;
extern UnkIconLook_le8d8c4 g_unk_71727cc590;
extern UnkIconLook_le8d8c4 g_unk_71727cc690;
extern UnkIconLook_le8d8c4 g_unk_71727cc710;
extern UnkIconLook_le8d8c4 g_unk_71727cc790;
extern UnkIconLook_le8d8c4 g_unk_71727cc810;
extern UnkIconLook_le8d8c4 g_unk_71727cc890;
extern UnkIconLook_le8d8c4 g_unk_71727cc910;
extern CFilePathStrId g_unk_71729cdac8 __attribute__((visibility("hidden")));  // the map definition's file

// The group a tunable is in, found by its name (or made).
struct UnkTunableGroup_A1b71;
struct UnkTunableRegistry_A1b71;
struct UnkTunableGroupRef_A1b71 {
    UnkTunableGroup_A1b71* group;
};
UnkTunableGroupRef_A1b71 fn_710013c218(UnkTunableRegistry_A1b71* self, const CStrId* name);
void fn_7100a73fd0(base::DeferredSet<void>* set, void* item);
void fn_7100a743dc(base::DeferredSet<void>* set, void* item);
struct UnkMinimapSelf_le8eaac;
void fn_7100e8eaac(UnkMinimapSelf_le8eaac* self);

// The minimap's tunable.
struct UnkMinimapTunable_le8d8c4 {
    u8 pad_0x0[0x18];
    CStrId group;  // 0x18
    u8 pad_0x20[0x294 - 0x20];
    f32 field_0x294;
    u32 field_0x298;
    u8 pad_0x29c[0xc];
    u32 field_0x2a8;
    u32 field_0x2ac;
    u32 field_0x2b0;
    u32 field_0x2b4;
    bool field_0x2b8;
};
static_assert(__builtin_offsetof(UnkMinimapTunable_le8d8c4, field_0x2b8) == 0x2b8, "layout");

// A callback bound to the owner: the set it is in, the object and the function.
struct UnkMinimapCallback_le8d8c4 {
    base::DeferredSet<void>* set;
    void* object;
    void (*fn)(void*);

    // Moves the callback from the set it is in to the group's.
    void Register(UnkTunableGroupRef_A1b71 to) {
        if (set) {
            fn_7100a73fd0(set, this);
            set = nullptr;
        }
        set = reinterpret_cast<base::DeferredSet<void>*>(to.group);
        fn_7100a743dc(set, this);
    }
};

// A counted reference to a CMinimapDef: empty when the resource is of another class.
struct UnkMinimapDefRef_le8d8c4 : UnkAssetResRef {
    explicit UnkMinimapDefRef_le8d8c4(const UnkAssetResRef& other) {
        if (base::core::CAsset* asset = other.ptr) {
            if (fn_710009d50c(asset->refl_GetDynamicClass(), fn_7100e66250())) {
                ++asset->ref_count;
                ptr = asset;
            }
        }
    }
};

// The view settings the game starts the minimap with (UnkMinimapView_le96824).
struct UnkMinimapSettings_ldeacd0;

struct UnkMinimapManager_le8d8c4 {
    virtual void vf_0x0();
    // Loads the resource the ids name.
    virtual UnkAssetResRef vf_0x8(const base::core::AssetID& ids, u32 flags, void* arg);

    u8 pad_0x8[0x50];
    bool loaded;  // 0x58
    u8 pad_0x59[0x7];
    UnkAssetResRef definition;  // 0x60
    u8 pad_0x68[0x30];
    UnkMinimapView_le96824 view;        // 0x98
    UnkMinimapView_le96824 saved_view;  // 0xd0
    u8 pad_0x108[0xd63e40 - 0x108];
    u8 timer[0xb0];  // 0xd63e40
    u8 pad_0xd63ef0[0xd63fd8 - 0xd63ef0];
    UnkMinimapCallback_le8d8c4 callbacks[20];  // 0xd63fd8
    u8 pad_0xd641b8[0xd64620 - 0xd641b8];
    UnkTimedCurve fade;  // 0xd64620
};
static_assert(__builtin_offsetof(UnkMinimapManager_le8d8c4, saved_view) == 0xd0, "layout");
static_assert(__builtin_offsetof(UnkMinimapManager_le8d8c4, callbacks) == 0xd63fd8, "layout");
static_assert(__builtin_offsetof(UnkMinimapManager_le8d8c4, fade) == 0xd64620, "layout");

// The ids a resource is looked up by: its category and its path (counted copies).
struct UnkResourceIds_le8d8c4 {
    CStrId category;
    CFilePathStrId path;
};

void fn_7100e8d8c4(UnkMinimapManager_le8d8c4* self, const UnkMinimapSettings_ldeacd0* settings) {
    self->view = *reinterpret_cast<const UnkMinimapView_le96824*>(settings);
    self->saved_view = self->view;

    RegisterFactory_le8d8c4(g_unk_71727c4670, self);
    RegisterFactory_le8d8c4(g_unk_71727c83d8, self);

    SetStyle_le8d8c4(0, UnkIconStyle_le8d8c4(g_unk_71727cbe10, g_unk_71727cbd90));
    SetStyle_le8d8c4(1, UnkIconStyle_le8d8c4(g_unk_71727cbe90));
    SetStyle_le8d8c4(2, UnkIconStyle_le8d8c4(g_unk_71727cc090, g_unk_71727cc110));
    SetStyle_le8d8c4(3, UnkIconStyle_le8d8c4(g_unk_71727cc390, g_unk_71727cc410));
    SetStyle_le8d8c4(4, UnkIconStyle_le8d8c4(g_unk_71727cc390, g_unk_71727cc490));
    SetStyle_le8d8c4(5, UnkIconStyle_le8d8c4(g_unk_71727cc190, g_unk_71727cc210));
    SetStyle_le8d8c4(6, UnkIconStyle_le8d8c4(g_unk_71727cc290, g_unk_71727cc310));
    SetStyle_le8d8c4(7, UnkIconStyle_le8d8c4(g_unk_71727cc510));
    SetStyle_le8d8c4(8, UnkIconStyle_le8d8c4(g_unk_71727cc590));
    SetStyle_le8d8c4(9, UnkIconStyle_le8d8c4(g_unk_71727cc690, g_unk_71727cc710));
    SetStyle_le8d8c4(10, UnkIconStyle_le8d8c4(g_unk_71727cc790, g_unk_71727cc810));
    SetStyle_le8d8c4(11, UnkIconStyle_le8d8c4(g_unk_71727cc890, g_unk_71727cc910));

    fn_7100075f78(1.0f, 1.0f, 0.0f, &self->fade, &g_empty_rnt_string);

    const UnkMinimapTunable_le8d8c4& tunable = reinterpret_cast<const UnkMinimapTunable_le8d8c4&>(g_tunable_minimap_manager);
    self->callbacks[17].Register(fn_710013c218(
        reinterpret_cast<UnkTunableRegistry_A1b71*>(base::tunable::TunableManager()), &tunable.group));

    UnkMinimapView_le96824* current = fn_710002fb70(self->timer) ? &self->saved_view : &self->view;
    UnkMinimapView_le96824* other = fn_710002fb70(self->timer) ? &self->view : &self->saved_view;
    current->field_0x20 = tunable.field_0x294;
    current->field_0x24 = tunable.field_0x298;
    current->field_0x34 = tunable.field_0x2b8;
    other->field_0x24 = tunable.field_0x2b0;
    other->field_0x28 = tunable.field_0x2a8;
    other->field_0x2c = tunable.field_0x2ac;
    other->field_0x30 = tunable.field_0x2b4;
    fn_7100e8fb5c(reinterpret_cast<UnkMinimapSetter_le8fb5c*>(self), true, true);

    UnkResourceIds_le8d8c4 ids{*reinterpret_cast<const CStrId*>(g_unk_71727c83d8), g_unk_71729cdac8};
    self->definition =
        UnkMinimapDefRef_le8d8c4(self->vf_0x8(reinterpret_cast<const base::core::AssetID&>(ids), 0xc, nullptr));
    fn_7100e8eaac(reinterpret_cast<UnkMinimapSelf_le8eaac*>(self));
    self->loaded = true;
}
