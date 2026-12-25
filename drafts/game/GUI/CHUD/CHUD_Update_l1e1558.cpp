// GUI::CHUD (unit 2751): the per-frame update. Works out whether the HUD is to be seen (the player's tracks, the
// forced state, an ANIMATED or free camera, the hyper beam) and fades it when that changed, then keeps the minimap's picture, the
// counters' animations, the energy's "OnEnergyFill" event and the boss rush's time up to date.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "../../../../src/game_s7/UnkGuiS7.h"
#include "base/CountedRef.h"
#include "base/global/CRntVector.h"
#include "base/math/CVector.h"
#include "base/math/UnkOneVector3.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "base/tunable/CTunable.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CBossAIComponent.h"
#include "game/CCameraComponent.h"
#include "game/CGrabComponent.h"
#include "game/CGunComponent.h"
#include "game/CTeamManager/CTunableTeamManager.h"
#include "game/GUI/CDisplayObjectContainer.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkCameraCtrl.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkMinimapManagerView.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2566.h"
#include "game/UnkTU2747.h"
#include "game/UnkTU39.h"
#include "game/operator_new.h"
#include "reflected/CCharClassHideHUDTrack.h"
#include "reflected/CCharClassShowHUDTrack.h"
#include "reflected/CMinimapManager/CTunableMinimapManager.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::reflection::ReflectedObject;

// GUI::CHUD::EForceVisibilityState.
enum {
    kDontForce = 0,
    kVisibleWithFade = 1,
    kVisibleNoFade = 3,
    kInvisibleNoFade = 4,
};

// A component that is stepped each frame.
struct UnkStepped_l1e1558 {
    void** vtable;

    void Update(f32 dt) { reinterpret_cast<void (*)(UnkStepped_l1e1558*, f32)>(vtable[0x98 / 8])(this, dt); }
};

struct UnkPlayerForm_l1e1558 {
    u8 pad_0x0[0x70];
    s32 mode;  // 0x70: 2 shows no HUD
};

struct UnkHyperBeamGun_l1e1558 : ReflectedObject {
    u8 pad_0x8[0x1901 - 0x8];
    bool field_0x1901;
};

struct UnkEnergyHolder_l1e1558 {
    u8 pad_0x0[0x10];
    UnkStepped_l1e1558* target;  // 0x10
};

struct UnkEnergyOwner_l1e1558 {
    u8 pad_0x0[0xe8];
    UnkEnergyHolder_l1e1558* energy;  // 0xe8
};

struct UnkHudPlayer_l1e1558 {
    u8 pad_0x0[0x1c0];
    UnkPlayerForm_l1e1558* form;  // 0x1c0
    u8 pad_0x1c8[0x58];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x80];
    UnkComponent_710035131c* gun;  // 0x2a8
    u8 pad_0x2b0[0x30];
    UnkEnergyOwner_l1e1558* energy_owner;  // 0x2e0
};
static_assert(__builtin_offsetof(UnkHudPlayer_l1e1558, energy_owner) == 0x2e0, "layout");

struct UnkBossCharClass_l1e1558 : ReflectedObject {
    u8 pad_0x8[0x50c - 0x8];
    u8 field_0x50c;
};

struct UnkBossAI_l1e1558 : ReflectedObject {
    u8 pad_0x8[8];
    ReflectedObject* char_class;  // 0x10
};

struct UnkBossActor_l1e1558 {
    u8 pad_0x0[0x240];
    ReflectedObject* ai;  // 0x240
    u8 pad_0x248[0x18];
    void* grab;  // 0x260
};

struct UnkBossHandle_l1e1558 {
    u8 pad_0x0[0x10];
    UnkBossActor_l1e1558* target;  // 0x10
};

struct UnkTeamManager_l1e1558 {
    u8 pad_0x0[0x100];
    UnkBossHandle_l1e1558* boss;  // 0x100
};

// The list of the E.M.M.I. (as src/game/CEmmyStateOverrideLogicAction/CEmmyStateOverrideLogicAction_SetUp_b55.cpp
// copies it).
struct UnkEmmyActor_l1e1558 {
    u8 pad_0x0[0x30];
    void* owner;  // 0x30
};

struct UnkEmmyEntry_l1e1558 : base::RefCounted {
    u8 pad_0xc[4];
    UnkEmmyActor_l1e1558* actor;  // 0x10
};

struct __attribute__((packed, aligned(4))) UnkEmmyEntryPtr_l1e1558 {
    base::CountedRef h;
};

