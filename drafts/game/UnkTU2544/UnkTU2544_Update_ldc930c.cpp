// UnkTU2544 (boss rush survival configuration): the rush's update: restores the volume after the fade in, skips
// a level's intro, notices that the level's boss is beaten and fades out, counts the time, and shows the time a
// survival run adds. Names and layouts are placeholders.
#include <stdio.h>

#include "base/UnkNoArg.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/snd/CSoundSystem.h"
#include "game/CAIManager/CTunableAIManager.h"
#include "game/CAbilityGhostAura.h"
#include "game/CAnimationComponent.h"
#include "game/CHydrogigaAIComponent.h"
#include "game/CInputComponent.h"
#include "game/GUI/CLabel.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkCutscenePlayer.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiLabel.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkManager_71726af468.h"
#include "game/UnkPlayer.h"
#include "game/UnkTU0.h"
#include "game/UnkTU23.h"
#include "game/UnkTU2523.h"
#include "game/UnkTU2544.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2562.h"
#include "game/UnkTU2566.h"
#include "game/UnkTU2656.h"
#include "game/UnkTU2661.h"
#include "game/UnkTU2744.h"
#include "game/UnkTU2747.h"
#include "game/UnkTunableLabelView_b0266.h"
#include "game/UnkVec_710048a194.h"
#include "../../../src/game_s7/UnkGuiS7.h"
#include "game_s2/WeakHandle.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

struct UnkScreenFadeState_b48a3;
struct UnkSurvivalObject_ca218;
struct UnkSurvivalConfig_ca218;
struct UnkSurvivalConfiguration_b46a3;
struct UnkNodeSet695_b43a1;
struct UnkDroppedSlots_b47a3;
struct UnkDroppedSlotsFlags_b47a3;
struct UnkStruct_71011ebdb4;
bool fn_7101053a1c(UnkScreenFadeState_b48a3* self, f32 t);
bool fn_71010694ec(UnkCutscenePlayer_b43a2* self);
bool fn_7100df2568(UnkGameManager* manager);
void fn_7100df6cd0(UnkGameManager* self, f32 a, f32 b);
UnkSurvivalObject_ca218* fn_7100dca218(UnkSurvivalConfig_ca218* self);
void fn_7100dca36c(UnkSurvivalConfiguration_b46a3* self, UnkNoArg);
bool fn_7100475530(UnkNodeSet695_b43a1* self);
u32 CLogicDroppedItemManager_CountActiveSlots(UnkDroppedSlots_b47a3* self);
void CLogicDroppedItemManager_FlagActiveSlotsAboveLimit(UnkDroppedSlotsFlags_b47a3* self, f32 limit);
void fn_71011cfa34(UnkGuiDisplayObject* self, f32 red);
void fn_71011cfab0(UnkGuiDisplayObject* self, f32 green);
void fn_71011cfb2c(UnkGuiDisplayObject* self, f32 blue);
void fn_71011cfdb8(UnkGuiDisplayObject* object, const base::math::CVector2D* scale);

extern const base::math::CVector2D g_unk_7101aa9488;  // where the added time is shown
extern const base::math::CVector3D g_unk_7101aa9490;  // its colour
extern f32 g_unk_7101aa94b0;                          // how long it takes to fade out
extern f32 g_unk_71727bca30;

// The unit's tunable (g_unk_71727bd078), as read here.
struct UnkRushTunables_ldc930c {
    u8 pad_0x0[0x34];
    s32 rounds;
};

// The game's mode (the game manager's +0x498).
struct UnkGameMode_ldc930c {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual bool IsLeaving();  // 0x68
    virtual void Leave();      // 0x70
    CRntString name;           // 0x8
};

// The cutscene that plays (the cutscene manager's +0x58).
struct UnkCutscene_ldc930c {
    u8 pad_0x0[0x18];
    CStrId name;  // 0x18
    u8 pad_0x20[0x178 - 0x20];
    void* take;  // 0x178
    u8 pad_0x180[0x4b0 - 0x180];
    s32 state;  // 0x4b0
    u8 pad_0x4b4[8];
    f32 time;  // 0x4bc
    u8 pad_0x4c0[4];
    f32 fade;  // 0x4c4
    u8 pad_0x4c8[0x503 - 0x4c8];
    bool flag_0x503;
    bool flag_0x504;

