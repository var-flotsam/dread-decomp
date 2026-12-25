// CBreakableTileGroup's unit: the effects of a tile's change of state: the hit, break and respawn sounds, the
// particle effects, the respawning model and its glow, the rumble, and telling the boss and the item hidden in
// the tile.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <stdlib.h>

#include <new>

#include "base/color/CColor4F.h"
#include "base/UnkAtExit.h"
#include "base/UnkStrIdPathPair.h"
#include "base/core/CAssetLink.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/input/UnkRumbleManager.h"
#include "base/math/CVector.h"
#include "base/math/CVector4D.h"
#include "base/math/UnkOneVector3.h"
#include "base/math/UnkZeroVector3.h"
#include "base/math/Vector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/snd/SoundHandle.h"
#include "base/snd/SoundSlot.h"
#include "game/CAutclastChargeAttack.h"
#include "game/CHyperBeamGun.h"
#include "game/CTeamManager/CTunableTeamManager.h"
#include "game/GetScaledBoneChainMatrixById.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkFxObjectVtable_ovb0041.h"
#include "game/UnkFxObject_ovb0041.h"
#include "game/UnkHandle.h"
#include "game/UnkModelManager.h"
#include "game/UnkSlots.h"
#include "game/UnkSwitchObject.h"
#include "game/UnkTU0.h"
#include "game/UnkTU133.h"
#include "game/UnkTU134.h"
#include "game/UnkTU211.h"
#include "game/UnkTU2212.h"
#include "game/UnkTU2647.h"
#include "game/UnkTU2739.h"
#include "game/UnkTU284.h"
#include "game/UnkTU285.h"
#include "game/UnkV4_b47.h"
#include "game/sound/UnkSoundDesc.h"
#include "types.h"

using base::color::CColor4F;
using base::global::CFilePathStrId;
using base::input::UnkRumbleManager;
using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::ReflectedObject;
using base::snd::SoundHandle;

struct UnkQueryObj;
struct UnkTileGroup;
struct UnkPickPicked_ovb0094;
struct UnkTunableRumble_l074c60;
struct UnkEntryListA1_134 {
    u8 pad_0x0[0x24];
    u32 count;  // 0x24
};

SoundHandle fn_710102510c(UnkDropTarget* self, const UnkStrIdPathPair* ids, const f32* position, void* scales, u32 b);
UnkHandle fn_7100074c60(UnkRumbleManager* self, const UnkTunableRumble_l074c60* rumble);
UnkV4_b47 fn_71000307d0(const UnkV4_b47* a, const UnkV4_b47* b);
bool fn_71001c2c70(UnkSlots* self, f32 duration, u32 id, u32 kind, const CColor4F* from, const CColor4F* to,
                   u32 mode);
void fn_7100ca34f4(UnkTileGroup* self, u32 a, u32 b);
void CPickableItemComponent_MarkUnveiled(UnkPickPicked_ovb0094* self);

// The tile size (a float in .rodata, reached through the GOT).
extern const f32 g_unk_710164ba70;

// The colour of each tile type.
struct UnkTileColor_lc9eb08;
extern const UnkTileColor_lc9eb08 g_unk_710164b9c4[] __attribute__((visibility("hidden")));

// A colour, copied as its rgb and its alpha.
struct UnkTileColor_lc9eb08 {
    CVector3D rgb;
    f32 a;

    UnkTileColor_lc9eb08() {}
    UnkTileColor_lc9eb08(const UnkTileColor_lc9eb08& o) : rgb(o.rgb), a(o.a) {}
};

struct UnkTileModel_lc9eb08 {
    u8 pad_0x0[0x125];
    bool field_0x125;
    u8 pad_0x126[0x138 - 0x126];
    f32 field_0x138;
    u8 pad_0x13c[0x160 - 0x13c];
    UnkSlots* slots;  // 0x160

    void SetTime(f32 time, bool on) {
        field_0x138 = time;
        field_0x125 = on;
    }
    void Blend(f32 duration, u32 id, u32 kind, const CColor4F& from, const CColor4F& to) {
        fn_71001c2c70(slots, duration, id, kind, &from, &to, 1);
    }
    void SetColor(u32 kind, const UnkV4_b47& color) {
        fn_71001c2a2c(slots, kind, reinterpret_cast<const CColor4F*>(&color), 1);
    }
    void SetSlotColor(u32 id, u32 kind, const UnkV4_b47& color) {
        fn_71001c2764(slots, id, kind, reinterpret_cast<const base::math::CVector4D*>(&color), 1, true);
    }
};

