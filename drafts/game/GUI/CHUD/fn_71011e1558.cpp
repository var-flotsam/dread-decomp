// GUI::CHUD (unit 2751): the per-frame update. Works out whether the HUD is hidden (HUD tracks, boss
// fights, free camera, hyper beam), toggles it, updates the map/aeion widget tint, the animations and
// the energy-fill event. Names and layouts are placeholders.
#include <math.h>

#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CAbilityEnergyWave.h"
#include "game/CBossAIComponent.h"
#include "game/CGrabComponent.h"
#include "game/UnkAnimationComponent.h"
#include "game/UnkBufferStringPool.h"
#include "game/UnkCameraCtrl.h"
#include "game/UnkGameManager.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2747.h"
#include "game/UnkTU39.h"
#include "base/math/UnkOneVector3.h"
#include "base/tunable/CTunable.h"
#include "game/UnkTU2566.h"
#include "reflected/CCharClassHideHUDTrack.h"
#include "reflected/CCharClassShowHUDTrack.h"
#include "reflected/CFreeCameraCtrl.h"
#include "../../../../src/game_s7/UnkGuiS7.h"
#include "types.h"

struct UnkHudSelf_l1e1558;

struct UnkHudObj_l1e1558 {
    void** vtable;
    u8 pad_0x8[0x8];
    UnkGuiDisplayObject* target;  // 0x10
};

struct UnkHudAnim_l1e1558 {
    void** vtable;
    u8 pad_0x8[0x14];
    bool done;  // 0x1c
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18(f32 dt);
};

struct UnkHudVtable_l1e1558 {
    void* slots[0x3d];
    void (*SendEvent)(UnkHudSelf_l1e1558* self, const char* name, bool flag);  // 0x1e8
};

struct UnkHudSelf_l1e1558 {
    UnkHudVtable_l1e1558* vtable;
    u8 pad_0x8[0x1c8];
    UnkHudObj_l1e1558** energy;  // 0x1d0
    u8 pad_0x1d8[0x58];
    bool field_0x230;
    bool field_0x231;
    bool visible;       // 0x232
    u8 pad_0x233;
    bool target_visible;  // 0x234
    bool field_0x235;
    bool field_0x236;
    bool field_0x237;
    u8 pad_0x238[0x20];
    bool field_0x258;
    u8 pad_0x259[0x6f];
    UnkHudObj_l1e1558* counter;  // 0x2c8
    u8 pad_0x2d0[0x70];
    UnkHudAnim_l1e1558** anims;  // 0x340
    u32 anim_count;  // 0x348
    u8 pad_0x34c[0x154];
    s32 state;  // 0x4a0
    bool field_0x4a4;
};
static_assert(__builtin_offsetof(UnkHudSelf_l1e1558, anim_count) == 0x348, "layout");
static_assert(__builtin_offsetof(UnkHudSelf_l1e1558, state) == 0x4a0, "layout");

struct UnkHudPlayer_l1e1558 {
    u8 pad_0x0[0x1c0];
    struct UnkState {
        u8 pad_0x0[0x70];
        s32 mode;
    }* field_0x1c0;
    u8 pad_0x1c8[0x58];
    UnkAnimationComponent* animation;  // 0x220
};

struct UnkHudBossInst_l1e1558 {
    u8 pad_0x0[0x100];
    struct UnkNode {
        u8 pad_0x0[0x10];
        struct UnkComp {
            u8 pad_0x0[0x240];
            struct UnkAI {
                void** vtable;
                u8 pad_0x8[8];
                struct UnkBoss {
                    void** vtable;
                    u8 pad_0x8[0x504];
                    bool field_0x50c;
                }* inner;
            }* ai;
            u8 pad_0x248[0x18];
            void* field_0x260;
        }* field_0x10;
    }* field_0x100;
};

struct UnkHudRegistry_l1e1558 {
    u8 pad_0x0[8];
    u32 count;
    struct UnkEntry {
        void** vtable;
        u8 pad_0x8[8];
        struct UnkInner {
            u8 pad_0x0[0x30];
            void* field_0x30;
        }* field_0x10;
    }* entries[1];
};

struct UnkHudModeFlags_l1e1558 {
    u8 pad_0x0[0xb8];
    bool field_0xb8;
    u8 pad_0xb9[2];
    bool field_0xbb;
};

extern char* g_unk_71726b2398;
extern const f32 g_unk_7101cb6378[];