    UnkCutscenePlayer_b43a2* Player() { return reinterpret_cast<UnkCutscenePlayer_b43a2*>(this); }
};
static_assert(__builtin_offsetof(UnkCutscene_ldc930c, flag_0x504) == 0x504, "layout");

struct UnkCutsceneManager_ldc930c {
    u8 pad_0x0[0x58];
    UnkCutscene_ldc930c* current;
};

// A component of the player with a state (2: dead), as its ammo and life components are.
struct UnkPlayerPart_ldc930c {
    void** vtable;
    u8 pad_0x8[0x68];
    s32 state;  // 0x70

    void Kill(bool a, bool b) {
        reinterpret_cast<void (*)(UnkPlayerPart_ldc930c*, bool, bool)>(vtable[0x180 / 8])(this, a, b);
    }
};

struct UnkBossAI_ldc930c {
    void** vtable;
    bool IsFighting() { return reinterpret_cast<bool (*)(UnkBossAI_ldc930c*)>(vtable[0x700 / 8])(this); }
};

struct UnkBoss_ldc930c {
    u8 pad_0x0[0x220];
    UnkAnimationComponent* animation;  // 0x220
    u8 pad_0x228[0x18];
    UnkBossAI_ldc930c* ai;  // 0x240
};

struct UnkBossNode_ldc930c {
    UnkBoss_ldc930c* boss;
    UnkBossNode_ldc930c* next;
};

struct UnkGrabber_ldc930c {
    u8 pad_0x0[0x10];
    void* target;
};

struct UnkAIManager_ldc930c {
    u8 pad_0x0[0x228];
    u8 bosses[0x10];  // 0x228: a node set, whose list follows
    u32 boss_count;   // 0x238
    UnkBossNode_ldc930c* first_boss;
    u8 pad_0x248[0x2410 - 0x248];
    UnkGrabber_ldc930c* grabber;  // 0x2410
};

struct UnkRushLevel_ldc930c {
    u8 pad_0x0[0x30];
    CStrId intro;          // 0x30
    CStrId default_intro;  // 0x38: used when there is no other
    f32 intro_end;         // 0x40
    s32 intro_take;        // 0x44: negative for any
    u64 end_action;        // 0x48
    u8 pad_0x50[0x58];

    const CStrId& Intro() const { return intro.data == &g_string_pool->empty ? default_intro : intro; }
};
static_assert(sizeof(UnkRushLevel_ldc930c) == 0xa8, "layout");

// The time a survival run gains, while it is shown.
struct UnkAddedTime_ldc930c {
    s32 seconds;
    f32 delay;
    f32 shown;
    f32 counted;
    f32 fading;
};

// A listener of an animation component, and the weak reference to the component it listens to.
struct UnkAnimationListener_ldc930c {
    void** vtable;
    u64 field_0x8;
    u64 field_0x10;
    UnkWeakRef animation;  // 0x18

    UnkWeakTarget* Target() const { return animation.handle ? animation.handle->target : nullptr; }

    void Release() {
        if (animation.handle) {
            if (animation.handle->target)
                fn_710117b3f0(animation.handle->target, this);
            ResetRef(&animation.handle);
        }
    }

    void Listen(UnkAnimationComponent* component) {
        Release();
        fn_7100316018(reinterpret_cast<UnkWeakTarget*>(component), &animation);
        fn_710117b3e8(Target(), this);
    }
};

struct UnkRush_ldc930c {
    u8 pad_0x0[0xb8];
    bool started;     // 0xb8
    bool dread_rush;  // 0xb9
    bool single;      // 0xba
    bool survival;    // 0xbb
    f32 time_left;    // 0xbc
    u8 pad_0xc0[0x10];
    s32 wins;  // 0xd0
    u8 pad_0xd4[0x100 - 0xd4];
    u32 level;  // 0x100
    u8 pad_0x104[4];
    WeakHandle* boss;                 // 0x108
    UnkRushLevel_ldc930c levels[13];  // 0x110
    u8 pad_0x998[0xa38 - 0x998];
    f64 time;         // 0xa38
    f32 end_delay;    // 0xa40
    bool skip_intro;  // 0xa44
    bool ending;      // 0xa45
    u8 pad_0xa46[2];
    UnkGuiLabel* label;          // 0xa48
    UnkAddedTime_ldc930c added;  // 0xa50
    u8 pad_0xa64[0xc78 - 0xa64];
    bool flag_0xc78;
    u8 pad_0xc79[7];
    UnkAnimationListener_ldc930c listener;  // 0xc80: listens to the level's boss
    u8 pad_0xca0[0x13ec - 0xca0];
    f32 volume;  // 0x13ec

