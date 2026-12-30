// GUI::CHUD (unit 2751): the per-frame update. It works out whether the HUD is to be seen (the player's show and hide
// tracks, the forced state, the camera, the hyper beam), then keeps the minimap's object and the counters' animations
// up to date and sends "OnEnergyFill".
#include <math.h>

#include "../../../game_s7/UnkGuiS7.h"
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
#include "game/UnkEmmyRegistry_b55.h"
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
#include "reflected/GUI/CHUD.h"
#include "types.h"

using base::math::CVector2D;
using base::math::CVector3D;
using base::reflection::ReflectedObject;

using EForceVisibilityState = GUI::CHUD::EForceVisibilityState;

struct UnkStepped_l1e1558 {
    void** vtable;

    void Update(f32 dt) { reinterpret_cast<void (*)(UnkStepped_l1e1558*, f32)>(vtable[0x98 / 8])(this, dt); }
};

struct UnkPlayerForm_l1e1558 {
    u8 pad_0x0[0x70];
    s32 field_0x70;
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
    UnkEnergyHolder_l1e1558* field_0xe8;  // 0xe8
};

struct UnkHudPlayer_l1e1558 {
    u8 pad_0x0[0x1c0];
    UnkPlayerForm_l1e1558* field_0x1c0;  // 0x1c0
    u8 pad_0x1c8[0x58];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x80];
    UnkComponent_710035131c* gun;  // 0x2a8
    u8 pad_0x2b0[0x30];
    UnkEnergyOwner_l1e1558* field_0x2e0;  // 0x2e0
};
static_assert(__builtin_offsetof(UnkHudPlayer_l1e1558, field_0x2e0) == 0x2e0, "layout");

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

struct UnkEmmyActor_l1e1558 {
    u8 pad_0x0[0x30];
    void* owner;  // 0x30
};

// GUI::CHUD::SResourceAnimation as this function uses it.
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

static inline UnkGuiDisplayObject* Object(GUI::CHUD* self) {
    return reinterpret_cast<UnkGuiDisplayObject*>(self);
}

static inline UnkGuiDisplayObject* Target(const WeakHandle* handle) {
    return reinterpret_cast<UnkGuiDisplayObject*>(handle->target);
}

static inline UnkGuiDisplayObject* FirstChild(GUI::CHUD* self) {
    return reinterpret_cast<UnkGuiDisplayObject*>(self->lstChildren.head->value);
}

// The minimap of the HUD, or null.
static inline UnkGuiDisplayObject* Minimap(const GUI::CHUD* self) {
    return self->field_0x2c8 ? Target(self->field_0x2c8) : nullptr;
}

// Sends the display object an event (slot 61; the class's reflected description does not give it).
static inline void SendEvent(GUI::CHUD* self, const char* name, bool flag) {
    using Send = void (*)(GUI::CHUD*, const char*, bool);
    (*reinterpret_cast<Send**>(self))[0x1e8 / 8](self, name, flag);
}

// One of the map manager's two layouts of the minimap.
struct UnkMinimapLayout_l1e1558 {
    u8 pad_0x0[0xc];
    CVector2D position;  // 0xc
    CVector2D size;      // 0x14
    f32 scale;           // 0x1c
    u8 pad_0x20[0x18];
};

struct UnkMinimap_l1e1558 {
    u8 pad_0x0[0x98];
    UnkMinimapLayout_l1e1558 field_0x98;
    UnkMinimapLayout_l1e1558 field_0xd0;
};

struct UnkParams_l1e1558 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual bool vf_0x20();
};

struct UnkModes_l1e1558 {
    u8 pad_0x0[0xb8];
    bool field_0xb8;
    u8 pad_0xb9[2];
    bool field_0xbb;
};

struct UnkColor_l1e1558 {
    f32 r, g, b, a;
};

struct UnkHud_1e50;
struct UnkHud_l1e2190;
struct UnkGuiParams_gdo;
struct UnkVec2f;
ReflectedObject* fn_7100d7879c(void* owner);  // the owner's grab component
void fn_71011e1e50(UnkHud_1e50* self, bool shown, bool keep, bool highlight);
void fn_71011e2190(UnkHud_l1e2190* self);
UnkHudAnimationPtr_l1e1558& fn_71011e1f5c(UnkHudAnimations_l1e1558* self, u32 index);
void fn_71011cfdb8(UnkGuiObj* object, const UnkVec2f* scale);
UnkGuiParams_gdo* fn_71011ce24c(UnkGuiDisplayObject* self);

extern CVector2D g_unk_7101cb6378 __attribute__((visibility("hidden")));  // the minimap picture's size