struct UnkTile_lc9eb08 {
    u32 field_0x0;
    s32 type;  // 0x4: 7 is a weight block, 8 a baby block
    u32 field_0x8;
    u32 field_0xc;
    u8 pad_0x10[0x18];
    f32 x;  // 0x28
    f32 y;  // 0x2c
    UnkTileGroup* group;  // 0x30
    u8 pad_0x38[0x18];
    UnkFxObject_ovb0041* model;            // 0x50
    UnkFxObject_ovb0041* effect;           // 0x58
    base::core::CAssetLink hit_sound;      // 0x60
    base::core::CAssetLink respawn_sound;  // 0x78
    base::core::CAssetLink break_sound;    // 0x90
};
static_assert(__builtin_offsetof(UnkTile_lc9eb08, break_sound) == 0x90, "layout");

// The boss the team manager's group follows.
struct UnkBossActor_lc9eb08 {
    u8 pad_0x0[0x240];
    ReflectedObject* ai;  // 0x240
};
struct UnkBossEntity_lc9eb08 {
    u8 pad_0x0[0x10];
    UnkBossActor_lc9eb08* actor;  // 0x10
};
struct UnkTeamManager_lc9eb08 {
    u8 pad_0x0[0x100];
    UnkBossEntity_lc9eb08* boss;  // 0x100
};

struct UnkPickableEntry_lc9eb08 {
    u8 pad_0x0[0x10];
    ReflectedObject* component;  // 0x10
};
struct UnkPickableList_lc9eb08 {
    UnkPickableEntry_lc9eb08** data;
    u32 count;
};
UnkPickableList_lc9eb08* fn_71009cf764();                           // the pickable items
bool fn_71009d382c(ReflectedObject* item, const UnkQueryObj* tile);  // whether the item is hidden in the tile
bool fn_7100145f50(UnkSwitchObject* self, u64 name, u32* out_slot);

// A vector handed to the spawn helpers by value.
struct UnkPlacementVector_lc9eb08 : CVector3D {
    UnkPlacementVector_lc9eb08(const CVector3D& v) : CVector3D(v) {}
    ~UnkPlacementVector_lc9eb08() {}
};

static inline UnkModelManager* ModelManager() {
    if (!g_unk_71726b0cd8) {
        UnkModelManager* m = static_cast<UnkModelManager*>(AllocateObject(0x1e8, 0x3f));
        fn_71011a870c(m);
        g_unk_71726b0cd8 = m;
    }
    return g_unk_71726b0cd8;
}

static inline UnkTeamManager_lc9eb08* TeamManager() {
    char* instance = g_unk_71726b2398;
    if (!instance) {
        instance = static_cast<char*>(AllocateObject(0x108, 0x3f));
        fn_71011a664c(instance);
        g_unk_71726b2398 = instance;
    }
    return reinterpret_cast<UnkTeamManager_lc9eb08*>(instance);
}

static inline UnkRumbleManager* RumbleManager() {
    if (!g_unk_7101d47348) {
        auto* manager = static_cast<UnkRumbleManager*>(AllocateObject(0x2210, 0x3f));
        fn_71000733e4(manager);
        g_unk_7101d47348 = manager;
    }
    return g_unk_7101d47348;
}

static inline void Remove(UnkFxObject_ovb0041*& fx) {
    if (fx) {
        fn_71011a91c4(ModelManager(), fx, 0);
        fx = nullptr;
    }
}

static inline void Place(UnkFxObject_ovb0041* fx, const CVector3D& position, const CVector3D& rotation,
                         const CVector3D& scale) {
    fx->vtable->set_position(fx, reinterpret_cast<const Vector3*>(&position));
    fx->vtable->set_rotation(fx, reinterpret_cast<const Vector3*>(&rotation));
    fx->vtable->set_scale(fx, reinterpret_cast<const Vector3*>(&scale));
}