    bool IsLastLevel() const {
        if (survival)
            return level == 12 &&
                   wins >= reinterpret_cast<const UnkRushTunables_ldc930c&>(g_unk_71727bd078).rounds * 12 - 1;
        return !single && level == 12;
    }
};
static_assert(__builtin_offsetof(UnkRush_ldc930c, time) == 0xa38, "layout");
static_assert(__builtin_offsetof(UnkRush_ldc930c, listener) == 0xc80, "layout");
static_assert(__builtin_offsetof(UnkRush_ldc930c, volume) == 0x13ec, "layout");

struct UnkLabelColor_ldc930c {
    f32 r, g, b, a;
    UnkLabelColor_ldc930c(const base::math::CVector3D& rgb, f32 alpha) : r(rgb.x), g(rgb.y), b(rgb.z), a(alpha) {}
};

static inline bool SameId(const CStrId& a, const CStrId& b) { return a.data == b.data; }

static inline void* Effects() { return g_unk_7101d47310->field_0x1040; }

static inline UnkGameMode_ldc930c* Mode() {
    return static_cast<UnkGameMode_ldc930c*>(g_unk_7101d47310->field_0x498);
}

static inline UnkCutscene_ldc930c* CurrentCutscene() {
    return static_cast<UnkCutsceneManager_ldc930c*>(g_unk_7101d47330)->current;
}

static inline UnkAIManager_ldc930c* AIManager() {
    UnkManager_71726af468* manager = g_unk_71726af468;
    if (!manager) {
        manager = static_cast<UnkManager_71726af468*>(AllocateObject(0x2610, 0x3f));
        fn_7100da7e2c(manager);
        g_unk_71726af468 = manager;
    }
    return reinterpret_cast<UnkAIManager_ldc930c*>(manager);
}

static inline void* DroppedItems() {
    void* manager = g_unk_71726eb3e8;
    if (!manager) {
        manager = AllocateObject(0xa0f8, 0x3f);
        fn_7100e211cc(manager);
        g_unk_71726eb3e8 = manager;
    }
    return manager;
}

static const u64 kCurrentTrack = 0xf4061ff25a2163d6;

// Whether every boss of the AI manager's list has died and played enough of its death.
static inline bool AllBossesDead() {
    if (AIManager()->boss_count != 0) {
        for (UnkBossNode_ldc930c* node = AIManager()->first_boss; node; node = node->next) {
            UnkBoss_ldc930c* boss = node->boss;
            if (boss && boss->animation) {
                if (!fn_710117ae38(boss->animation, StringCrc64("death", 5), false))
                    return false;
                if (fn_7101177ea0(boss->animation, kCurrentTrack) < 46.0f)
                    return false;
            }
        }
    }
    return true;
}

// Fades the screen to a grey.
static inline void Fade(void* effects, f32 amount, f32 time) {
    alignas(8) f32 color[3] = {amount, amount, amount};
    fn_7101053850(effects, reinterpret_cast<UnkVec_710048a194*>(color), true, time, 1.0f);
}

// Fades the screen out: to white after the last level, to black after the others.
static inline void FadeOut(UnkRush_ldc930c* self) {
    void* effects = Effects();
    f32 amount;
    if (self->survival) {
        if (self->level == 12 &&
            self->wins >= reinterpret_cast<const UnkRushTunables_ldc930c&>(g_unk_71727bd078).rounds * 12 - 1)
            amount = 1.0f;
        else
            amount = 0.0f;
    } else if (!self->single && self->level == 12) {
        amount = 1.0f;
    } else {
        amount = 0.0f;
    }
    Fade(effects, amount, 0.3f);
}