static inline UnkHudAnimations_l1e1558& Animations(GUI::CHUD* self) {
    return reinterpret_cast<UnkHudAnimations_l1e1558&>(self->animations);
}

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

// Whether the HUD is to be seen when neither a track nor the camera decides it. The callers take these two results
// apart as structs, not as a bool.
struct UnkVisible_l1e1558 {
    bool value;
};

// What the player's tracks say: whether one of them decides, and whether the HUD is then to be seen.
struct UnkTrackVisible_l1e1558 {
    bool decided;
    bool value;
};

static inline void ReadVisible(GUI::CHUD* self, bool& visible) {
    visible = !self->hidden;
    if (visible) {
        UnkHudPlayer_l1e1558* player = Player();
        if (player && player->field_0x1c0)
            visible = player->field_0x1c0->field_0x70 != 2;
    }
}

static inline UnkVisible_l1e1558 VisibleByState(GUI::CHUD* self) {
    bool visible;
    if (self->field_0x4a0 == EForceVisibilityState::FORCE_VISIBLE_NO_FADE ||
        self->field_0x4a0 == EForceVisibilityState::FORCE_VISIBLE_WITH_FADE)
        visible = true;
    else if (self->field_0x4a0 != EForceVisibilityState::DONT_FORCE)
        visible = false;
    else
        ReadVisible(self, visible);
    return {visible};
}