static inline void Start(UnkModelManager* manager, UnkFxObject_ovb0041* fx) {
    fx->vtable->set_loop(fx, false);
    fx->vtable->set_speed(fx, 1.0f);
    fn_71011a9bb4(manager, fx);
}

static inline UnkFxObject_ovb0041* PlayEffect(UnkModelManager* manager, const void* path,
                                              UnkPlacementVector_lc9eb08 position,
                                              UnkPlacementVector_lc9eb08 rotation, UnkPlacementVector_lc9eb08 scale) {
    UnkFxObject_ovb0041* fx = fn_71003b7db0(manager, path, 0, 1);
    if (fx) {
        Place(fx, position, rotation, scale);
        fn_7100146dac(reinterpret_cast<UnkSwitchObject*>(fx), true);
        Start(manager, fx);
    }
    return fx;
}

static inline UnkFxObject_ovb0041* PlayModel(UnkModelManager* manager, const void* path,
                                             UnkPlacementVector_lc9eb08 position, UnkPlacementVector_lc9eb08 rotation,
                                             UnkPlacementVector_lc9eb08 scale) {
    void* object = fn_7100846678(manager, path, 0, 1);
    UnkFxObject_ovb0041* fx = static_cast<UnkFxObject_ovb0041*>(object);
    UnkSwitchObject* model = static_cast<UnkSwitchObject*>(object);
    if (object) {
        Place(fx, position, rotation, scale);
        fn_7100145e94(model, true);
        Start(manager, fx);
    }
    return fx;
}

// The colour cubed component by component.
static inline UnkV4_b47 Cubed(UnkTileColor_lc9eb08 c) {
    const UnkV4_b47* value = reinterpret_cast<const UnkV4_b47*>(&c);
    UnkV4_b47 squared = fn_71000307d0(value, value);
    return fn_71000307d0(&squared, value);
}

template <class V>
static inline const CColor4F& AsColor(const V& v) {
    return reinterpret_cast<const CColor4F&>(v);
}

static inline UnkTileModel_lc9eb08* AsModel(UnkFxObject_ovb0041* fx) {
    return reinterpret_cast<UnkTileModel_lc9eb08*>(fx);
}

static inline UnkSwitchObject* AsSwitch(UnkFxObject_ovb0041* fx) { return reinterpret_cast<UnkSwitchObject*>(fx); }

static inline void Turn(UnkFxObject_ovb0041* fx, const Vector3& rotation) { fn_7100145f3c(AsSwitch(fx), &rotation); }

static inline void SetEffectColor(UnkFxObject_ovb0041* fx, const UnkV4_b47& color) {
    fn_7100146c50(reinterpret_cast<UnkMissilePart*>(fx), 0, const_cast<UnkV4_b47*>(&color), 1);
}

static inline UnkEntryListA1_134* Entries(UnkFxObject_ovb0041* fx) {
    return reinterpret_cast<UnkEntryListA1_134*>(AsModel(fx)->slots->info);
}

static inline f32 RandomRange(f32 min, f32 max) {
    f32 t = static_cast<f32>((rand() & 0x7fff) * (1.0 / 32767.0));
    return t * (max - min) + min;
}

static inline SoundHandle PlayPreset(const base::core::CAssetLink& preset, const Vector3& position) {
    return fn_710102510c(g_unk_7101d47318, &preset.ids, &position.x, nullptr, 0);
}

static inline UnkSound* GetSoundObject(const SoundHandle& handle) {
    if (handle.ref && handle.serial != -1 && handle.ref->serial == handle.serial)
        return handle.ref->object;
    return nullptr;
}

static inline UnkSoundDef* PresetOf(const base::core::CAssetLink& link) {
    base::core::CAsset* asset = nullptr;
    if (link.ids.id.data != &g_string_pool->empty && link.ids.path.data != &g_file_path_pool->empty) {
        asset = link.resource;
        if (asset && !fn_710009d50c(asset->refl_GetDynamicClass(), fn_710102df18()))
            asset = nullptr;
    }
    return reinterpret_cast<UnkSoundDef*>(asset);
}