struct UnkEmmyList_l1e1558 {
    u32 count;
    u32 storage[2 * 2];  // 0x4, the references, two words each

    UnkEmmyList_l1e1558(const UnkEmmyList_l1e1558& other) {
        for (u64 i = 0; i < other.count; ++i) {
            At(i).h.ptr = nullptr;
            At(i).h.Set(other.At(i).h.ptr);
        }
        count = other.count;
    }
    UnkEmmyEntryPtr_l1e1558& At(u64 index) { return reinterpret_cast<UnkEmmyEntryPtr_l1e1558*>(storage)[index]; }
    const UnkEmmyEntryPtr_l1e1558& At(u64 index) const {
        return reinterpret_cast<const UnkEmmyEntryPtr_l1e1558*>(storage)[index];
    }
    UnkEmmyEntryPtr_l1e1558* begin() { return reinterpret_cast<UnkEmmyEntryPtr_l1e1558*>(&storage); }
    UnkEmmyEntryPtr_l1e1558* end() {
        return begin() + count;
    }
    ~UnkEmmyList_l1e1558() {
        for (u64 i = 0; i < count; ++i) {
            base::RefCounted* p = At(i).h.ptr;
            if (p && --p->ref_count == 0)
                p->Delete();
        }
    }
};

struct UnkEmmyRegistry_l1e1558 {
    u8 pad_0x0[8];
    UnkEmmyList_l1e1558 list;  // 0x8
};

// A counter's animation, owned by the HUD.
struct UnkHudAnimation_l1e1558 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();        // destroys it
    virtual void Update(f32 dt);   // 0x18
    u8 pad_0x8[0x14];
    bool finished;  // 0x1c
};

struct UnkHudAnimationPtr_l1e1558 {
    UnkHudAnimation_l1e1558* ptr;

    UnkHudAnimationPtr_l1e1558(UnkHudAnimationPtr_l1e1558&& other) {
        UnkHudAnimation_l1e1558* p = other.ptr;
        other.ptr = nullptr;
        ptr = p;
    }
    ~UnkHudAnimationPtr_l1e1558() {
        UnkHudAnimation_l1e1558* old = ptr;
        ptr = nullptr;
        if (old)
            old->vf_0x10();
    }
};
using UnkHudAnimations_l1e1558 = base::global::CRntVector<UnkHudAnimationPtr_l1e1558>;

// Moves the animation after `index` down into its place.
static inline void MoveNextDown(UnkHudAnimations_l1e1558& animations, u64 index) {
    UnkHudAnimationPtr_l1e1558* at = &animations.data[index];
    new (at) UnkHudAnimationPtr_l1e1558(static_cast<UnkHudAnimationPtr_l1e1558&&>(at[1]));
    (&animations.data[index])[1].~UnkHudAnimationPtr_l1e1558();
}

// Destroys the animation at `index` and moves the later ones down.
static inline void Erase(UnkHudAnimations_l1e1558& animations, u32 index) {
    if (index >= animations.count)
        return;
    animations.data[index].~UnkHudAnimationPtr_l1e1558();
    for (u64 i = index; i < animations.count - 1; ++i)
        MoveNextDown(animations, i);
    animations.count = animations.count - 1;
}

// A child of the HUD's layout and the weak handle of one.
struct UnkHudChild_l1e1558 {
    UnkGuiDisplayObject* object;
    UnkHudChild_l1e1558* next;
};

struct UnkHudRef_l1e1558 {
    u8 pad_0x0[0x10];
    UnkGuiDisplayObject* target;  // 0x10
};

struct UnkHud_l1e1558;
struct UnkHudVtable_l1e1558 {
    void* slots[0x3d];
    void (*SendEvent)(UnkHud_l1e1558* self, const char* name, bool flag);  // 0x1e8
};

struct UnkHud_l1e1558 {
    UnkHudVtable_l1e1558* vtable;
    u8 pad_0x8[0x1c8];
    UnkHudChild_l1e1558* children;  // 0x1d0
    u8 pad_0x1d8[0x58];
    bool hold_animations;      // 0x230
    bool energy_fill_pending;  // 0x231
    bool shown;                // 0x232
    u8 pad_0x233;
    bool children_shown;  // 0x234
    bool field_0x235;     // the ship's recharge station is in use
    bool hidden;          // 0x236
    bool skip_camera_checks;  // 0x237
    u8 pad_0x238[0x20];
    bool filling_aeion;  // 0x258
    u8 pad_0x259[0x6f];
    UnkHudRef_l1e1558* minimap;  // 0x2c8
    u8 pad_0x2d0[0x70];
    UnkHudAnimations_l1e1558 animations;  // 0x340
    u8 pad_0x368[0x4a0 - 0x368];
    s32 force_visibility;  // 0x4a0
    bool skip_fade;        // 0x4a4