static inline UnkTrackVisible_l1e1558 VisibleByTracks() {
    UnkHudPlayer_l1e1558* player = Player();
    if (!player || !player->animation)
        return {false, false};
    UnkAnimationComponent* animation = player->animation;
    if (fn_710117b348(animation, CCharClassShowHUDTrack::refl_GetClass()))
        return {true, true};
    UnkTrackQuery query = {CCharClassHideHUDTrack::refl_GetClass(), nullptr, -1.0f};
    if (fn_710117b08c(animation, &query) && static_cast<CCharClassHideHUDTrack*>(query.result)->bHUD)
        return {true, false};
    return {false, false};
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

static inline void SetColor(UnkGuiDisplayObject* object, f32 r, f32 g, f32 b, f32 alpha) {
    UnkColor_l1e1558 color = {r, g, b, alpha};
    unk_gui::fn_71011cfc24(object, reinterpret_cast<const unk_gui::UnkColor&>(color), 1);
}

static inline void SetScale(UnkGuiDisplayObject* object, f32 x, f32 y) {
    CVector2D scale = {x, y};
    fn_71011cfdb8(object, reinterpret_cast<const UnkVec2f*>(&scale));
}

// Gives the layout's minimap the map manager's picture, colour and place.
static inline void UpdateMinimap(GUI::CHUD* self) {
    if (!Minimap(self))
        return;
    UnkMinimapManager_e9336c* map = static_cast<UnkMinimapManager_e9336c*>(g_unk_7101d47310->field_0x2228);
    bool shown = !fn_710002fb70(map->closing_timer);
    bool changed = false;
    if (IsShown(Target(self->field_0x2c8)) != shown) {
        if (shown)
            fn_71011cdc30(Object(self), true);
        fn_71011cdce8(Minimap(self), shown);
        changed = true;
    }

    f32 fade = map->fade;
    const CVector3D& tint =
        map->highlight
            ? g_vector3d_one
            : reinterpret_cast<const CMinimapManager::CTunableMinimapManager&>(g_tunable_minimap_manager)
                  .vCameraLimitsColor;
    CVector3D linear = tint;
    UnkGuiDisplayObject* object = Minimap(self);
    f32 r = powf(linear.x, 1.0f / 2.2f);
    f32 g = powf(linear.y, 1.0f / 2.2f);
    f32 b = powf(linear.z, 1.0f / 2.2f);
    SetColor(object, r, g, b, fade);

    UnkMinimap_l1e1558* layouts = reinterpret_cast<UnkMinimap_l1e1558*>(map);
    const UnkMinimapLayout_l1e1558& layout = fn_710002fb70(map->timer) ? layouts->field_0xd0 : layouts->field_0x98;
    f32 scale_x = layout.scale * (layout.size.x / (g_unk_7101cb6378.x + 0.0f));
    f32 scale_y = layout.scale * (layout.size.y / (g_unk_7101cb6378.y + 0.0f));
    SetScale(Minimap(self), scale_x, scale_y);
    UnkPixelStatic_l1e1558* pixel = &g_unk_7172a0ffd4;
    if (__builtin_expect(!(__atomic_load_n(reinterpret_cast<u8*>(&pixel->guard), __ATOMIC_ACQUIRE) & 1), 0)) {
        if (__cxa_guard_acquire(&pixel->guard)) {
            pixel->pixel_up = -1.0f / static_cast<f32>(fn_7100132fd0());
            __cxa_guard_release(&pixel->guard);
        }
    }
    CVector2D position = {layout.position.x * 0.5f, layout.position.y * 0.5f};
    fn_71011cc940(Minimap(self), position.x);
    fn_71011ccd20(Minimap(self), position.y + pixel->pixel_up);
    if (changed)
        Target(self->field_0x2c8)->vf_0x88();
}

void fn_71011e1558(GUI::CHUD* self, f32 dt) {
    fn_71011d8fe4(reinterpret_cast<UnkNewGameScreen*>(self), dt);
    CCameraComponent* camera = fn_7100defcec(g_unk_7101d47310);
    if (self->field_0x235)
        self->skip_camera_checks = true;
    else if (camera && self->skip_camera_checks)
        self->skip_camera_checks = fn_71010e5cfc(camera);
    else
        self->skip_camera_checks = false;

    bool visible;
    const UnkTrackVisible_l1e1558 tracks = VisibleByTracks();
    if (tracks.decided) {
        visible = tracks.value;
    } else {
        visible = VisibleByState(self).value;
        if (visible && self->field_0x4a0 == EForceVisibilityState::DONT_FORCE && !self->field_0x235 &&
            !self->skip_camera_checks && camera) {
            visible = !fn_71010e5cfc(camera);
            if (!visible) {
                UnkBossHandle_l1e1558* boss = TeamManager()->boss;
                UnkBossActor_l1e1558* actor = boss ? boss->target : nullptr;
                if (actor && actor->grab && fn_710113d83c(actor->grab)) {
                    UnkBossCharClass_l1e1558* char_class = BossCharClass(actor);
                    visible = char_class && char_class->field_0x50c == 0;
                } else {
                    UnkEmmyList_b55 emmys(g_unk_71726af0a8->field_0x8);
                    for (UnkEmmyEntryPtr_b55 *it = emmys.items(), *end = emmys.items() + emmys.count; it != end; ++it) {
                        UnkEmmyActor_b55* emmy = static_cast<UnkEmmyEntry_b55*>(it->h.ptr)->actor;
                        if (ReflectedObject* grab =
                                fn_7100d7879c(reinterpret_cast<UnkEmmyActor_l1e1558*>(emmy)->owner))
                            visible = fn_710113d83c(grab);
                    }
                }
            } else {
                visible &= FreeCamera(camera) == nullptr;
            }
            if (UnkHyperBeamGun_l1e1558* gun = HyperBeam(Player()))
                visible = !gun->field_0x1901;
        }
    }
    if (self->field_0x232 != visible) {
        fn_71011e1e50(reinterpret_cast<UnkHud_1e50*>(self), visible, true, true);
        if (self->field_0x4a4 || self->field_0x4a0 == EForceVisibilityState::FORCE_VISIBLE_NO_FADE ||
            self->field_0x4a0 == EForceVisibilityState::FORCE_INVISIBLE_NO_FADE) {
            fn_71011cdc30(Object(self), visible);
            self->field_0x4a4 = false;
        }
        self->field_0x232 = visible;
    }
    self->field_0x234 = visible;

    if (self->field_0x258) {
        UnkEnergyOwner_l1e1558* owner = Player()->field_0x2e0;
        if (owner && owner->field_0xe8 && owner->field_0xe8->target)
            owner->field_0xe8->target->Update(dt);
    }

    UpdateMinimap(self);

    if (!(self->field_0x230 && !visible)) {
        u32 count = Animations(self).count;
        u32 index = 0;
        for (u32 i = 0; i < count; ++i) {
            fn_71011e1f5c(&Animations(self), index).ptr->Update(dt);
            if (fn_71011e1f5c(&Animations(self), index).ptr->finished) {
                Erase(Animations(self), index);
                --index;
                if (self->field_0x230 && Animations(self).count == 0)
                    self->field_0x230 = false;
            }
            ++index;
        }
    }

    if (self->field_0x231 &&
        reinterpret_cast<UnkParams_l1e1558*>(fn_71011ce24c(FirstChild(self)))->vf_0x20()) {
        SendEvent(self, "OnEnergyFill", false);
        self->field_0x231 = false;
    }

    UnkModes_l1e1558* modes = reinterpret_cast<UnkModes_l1e1558*>(g_unk_71726bc570);
    if (modes->field_0xb8 && modes->field_0xbb && !fn_7100decc5c(g_unk_7101d47310))
        fn_71011e2190(reinterpret_cast<UnkHud_l1e2190*>(self));
}
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