bool fn_71010e5cfc(void* camera);
void* fn_7100d7879c(void* p);
void fn_71011e1e50(UnkHudSelf_l1e1558* self, bool visible, u32 a, u32 b);
void fn_71011e2190(UnkHudSelf_l1e1558* self);
UnkHudAnim_l1e1558** fn_71011e1f5c(void* vec, u32 index);
void fn_71011cfdb8(UnkGuiDisplayObject* object, const f32* scale);
void fn_71011cc940(UnkGuiDisplayObject* object);
struct UnkHudEnergy_l1e1558 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual bool vf_0x20();
};
UnkHudEnergy_l1e1558* fn_71011ce24c(UnkHudObj_l1e1558* object);
void* AllocateObject(u64 size, u32 flags);
void fn_71011a664c(char* instance);
void* fn_710083cd30(void* component);
bool fn_710002fb70(void* timer);
bool fn_710113d83c(void* p);
void fn_71011d8fe4(void* self, f32 dt);
bool fn_7100decc5c(UnkGameManager* self);

struct UnkHudColor_l1e1558 {
    f32 r, g, b;
    u32 a;
};

static inline UnkGuiDisplayObject* Target(UnkHudObj_l1e1558* obj) {
    return obj ? obj->target : nullptr;
}

void fn_71011e1558(UnkHudSelf_l1e1558* self, f32 dt) {
    fn_71011d8fe4(self, dt);
    void* camera = fn_7100defcec(g_unk_7101d47310);
    UnkHudPlayer_l1e1558* player;
    bool shown;
    bool decided = false;

    if (self->field_0x235) {
        self->field_0x237 = true;
    } else if (camera && self->field_0x237) {
        self->field_0x237 = fn_71010e5cfc(camera);
    } else {
        self->field_0x237 = false;
    }
    player = reinterpret_cast<UnkHudPlayer_l1e1558*>(fn_7100dec788(g_unk_7101d47310));
    if (player && player->animation) {
        UnkAnimationComponent* anim = player->animation;
        if (fn_710117b348(anim, CCharClassShowHUDTrack::refl_GetClass())) {
            shown = true;
            decided = true;
        } else {
            UnkTrackQuery query = {CCharClassHideHUDTrack::refl_GetClass(), nullptr, -1.0f};
            if (fn_710117b08c(anim, &query) && reinterpret_cast<bool*>(query.result)[0x18]) {
                shown = false;
                decided = true;
            }
        }
    }
    if (!decided) {
        s32 state = self->state;
        if (state == 3 || state == 1) {
            shown = true;
        } else if (state != 0) {
            shown = false;
        } else {
            bool candidate;
            if (!self->field_0x236) {
                UnkHudPlayer_l1e1558* p = reinterpret_cast<UnkHudPlayer_l1e1558*>(fn_7100dec788(g_unk_7101d47310));
                if (p && p->field_0x1c0)
                    candidate = p->field_0x1c0->mode != 2;
                else
                    candidate = true;
            } else {
                candidate = false;
            }
            shown = candidate;
            if (candidate && self->state == 0 && !self->field_0x235 && camera && !self->field_0x237) {
                bool hidden_by_camera = !fn_71010e5cfc(camera);
                if (hidden_by_camera) {
                    UnkCameraCtrl* ctrl = fn_71010e2080(camera);
                    UnkCameraCtrl* free_camera = nullptr;
                    if (ctrl && fn_710009d50c(ctrl->vf_0x0(), CFreeCameraCtrl::refl_GetClass()))
                        free_camera = ctrl;
                    hidden_by_camera = free_camera == nullptr;
                } else {
                    hidden_by_camera = false;
                    if (!g_unk_71726b2398) {
                        g_unk_71726b2398 = static_cast<char*>(AllocateObject(0x108, 0x3f));
                        fn_71011a664c(g_unk_71726b2398);
                    }
                    UnkHudBossInst_l1e1558* boss = reinterpret_cast<UnkHudBossInst_l1e1558*>(g_unk_71726b2398);
                    if (boss->field_0x100 && boss->field_0x100->field_0x10 && boss->field_0x100->field_0x10->field_0x260 &&
                        fn_710113d83c(boss->field_0x100->field_0x10->field_0x260)) {
                        auto* comp = boss->field_0x100->field_0x10;
                        if (comp->ai && fn_710009d50c(reinterpret_cast<const base::reflection::CClass*>(
                                                           reinterpret_cast<void* (*)(void*)>(comp->ai->vtable[0])(comp->ai)),
                                                       fn_71003ab524()) &&
                            comp->ai->inner &&
                            fn_710009d50c(reinterpret_cast<const base::reflection::CClass*>(
                                              reinterpret_cast<void* (*)(void*)>(comp->ai->inner->vtable[0])(comp->ai->inner)),
                                          fn_71004186ec()))
                            hidden_by_camera = !comp->ai->inner->field_0x50c;
                    } else {
                        UnkHudRegistry_l1e1558* reg = reinterpret_cast<UnkHudRegistry_l1e1558*>(g_unk_71726af0a8);
                        for (u32 i = 0; i < reg->count; i++)
                            if (void* r = fn_7100d7879c(reg->entries[i]->field_0x10->field_0x30))
                                hidden_by_camera = fn_710113d83c(r);
                    }
                }
                if (UnkHudPlayer_l1e1558* p = reinterpret_cast<UnkHudPlayer_l1e1558*>(fn_7100dec788(g_unk_7101d47310))) {
                    (void)p;
                    if (void* gun = fn_710083cd30(*reinterpret_cast<void**>(reinterpret_cast<char*>(p) + 0x2a8)))
                        if (fn_710009d50c(reinterpret_cast<const base::reflection::CClass*>(
                                              reinterpret_cast<void* (*)(void*)>(*reinterpret_cast<void***>(gun))(gun)),
                                          fn_71008424e8()))
                            hidden_by_camera = !reinterpret_cast<bool*>(gun)[0x1901];
                }
                shown = hidden_by_camera;
            }
        }
    }

    if (self->visible != shown) {
        fn_71011e1e50(self, shown, 1, 1);
        if (self->field_0x4a4 || static_cast<u32>(self->state - 3) <= 1) {
            fn_71011cdc30(reinterpret_cast<UnkGuiDisplayObject*>(self), shown);
            self->field_0x4a4 = false;
        }
        self->visible = shown;
    }
    self->target_visible = shown;

    if (UnkHudObj_l1e1558* counter = self->counter) {
        if (counter->target) {
            char* base = *reinterpret_cast<char**>(reinterpret_cast<char*>(g_unk_7101d47310) + 0x2228);
            char* tint_timer = base + 0xd641c0;
            bool shown_now = false;
            bool dim = fn_710002fb70(base + 0xd63d90);
            bool want = !dim;
            if ((counter->target->field_0xb4 != 0) ^ want) {
                if (!dim)
                    fn_71011cdc30(reinterpret_cast<UnkGuiDisplayObject*>(self), true);
                fn_71011cdce8(Target(self->counter), want);
                shown_now = true;
            }
            u32 alpha = *reinterpret_cast<u32*>(tint_timer);
            const f32* src = tint_timer[6] ? reinterpret_cast<const f32*>(&g_vector3d_one)
                                           : reinterpret_cast<const f32*>(reinterpret_cast<char*>(&g_tunable_minimap_manager) + 0x84);
            UnkGuiDisplayObject* label = Target(self->counter);
            UnkHudColor_l1e1558 color;
            color.r = powf(src[0], 0.4545f);
            color.g = powf(src[1], 0.4545f);
            color.b = powf(src[2], 0.4545f);
            color.a = alpha;
            unk_gui::fn_71011cfc24(label, reinterpret_cast<const unk_gui::UnkColor&>(color), 1);
            char* sizes = fn_710002fb70(base + 0xd63e40) ? base + 0xd0 : base + 0x98;
            f32 size[2];
            size[0] = *reinterpret_cast<f32*>(sizes + 0x14) / (g_unk_7101cb6378[0] + 0.0f) * *reinterpret_cast<f32*>(sizes + 0x1c);
            size[1] = *reinterpret_cast<f32*>(sizes + 0x18) / (g_unk_7101cb6378[1] + 0.0f) * *reinterpret_cast<f32*>(sizes + 0x1c);
            fn_71011cfdb8(Target(self->counter), size);
            static const f32 inv_step = -1.0f / static_cast<f32>(fn_7100132fd0());
            f32 half_w = *reinterpret_cast<f32*>(sizes + 0xc) * 0.5f;
            f32 half_h = *reinterpret_cast<f32*>(sizes + 0x10) * 0.5f;
            (void)half_w;
            fn_71011cc940(Target(self->counter));
            fn_71011ccd20(Target(self->counter), half_h + inv_step);
            if (shown_now)
                self->counter->target->vf_0x88();
        }
    }

    if (!(self->field_0x230 && !shown)) {
        u32 count = self->anim_count;
        for (u32 i = 0; count && i < count; i++) {
            (*fn_71011e1f5c(&self->anims, i))->vf_0x18(dt);
        }
    }

    if (self->field_0x231) {
        if (fn_71011ce24c(*self->energy)->vf_0x20()) {
            self->vtable->SendEvent(self, "OnEnergyFill", false);
            self->field_0x231 = false;
        }
    }
    UnkHudModeFlags_l1e1558* flags = reinterpret_cast<UnkHudModeFlags_l1e1558*>(g_unk_71726bc570);
    if (flags->field_0xb8 && flags->field_0xbb && !fn_7100decc5c(g_unk_7101d47310))
        fn_71011e2190(self);
}