    UnkGuiDisplayObject* Minimap() const { return minimap ? minimap->target : nullptr; }
    UnkGuiDisplayObject* Object() { return reinterpret_cast<UnkGuiDisplayObject*>(this); }
};
static_assert(__builtin_offsetof(UnkHud_l1e1558, minimap) == 0x2c8, "layout");
static_assert(__builtin_offsetof(UnkHud_l1e1558, animations) == 0x340, "layout");
static_assert(__builtin_offsetof(UnkHud_l1e1558, force_visibility) == 0x4a0, "layout");

// How the map manager lays the minimap out: in the corner of the screen or over it.
struct UnkMinimapLayout_l1e1558 {
    u8 pad_0x0[0xc];
    CVector2D position;  // 0xc
    CVector2D size;      // 0x14
    f32 scale;           // 0x1c
    u8 pad_0x20[0x18];
};

struct UnkMinimap_l1e1558 {
    u8 pad_0x0[0x98];
    UnkMinimapLayout_l1e1558 small;  // 0x98
    UnkMinimapLayout_l1e1558 large;  // 0xd0
};

// What fades a display object's colour.
struct UnkColorFade_l1e1558 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual bool IsOver();  // 0x20
};

struct UnkModes_l1e1558 {
    u8 pad_0x0[0xb8];
    bool field_0xb8;
    u8 pad_0xb9[2];
    bool field_0xbb;  // a boss rush against the time
};

struct UnkColor_l1e1558 {
    f32 r, g, b, a;
};

struct UnkHud_1e50;
struct UnkHud_l1e2190;
struct UnkGuiParams_gdo;
ReflectedObject* fn_7100d7879c(void* owner);  // the owner's grab component
void fn_71011e1e50(UnkHud_1e50* self, bool shown, bool keep, bool highlight);
void fn_71011e2190(UnkHud_l1e2190* self);
UnkHudAnimationPtr_l1e1558& fn_71011e1f5c(UnkHudAnimations_l1e1558* self, u32 index);
void fn_71011cfdb8(UnkGuiDisplayObject* object, const CVector2D* scale);
UnkGuiParams_gdo* fn_71011ce24c(UnkGuiDisplayObject* self);

extern CVector2D g_unk_7101cb6378 __attribute__((visibility("hidden")));  // the minimap picture's size

static inline UnkHudPlayer_l1e1558* Player() {
    return reinterpret_cast<UnkHudPlayer_l1e1558*>(fn_7100dec788(g_unk_7101d47310));
}

static inline UnkTeamManager_l1e1558* TeamManager() {
    char* manager = g_unk_71726b2398;
    if (!manager) {
        manager = static_cast<char*>(AllocateObject(0x108, 0x3f));
        fn_71011a664c(manager);
        g_unk_71726b2398 = manager;
    }
    return reinterpret_cast<UnkTeamManager_l1e1558*>(manager);
}

// The boss character class of the actor's AI, or null when its AI is not a boss's.
static inline UnkBossCharClass_l1e1558* BossCharClass(UnkBossActor_l1e1558* actor) {
    ReflectedObject* ai = actor->ai;
    if (!ai || !fn_710009d50c(ai->refl_GetDynamicClass(), fn_71003ab524()))
        return nullptr;
    ReflectedObject* char_class = static_cast<UnkBossAI_l1e1558*>(ai)->char_class;
    if (!char_class || !fn_710009d50c(char_class->refl_GetDynamicClass(), fn_71004186ec()))
        return nullptr;
    return static_cast<UnkBossCharClass_l1e1558*>(char_class);
}

// The camera controller, when it is the free camera's.
static inline UnkCameraCtrl* FreeCamera(CCameraComponent* camera) {
    UnkCameraCtrl* control = fn_71010e2080(camera);
    if (!control)
        return nullptr;
    return fn_710009d50c(control->vf_0x0(), fn_71010eee94()) ? control : nullptr;
}

// The player's gun, when it is the hyper beam.
static inline UnkHyperBeamGun_l1e1558* HyperBeam(UnkHudPlayer_l1e1558* player) {
    if (!player || !player->gun)
        return nullptr;
    ReflectedObject* gun = static_cast<ReflectedObject*>(fn_710083cd30(player->gun));
    if (!gun || !fn_710009d50c(gun->refl_GetDynamicClass(), fn_71008424e8()))
        return nullptr;
    return static_cast<UnkHyperBeamGun_l1e1558*>(gun);
}