static inline void NotifyBoss(const UnkTile_lc9eb08* self) {
    UnkBossEntity_lc9eb08* boss = TeamManager()->boss;
    if (!boss)
        return;
    UnkBossActor_lc9eb08* actor = boss->actor;
    if (!actor)
        return;
    ReflectedObject* ai = actor->ai;
    if (ai && fn_710009d50c(ai->refl_GetDynamicClass(), fn_71003ab524())) {
        typedef void (*Fn)(ReflectedObject*, const UnkTile_lc9eb08*);
        (*reinterpret_cast<Fn**>(ai))[0x800 / 8](ai, self);
    }
}

static inline void UnveilItem(const UnkQueryObj* tile) {
    UnkPickableList_lc9eb08* items = fn_71009cf764();
    for (UnkPickableEntry_lc9eb08 **it = items->data, **end = it + items->count; it != end; ++it) {
        if (!*it)
            continue;
        ReflectedObject* item = (*it)->component;
        if (item && fn_710009d50c(item->refl_GetDynamicClass(), fn_71009ce53c()) && fn_71009d382c(item, tile)) {
            CPickableItemComponent_MarkUnveiled(reinterpret_cast<UnkPickPicked_ovb0094*>(item));
            break;
        }
    }
}

static inline void SetEntryColor(UnkEntryListA1_134* list, u32 index, const CColor4F* color) {
    fn_7100193410(list, index, 0, fn_7100030878(color), 1);
}

// Blends each entry's colour towards the tile type's by its third colour's alpha.
static inline void TintEntries(UnkFxObject_ovb0041* fx, const CColor4F& tint) {
    CColor4F amount(1.0f, 1.0f, 1.0f, 1.0f);
    CColor4F color(1.0f, 1.0f, 1.0f, 1.0f);
    u32 count = Entries(fx)->count;
    for (u32 i = 0; i < count; ++i) {
        fn_71001934e0(Entries(fx), i, 2, &amount, 1);
        fn_71001934e0(Entries(fx), i, 0, &color, 1);
        if (amount.a > 0.0f) {
            CColor4F blended = LerpColor4FClampedNonNegative(amount.a, color, tint);
            SetEntryColor(Entries(fx), i, &blended);
        }
    }
}