static inline void EndLevel(UnkRush_ldc930c* self) {
    self->ending = true;
    FadeOut(self);
}

static inline void Setup(UnkGuiRoot* root, UnkGuiDisplayObject* object, const CStrId& name) {
    object->vf_0x18();
    auto* view = reinterpret_cast<UnkTunableLabelView_b0266*>(object);
    view->name = name;
    if (!view->field_0x187 &&
        (view->field_0x188 || view->field_0x184 ||
         (fn_71011cde14(object)->field_0x3c && (fn_71011ceac0(object) || fn_71011ceb34(object)))))
        fn_71011b5598(root, object);
}

static inline void SetPriority(UnkGuiDisplayObject* object, s32 priority, s32 order) {
    typedef void (*Function)(UnkGuiDisplayObject*, s32, s32);
    (*reinterpret_cast<Function**>(object))[0x78 / 8](object, priority, order);
}

static inline void SetScale(UnkGuiDisplayObject* object, f32 size) {
    base::math::CVector2D scale = {size, size};
    fn_71011cfdb8(object, &scale);
}

static inline void RemoveLabel(UnkRush_ldc930c* self) {
    if (self->label) {
        fn_71011b57c4(g_unk_717271e8f8, self->label);
        self->label = nullptr;
    }
}

static inline void CreateLabel(UnkRush_ldc930c* self) {
    {
        UnkGuiRoot* root = g_unk_717271e8f8;
        CStrId name("AddedTime", true);
        UnkGuiLabel* label = static_cast<UnkGuiLabel*>(AllocateObject(0x340, 0xc));
        fn_71011ebdb4(reinterpret_cast<UnkStruct_71011ebdb4*>(label));
        if (label)
            Setup(root, label, name);
        self->label = label;
    }
    fn_71011cdce8(self->label, true);
    fn_71011cdc30(self->label, true);
    fn_71011d0088(self->label, true);
    {
        UnkGuiLabel* label = self->label;
        CStrId font("digital_occhefty", true);
        CLabel_SetFont(label, font);
    }
    fn_71011ed018(self->label, 1);
    fn_71011ed084(self->label, 1);
    fn_71011ec424(self->label, CRntString::Empty());
    fn_71011d968c(g_unk_717271e8f8->menu, self->label);
    SetPriority(self->label, -0x7fffffff, 0);
    fn_71011cde64(self->label, &g_unk_7101aa9488, 1, 1);
    fn_71011cde44(self->label, 2);
    self->label->vf_0xa0();
    self->label->field_0x2f8 = 3;
    fn_71011cfa34(self->label, g_unk_7101aa9490.x);
    fn_71011cfab0(self->label, g_unk_7101aa9490.y);
    fn_71011cfb2c(self->label, g_unk_7101aa9490.z);
}

// Shows the time the run has gained, creating the label for it first.
static inline void UpdateLabel(UnkRush_ldc930c* self, f32 dt, bool running) {
    if (!self->label)
        CreateLabel(self);
    if (!self->label)
        return;
    // The time the run has gained fades in at a large size, stays, and fades out.
    if (self->added.seconds > 0) {
        UnkLabelColor_ldc930c color(g_unk_7101aa9490, 1.0f);
        if (self->added.delay < g_unk_7101aa94a4) {
            self->added.delay += dt;
            color.a = 0.0f;
        } else if (self->added.shown < g_unk_71727bca30) {
            if (self->added.shown < g_unk_7101aa94a8) {
                f32 t = self->added.shown / g_unk_7101aa94a8;
                color.a = t * t;
                SetScale(self->label, (1.0f - t) * (1.0f - t) * 2.0f + 1.0f);
            } else {
                SetScale(self->label, 1.0f);
                color.a = 1.0f;
            }
            self->added.shown += dt;
        } else if (self->added.fading < g_unk_7101aa94b0) {
            SetScale(self->label, 1.0f);
            self->added.fading += dt;
            if (self->added.fading > g_unk_7101aa94b0) {
                self->added = UnkAddedTime_ldc930c();
                color.a = 0.0f;
            } else {
                color.a = 1.0f - self->added.fading / g_unk_7101aa94b0;
            }
        }
        unk_gui::fn_71011cfc24(self->label, reinterpret_cast<const unk_gui::UnkColor&>(color), 1);

        s32 seconds = self->added.seconds;
        if (self->added.counted > 0.0f) {
            f32 part = self->added.counted / g_unk_7101aa94a0;
            f32 total = (f32)seconds;
            seconds = (s32)((1.0f - part) * total);
            if (seconds < 0)
                seconds = 0;
        }
        char text[32];
        sprintf(text, "+00:%02d", seconds);
        fn_71011cdce8(self->label, false);
        fn_71011cdc30(self->label, false);
        fn_71011ec424(self->label, CRntString(text));
        fn_71011cdce8(self->label, true);
        fn_71011cdc30(self->label, true);
    }
    fn_71011cdce8(self->label, running && self->survival && self->added.seconds > 0);
}