// Whether the HUD's own flag and the player's form let it be seen.
static inline void ReadVisible(UnkHud_l1e1558* self, bool& visible) {
    visible = !self->hidden;
    if (visible) {
        UnkHudPlayer_l1e1558* player = Player();
        if (player && player->form)
            visible = player->form->mode != 2;
    }
}

// Whether the HUD is to be seen when no track of the player decides it. An ANIMATED camera shows it only while a boss or an
// E.M.M.I. has grabbed the player, a free camera does not.
static inline bool IsVisibleWithoutTracks(UnkHud_l1e1558* self, CCameraComponent* camera) {
    bool visible;
    if (self->force_visibility == kVisibleNoFade || self->force_visibility == kVisibleWithFade)
        visible = true;
    else if (self->force_visibility != kDontForce)
        visible = false;
    else
        ReadVisible(self, visible);
    if (visible && self->force_visibility == kDontForce && !self->field_0x235 && !self->skip_camera_checks && camera) {
        visible = !fn_71010e5cfc(camera);
        if (!visible) {
            UnkBossHandle_l1e1558* boss = TeamManager()->boss;
            UnkBossActor_l1e1558* actor = boss ? boss->target : nullptr;
            if (actor && actor->grab && fn_710113d83c(actor->grab)) {
                UnkBossCharClass_l1e1558* char_class = BossCharClass(actor);
                visible = char_class && char_class->field_0x50c == 0;
            } else {
                UnkEmmyList_l1e1558 emmys(reinterpret_cast<UnkEmmyRegistry_l1e1558*>(g_unk_71726af0a8)->list);
                for (UnkEmmyEntryPtr_l1e1558& emmy : emmys) {
                    if (ReflectedObject* grab =
                            fn_7100d7879c(static_cast<UnkEmmyEntry_l1e1558*>(emmy.h.ptr)->actor->owner))
                        visible = fn_710113d83c(grab);
                }
            }
        } else {
            visible &= FreeCamera(camera) == nullptr;
        }
        if (UnkHyperBeamGun_l1e1558* gun = HyperBeam(Player()))
            visible = !gun->field_0x1901;
    }
    return visible;
}

static inline bool IsToBeShown(UnkHud_l1e1558* self, CCameraComponent* camera) {
    if (UnkHudPlayer_l1e1558* player = Player()) {
        if (UnkAnimationComponent* animation = player->animation) {
            if (fn_710117b348(animation, CCharClassShowHUDTrack::refl_GetClass()))
                return true;
            UnkTrackQuery query = {CCharClassHideHUDTrack::refl_GetClass(), nullptr, -1.0f};
            if (fn_710117b08c(animation, &query) && static_cast<CCharClassHideHUDTrack*>(query.result)->bHUD)
                return false;
        }
    }

    return IsVisibleWithoutTracks(self, camera);
}

// A function-local static (the height of one pixel, upwards) and its guard.
#pragma pack(push, 4)
struct UnkPixelStatic_l1e1558 {
    f32 pixel_up;
    u8 pad_0x4[0x48];
    u64 guard;  // 0x4c
};
#pragma pack(pop)
extern UnkPixelStatic_l1e1558 g_unk_7172a0ffd4 __attribute__((visibility("hidden")));

extern "C" int __cxa_guard_acquire(u64* guard);
extern "C" void __cxa_guard_release(u64* guard);

static inline bool IsShown(const UnkGuiDisplayObject* object) {
    return object->field_0xb4;
}

static inline bool HoldsAnimations(const UnkHud_l1e1558* self) {
    return self->hold_animations;
}

static inline void SetColor(UnkGuiDisplayObject* object, f32 r, f32 g, f32 b, f32 alpha) {
    UnkColor_l1e1558 color = {r, g, b, alpha};
    unk_gui::fn_71011cfc24(object, reinterpret_cast<const unk_gui::UnkColor&>(color), 1);
}

static inline void SetScale(UnkGuiDisplayObject* object, f32 x, f32 y) {
    CVector2D scale = {x, y};
    fn_71011cfdb8(object, &scale);
}