void fn_7100c9eb08(UnkQueryObj* tile, s32 old_state, s32 new_state, bool quiet, bool rumble) {
    if (new_state == 0)
        return;
    UnkTile_lc9eb08* self = reinterpret_cast<UnkTile_lc9eb08*>(tile);
    f32 x = self->x;
    f32 y = self->y;
    f32 size = g_unk_710164ba70;
    f32 half = size * 0.5f;
    Vector3 position(x + half, y + half, size);

    if (old_state == 0) {
        fn_7100ca34f4(self->group, self->field_0x8, self->field_0xc);
        PlayPreset(self->hit_sound, position);
        NotifyBoss(self);
    }

    bool breaking = old_state == 0 || old_state == 1;
    if (breaking) {
        if (new_state != 1)
            UnveilItem(tile);
        if (quiet)
            return;

        u32 step = new_state == 2 && old_state == 0 ? 1 : old_state;
        UnkModelManager* manager = ModelManager();
        const base::global::FilePathStrIdBase* paths = self->type == 8   ? g_unk_7172795e88.fx_baby
                                                       : self->type == 7 ? g_unk_7172795e88.fx_weight
                                                                         : g_unk_7172795e88.fx_default;
        UnkFxObject_ovb0041* fx = PlayEffect(manager, &paths[step], reinterpret_cast<const CVector3D&>(position),
                                             CVector3D{1.0f, 1.0f, 1.0f}, CVector3D{1.0f, 1.0f, 1.0f});
        if (new_state == 2) {
            Remove(self->model);
            Remove(self->effect);
            // The broken tile's model fades out, turned at random, in the colour of its type.
            UnkFxObject_ovb0041* broken = PlayModel(
                ModelManager(), &g_unk_7172795e88.powerbeam_destroy[2], reinterpret_cast<const CVector3D&>(position),
                CVector3D{1.0f, 1.0f, 1.0f}, CVector3D{1.0f, 1.0f, 1.0f});
            UnkTileModel_lc9eb08* model = AsModel(broken);
            model->SetTime(0.5f, true);
            model->Blend(0.5f, 0, 0, CColor4F(0.0f, 0.0f, 0.0f, 1.0f), CColor4F(0.0f, 0.0f, 0.0f, 0.0f));
            Turn(broken, Vector3(RandomRange(0.0f, 6.28318548f), 0.0f, 0.0f));
            model->SetColor(2, Cubed(g_unk_710164b9c4[self->type]));
            model->SetColor(1, Cubed(g_unk_710164b9c4[self->type]));
        }
        if (step != 0 && fx)
            TintEntries(fx, AsColor(g_unk_710164b9c4[self->type]));

        SoundHandle handle = PlayPreset(self->break_sound, position);
        if (rumble && GetSoundObject(handle)) {
            // Rumbles as the break sound does.
            if (UnkSoundDef* preset = PresetOf(self->break_sound)) {
                UnkInlineSoundDesc sound;
                fn_7101037bc0(preset, &sound, nullptr, 0);
                sound.field_0x6d = false;
                fn_7100074c60(RumbleManager(), reinterpret_cast<const UnkTunableRumble_l074c60*>(&sound));
            }
        }
    } else if (old_state == 2 && new_state == 1 && !quiet) {
        // The tile starts to come back: its respawning model and effect, in the colour of its type.
        const Vector3* zero = reinterpret_cast<const Vector3*>(&g_unk_710164779c);
        const Vector3* one = reinterpret_cast<const Vector3*>(&g_vector3d_one);
        Remove(self->model);
        Remove(self->effect);

        self->effect = fn_71003b7db0(ModelManager(), &g_unk_7172795e88.fx_respawn[self->type], 0, 1);
        fn_7100146d84(self->effect, &position);
        fn_7100146d98(self->effect, zero);
        fn_7100208fa4(&self->effect->field_0x28, one);
        fn_7100146dac(AsSwitch(self->effect), true);
        SetEffectColor(self->effect, Cubed(g_unk_710164b9c4[self->type]));

        self->model = static_cast<UnkFxObject_ovb0041*>(
            fn_7100846678(ModelManager(), &g_unk_7172795e88.models_respawn[self->type], 0, 1));
        fn_7100145f28(AsSwitch(self->model), &position);
        fn_7100145f3c(AsSwitch(self->model), zero);
        fn_7100207be8(&self->model->field_0x28, one);
        fn_7100145e94(AsSwitch(self->model), true);

        u32 veins;
        u32 veins02;
        u32 opaque;
        fn_7100145f50(AsSwitch(self->model), StringCrc64("mp_selfilumlineartransition_veins", 33), &veins);
        fn_7100145f50(AsSwitch(self->model), StringCrc64("mp_selfilumlineartransition_veins02", 35), &veins02);
        fn_7100145f50(AsSwitch(self->model), StringCrc64("mp_opaque_01", 12), &opaque);

        UnkV4_b47 from = Cubed(g_unk_710164b9c4[self->type]);
        UnkV4_b47 to = Cubed(g_unk_710164b9c4[self->type]);
        from.w = 0.0f;
        to.w = 1.0f;
        AsModel(self->model)->Blend(0.2f, veins, 1, CColor4F(0.0f, 0.0f, 0.0f, 0.25f), CColor4F(0.0f, 0.0f, 0.0f, 1.0f));
        AsModel(self->model)
            ->Blend(0.2f, veins02, 1, CColor4F(0.0f, 0.0f, 0.0f, 0.25f), CColor4F(0.0f, 0.0f, 0.0f, 1.0f));
        AsModel(self->model)->Blend(0.65f, opaque, 0, AsColor(from), AsColor(to));
        AsModel(self->model)->SetSlotColor(opaque, 1, Cubed(g_unk_710164b9c4[self->type]));
        AsModel(self->model)->SetTime(0.65f, true);

        PlayPreset(self->respawn_sound, position);
        g_unk_7172795e88.kaerb[0].Init("generic/kaerb_elit_01.wav");
        g_unk_7172795e88.kaerb[1].Init("generic/kaerb_elit_02.wav");
        g_unk_7172795e88.kaerb[2].Init("generic/kaerb_elit_03.wav");
        g_unk_7172795e88.kaerb[3].Init("generic/kaerb_elit_04.wav");
    }
}