// Kills the player once a survival run's time is up, after a fade to white.
static inline void EndWhenTimeIsUp(UnkRush_ldc930c* self, UnkPlayer* player) {
    if (!player || !(self->time_left <= 0.0f))
        return;
    auto* life = reinterpret_cast<UnkPlayerPart_ldc930c*>(player->field_0x1c0);
    if (!life || life->state == 2 || self->ending)
        return;
    UnkGrabber_ldc930c* grabber = AIManager()->grabber;
    if (grabber && grabber->target)
        return;
    if (fn_7100da9254(reinterpret_cast<UnkManager_71726af468*>(AIManager())))
        return;
    if (!fn_7101053a0c(Effects()) && !fn_7101053a98(Effects()) && !Mode()->IsLeaving() && player->field_0x1d8 &&
        !fn_710087238c(static_cast<UnkInputComponent*>(player->field_0x1d8))) {
        Mode()->Leave();
        Fade(Effects(), 1.0f, 0.5f);
    } else if (fn_7101053a0c(Effects()) && !fn_7101053a98(Effects()) && player->field_0x1c0) {
        if (Mode()->IsLeaving())
            Mode()->Leave();
        reinterpret_cast<UnkPlayerPart_ldc930c*>(player->field_0x1c0)->Kill(false, false);
    }
}