// Gives the layout's minimap the map manager's picture, colour and place.
static inline void UpdateMinimap(UnkHud_l1e1558* self) {
    if (!self->Minimap())
        return;
    UnkMinimapManager_e9336c* map = static_cast<UnkMinimapManager_e9336c*>(g_unk_7101d47310->field_0x2228);
    bool shown = !fn_710002fb70(map->closing_timer);
    bool changed = false;
    if (IsShown(self->minimap->target) != shown) {
        if (shown)
            fn_71011cdc30(self->Object(), true);
        fn_71011cdce8(self->Minimap(), shown);
        changed = true;
    }

    f32 fade = map->fade;
    const CVector3D& tint =
        map->highlight ? g_vector3d_one
                       : reinterpret_cast<const CMinimapManager::CTunableMinimapManager&>(g_tunable_minimap_manager).vCameraLimitsColor;
    CVector3D linear = tint;
    UnkGuiDisplayObject* object = self->Minimap();
    f32 r = powf(linear.x, 1.0f / 2.2f);
    f32 g = powf(linear.y, 1.0f / 2.2f);
    f32 b = powf(linear.z, 1.0f / 2.2f);
    SetColor(object, r, g, b, fade);

    UnkMinimap_l1e1558* layouts = reinterpret_cast<UnkMinimap_l1e1558*>(map);
    const UnkMinimapLayout_l1e1558& layout = fn_710002fb70(map->timer) ? layouts->large : layouts->small;
    f32 scale_x = layout.scale * (layout.size.x / (g_unk_7101cb6378.x + 0.0f));
    f32 scale_y = layout.scale * (layout.size.y / (g_unk_7101cb6378.y + 0.0f));
    SetScale(self->Minimap(), scale_x, scale_y);
    UnkPixelStatic_l1e1558* pixel = &g_unk_7172a0ffd4;
    if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&pixel->guard), __ATOMIC_ACQUIRE) & 1), 0)) {
        if (__cxa_guard_acquire(&pixel->guard)) {
            pixel->pixel_up = -1.0f / static_cast<f32>(fn_7100132fd0());
            __cxa_guard_release(&pixel->guard);
        }
    }
    CVector2D position = {layout.position.x * 0.5f, layout.position.y * 0.5f};
    fn_71011cc940(self->Minimap(), position.x);
    fn_71011ccd20(self->Minimap(), position.y + pixel->pixel_up);
    if (changed)
        self->minimap->target->vf_0x88();
}

void fn_71011e1558(UnkHud_l1e1558* self, f32 dt) {
    fn_71011d8fe4(reinterpret_cast<UnkNewGameScreen*>(self), dt);
    CCameraComponent* camera = fn_7100defcec(g_unk_7101d47310);
    if (self->field_0x235)
        self->skip_camera_checks = true;
    else if (camera && self->skip_camera_checks)
        self->skip_camera_checks = fn_71010e5cfc(camera);
    else
        self->skip_camera_checks = false;

    bool shown = IsToBeShown(self, camera);
    if (self->shown != shown) {
        fn_71011e1e50(reinterpret_cast<UnkHud_1e50*>(self), shown, true, true);
        if (self->skip_fade || self->force_visibility == kVisibleNoFade ||
            self->force_visibility == kInvisibleNoFade) {
            fn_71011cdc30(self->Object(), shown);
            self->skip_fade = false;
        }
        self->shown = shown;
    }
    self->children_shown = shown;

    if (self->filling_aeion) {
        UnkEnergyOwner_l1e1558* owner = Player()->energy_owner;
        if (owner && owner->energy && owner->energy->target)
            owner->energy->target->Update(dt);
    }

    UpdateMinimap(self);

    if (!(HoldsAnimations(self) & !shown)) {
        u32 count = self->animations.count;
        for (u32 i = 0, index = 0; i < count; ++i, ++index) {
            fn_71011e1f5c(&self->animations, index).ptr->Update(dt);
            if (fn_71011e1f5c(&self->animations, index).ptr->finished) {
                Erase(self->animations, index);
                --index;
                if (self->hold_animations && self->animations.count == 0)
                    self->hold_animations = false;
            }
        }
    }

    if (self->energy_fill_pending &&
        reinterpret_cast<UnkColorFade_l1e1558*>(fn_71011ce24c(self->children->object))->IsOver()) {
        self->vtable->SendEvent(self, "OnEnergyFill", false);
        self->energy_fill_pending = false;
    }

    UnkModes_l1e1558* modes = reinterpret_cast<UnkModes_l1e1558*>(g_unk_71726bc570);
    if (modes->field_0xb8 && modes->field_0xbb && !fn_7100decc5c(g_unk_7101d47310))
        fn_71011e2190(reinterpret_cast<UnkHud_l1e2190*>(self));
}