void fn_7100dc930c(UnkRush_ldc930c* self, f32 dt) {
    if (!self->started || self->level < 1 || self->level > 12)
        return;

    if (self->volume >= 0.0f && !fn_7101053a0c(Effects()) &&
        !fn_7101053a1c(static_cast<UnkScreenFadeState_b48a3*>(Effects()), 0.07f)) {
        fn_710010806c(g_unk_7101d4d820, self->volume);
        self->volume = -1.0f;
    }
    fn_7100e8f9a0(static_cast<char*>(g_unk_7101d47310->field_0x2228), false, &g_unk_71727bdb88);

    if (self->skip_intro) {
        self->skip_intro = false;
        if (UnkCutscene_ldc930c* cutscene = CurrentCutscene()) {
            cutscene->flag_0x504 = true;
            cutscene->fade = 0.0f;
            fn_7101069138(cutscene->Player(), true);
            cutscene->flag_0x503 = true;
            cutscene->fade = 0.4f;
        }
    }

    u32 level = self->level;
    if (self->levels[level].Intro().data != &g_string_pool->empty && self->levels[level].intro_end >= 0.0f) {
        UnkCutscene_ldc930c* cutscene = CurrentCutscene();
        if (cutscene && cutscene->state != 6 && fn_71010694ec(cutscene->Player()) &&
            SameId(cutscene->name, self->levels[level].Intro()) &&
            cutscene->time >= self->levels[level].intro_end) {
            s32 take = fn_7101068c80(reinterpret_cast<UnkCutsceneObject_cs*>(cutscene), cutscene->take);
            if (self->levels[level].intro_take < 0 || self->levels[level].intro_take == take) {
                if (self->started && self->single)
                    cutscene->flag_0x503 = false;
                fn_7101069138(cutscene->Player(), true);
            }
        }
    }

    UnkPlayer* player = fn_7100dec788(g_unk_7101d47310);
    if (!Mode()->IsLeaving() && !fn_7100df2568(g_unk_7101d47310)) {
        bool ending = self->ending;
        if (level == 12) {
            if (player && !ending && player->field_0x220) {
                if ((fn_710117ae38(static_cast<UnkAnimationComponent*>(player->field_0x220), 0x4272fa845e69a189,
                                   false) &&
                     fn_7101177ea0(static_cast<UnkAnimationComponent*>(player->field_0x220), kCurrentTrack) >
                         27.0f) ||
                    (fn_710117ae38(static_cast<UnkAnimationComponent*>(player->field_0x220), 0xd5c4b35ace782264,
                                   false) &&
                     fn_7101177ea0(static_cast<UnkAnimationComponent*>(player->field_0x220), kCurrentTrack) >
                         32.0f)) {
                    self->ending = true;
                    if (self->IsLastLevel())
                        fn_7100df6cd0(g_unk_7101d47310, 0.3f, 1.0f);
                    FadeOut(self);
                }
            }
        } else if (!ending) {
            if ((level != 8 && level != 5) || self->flag_0xc78) {
                if (self->levels[level].end_action != -1) {
                    auto* boss = reinterpret_cast<UnkWeakTarget*>(
                        fn_7100dca218(reinterpret_cast<UnkSurvivalConfig_ca218*>(self)));
                    if (boss && (self->boss ? self->boss->target : nullptr) != boss) {
                        WeakHandle* handle = fn_7100d78378(boss);
                        AssignRef(&self->boss, handle);
                        if (handle && handle->target) {
                            if (UnkAnimationComponent* animation =
                                    reinterpret_cast<UnkBoss_ldc930c*>(handle->target)->animation) {
                                self->end_delay = 0.0f;
                                self->listener.Listen(animation);
                            }
                        }
                    }
                    if (self->end_delay > 0.0f) {
                        self->end_delay -= dt;
                        if (self->end_delay <= 0.0f)
                            EndLevel(self);
                    }
                }
            } else {
                bool busy = fn_7100475530(reinterpret_cast<UnkNodeSet695_b43a1*>(AIManager()->bosses));
                if (player && !busy) {
                    auto* ammo = reinterpret_cast<UnkPlayerPart_ldc930c*>(player->ammo);
                    if (ammo && ammo->state != 2 && AllBossesDead()) {
                        if (CLogicDroppedItemManager_CountActiveSlots(
                                static_cast<UnkDroppedSlots_b47a3*>(DroppedItems())) != 0)
                            CLogicDroppedItemManager_FlagActiveSlotsAboveLimit(
                                static_cast<UnkDroppedSlotsFlags_b47a3*>(DroppedItems()), 0.5f);
                        else
                            EndLevel(self);
                    }
                }
            }
        }
    }

    if (self->ending && fn_7101053a0c(Effects()) && !fn_7101053a98(Effects())) {
        fn_7100df6c78(g_unk_7101d47310, 1.0f, 0.0f);
        fn_7100dca36c(reinterpret_cast<UnkSurvivalConfiguration_b46a3*>(self), UnkNoArg());
        self->ending = false;
    }

    bool running = false;
    if (Mode() && CRntString_EqualsCString(&Mode()->name, "INGAME") && !Mode()->IsLeaving() && !CurrentCutscene()) {
        bool fading = fn_7101053a0c(Effects());
        if (player && !fading) {
            auto* ammo = reinterpret_cast<UnkPlayerPart_ldc930c*>(player->ammo);
            if (ammo && ammo->state != 2) {
                auto* boss = reinterpret_cast<UnkBoss_ldc930c*>(
                    fn_7100dca218(reinterpret_cast<UnkSurvivalConfig_ca218*>(self)));
                if (!boss || !boss->ai || boss->ai->IsFighting()) {
                    self->time += dt;
                    if (self->survival) {
                        self->time_left -= dt;
                        if (self->time_left <= 0.0f)
                            self->time_left = 0.0f;
                    }
                    running = true;
                }
            }
        }
    }

    if (self->survival)
        EndWhenTimeIsUp(self, player);

    if (!self->survival) {
        RemoveLabel(self);
        return;
    }
    UpdateLabel(self, dt, running);
}
