// CSubAreaManager's unit (tools/tu_map.py unit 2577): fn_7100ee5dcc completes a change of sub-area behind the
// fade: it hides the previous sub-area, releases and applies what the change asked for, shows the new one with its
// render items, music, environment and camera, runs the listeners, tells everyone and fades back in.
// Inferred names, layouts and comments are unchecked unless marked.
#include "base/DeferredSet.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "game/CActorComponent.h"
#include "game/CBossAIComponent.h"
#include "game/UnkCameraCtrl.h"
#include "game/UnkGameManager.h"
#include "game/UnkIdSet.h"
#include "game/UnkMask.h"
#include "game/UnkRenderManager.h"
#include "game/UnkScenario.h"
#include "game/UnkScenarioSub.h"
#include "game/UnkSubArea.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU2611.h"
#include "game/UnkTU2656.h"
#include "game/UnkTU39.h"
#include "game/sound/CMusicManager.h"
#include "game/sound/CMusicManager/CTunableMusicManager.h"
#include "types.h"

using base::global::CStrId;

using UnkBoolListeners_lee5dcc = base::DeferredSet<base::DeferredCallback<bool>>;

// The setup asked for with the change, by its id.
struct UnkSetupEntry_lee5dcc {
    u8 pad_0x0[0x18];
    CStrId id;  // 0x18
};

struct UnkRenderItems_lee5dcc {
    void** data;
    u32 count;

    void** begin() { return data; }
    void** end() { return data + count; }
};

struct UnkSubAreaMgr_lee5dcc {
    u8 pad_0x0[0x8];
    UnkBoolListeners_lee5dcc field_0x8;
    UnkBoolListeners_lee5dcc field_0x88;
    u32 field_0x108;
    u32 field_0x10c;
    u32 field_0x110;
    u8 pad_0x114[0x44];
    UnkIdSet field_0x158;
    u8 pad_0x248[0x1a8];
    UnkSubArea* field_0x3f0;  // the current sub-area
    UnkSubArea* field_0x3f8;  // the previous one
    UnkSetupEntry_lee5dcc* field_0x400;
    bool field_0x408;
    bool field_0x409;
    u8 pad_0x40a[0x52e];
    UnkRenderItems_lee5dcc field_0x938;  // fading in
    u8 pad_0x948[0x198];
    bool field_0xae0;

    bool HasStateListeners() const { return field_0x8.items.count != 0; }
    bool HasEndListeners() const { return field_0x88.items.count != 0; }
};
static_assert(__builtin_offsetof(UnkSubAreaMgr_lee5dcc, field_0x158) == 0x158, "layout");
static_assert(__builtin_offsetof(UnkSubAreaMgr_lee5dcc, field_0x3f0) == 0x3f0, "layout");
static_assert(__builtin_offsetof(UnkSubAreaMgr_lee5dcc, field_0x938) == 0x938, "layout");
static_assert(__builtin_offsetof(UnkSubAreaMgr_lee5dcc, field_0xae0) == 0xae0, "layout");

struct UnkCameraHolder_lee5dcc {
    u8 pad_0x0[0x258];
    f32 field_0x258;
    u8 pad_0x25c[0xc];
    f32 field_0x268;
    f32 field_0x26c;
};

struct UnkPlayerPart_lee5dcc {
    u8 pad_0x0[0x6c];
    bool field_0x6c;
    s32 field_0x70;
};
struct UnkPlayer_lee5dcc {
    u8 pad_0x0[0x1c0];
    UnkPlayerPart_lee5dcc* field_0x1c0;
};

struct UnkUiManager_lee5dcc {
    u8 pad_0x0[0xb14];
    bool field_0xb14;
};

struct UnkSubareaIdLists;
struct UnkSubareaRenderOut;
struct UnkSubareaRenderOwner;
struct UnkSubareaRenderSetup;
bool fn_7100fad994(UnkSubareaIdLists* self, const CStrId* id);
void fn_7100facb08(UnkSubareaRenderOwner* self, s32 kind, UnkSubareaRenderSetup* setup, bool flag,
                   UnkSubareaRenderOut* out);
void fn_7100219560(UnkRenderManager* self, void* item, f32 value, bool flag);
void fn_7100ee8ea4(CSubAreaManager* self, UnkIdSet* set);
void fn_7100eea25c(char* p0);

static inline const CStrId& FirstId(const UnkSubArea* area) { return area ? area->field_0x0 : CStrId::Empty(); }
static inline const CStrId& SecondId(const UnkSubArea* area) { return area ? area->field_0x50 : CStrId::Empty(); }

static inline UnkMusicManager* MusicManager() {
    UnkMgr_0xf18* manager = g_unk_71726bc560;
    if (!manager) {
        manager = static_cast<UnkMgr_0xf18*>(AllocateObject(0xf18, 0x3f));
        fn_7100fd3804(manager);
        g_unk_71726bc560 = manager;
    }
    return reinterpret_cast<UnkMusicManager*>(manager);
}

// The camera controller's slot 9: goes to its place over `time`.
static inline void Place(UnkCameraCtrl* camera, f32 time, bool flag) {
    reinterpret_cast<void (*)(UnkCameraCtrl*, f32, bool)>(camera->vtable[9])(camera, time, flag);
}

void fn_7100ee5dcc(CSubAreaManager* manager) {
    UnkSubAreaMgr_lee5dcc* self = reinterpret_cast<UnkSubAreaMgr_lee5dcc*>(manager);
    const UnkSubArea* previous = self->field_0x3f8;
    const UnkSubArea* current = self->field_0x3f0;
    const CStrId& previous_a = FirstId(previous);
    const CStrId& previous_b = SecondId(previous);
    const CStrId& current_a = FirstId(current);
    const CStrId& current_b = SecondId(current);
    UnkGameManager* gm = g_unk_7101d47310;
    UnkPlayer_lee5dcc* player = reinterpret_cast<UnkPlayer_lee5dcc*>(fn_7100dec788(gm));
    UnkPlayerPart_lee5dcc* part = player ? player->field_0x1c0 : nullptr;
    if (part)
        part->field_0x6c = false;
    fn_7100eea25c(reinterpret_cast<char*>(manager));

    UnkScenarioSub* sub = reinterpret_cast<UnkScenario*>(g_unk_7101d47310->field_0x608)->field_0x820;
    sub->field_0x58 = false;
    fn_7100fac120(self->field_0x3f8, UnkMaskOf<UnkSubAreaMaskTag>::All(), false, true, nullptr, false);
    if (!self->field_0x158.IsEmpty())
        fn_7100ee8ea4(manager, &self->field_0x158);
    if (self->field_0x400) {
        if (fn_7100fad994(reinterpret_cast<UnkSubareaIdLists*>(self->field_0x3f0), &self->field_0x400->id))
            fn_7100eea334(self, &self->field_0x400->id, self->field_0x408, self->field_0x409);
        else
            fn_7100eea3fc(self, &self->field_0x400->id, self->field_0x408, self->field_0x409);
        self->field_0x400 = nullptr;
    }
    fn_7100fac120(self->field_0x3f0, UnkMaskOf<UnkSubAreaMaskTag>::All(), true, true, nullptr, false);
    sub->field_0x58 = true;
    fn_7100d59dd8(sub);

    fn_7100facb08(reinterpret_cast<UnkSubareaRenderOwner*>(self->field_0x3f0), 1,
                  reinterpret_cast<UnkSubareaRenderSetup*>(self->field_0x3f8), true,
                  reinterpret_cast<UnkSubareaRenderOut*>(&self->field_0x938));
    for (void** it = self->field_0x938.begin(); it != self->field_0x938.end(); ++it)
        fn_7100219560(g_unk_7101d47300, *it, 1.0f, false);
    self->field_0x938.count = 0;
    fn_7100fd63b0(MusicManager(), 0, false);
    fn_7100fd63b0(MusicManager(), 1, false);
    SubArea_ApplyEnvironmentSettings(UnkSubAreaTag(), self->field_0x3f0, false, true, UnkMask(0x1c0));
    SubArea_ApplyCameraSettings(UnkSubAreaTag(), self->field_0x3f0, true);

    if (self->HasStateListeners()) {
        bool value = fn_7100eea7b0(self);
        fn_71000303c0(&self->field_0x8, &value);
    }
    if (self->HasEndListeners()) {
        bool value = true;
        fn_71000303c0(&self->field_0x88, &value);
    }
    if (void* cameras = fn_7100defcec(g_unk_7101d47310)) {
        UnkCameraHolder_lee5dcc* holder = static_cast<UnkCameraHolder_lee5dcc*>(cameras);
        holder->field_0x268 = holder->field_0x258;
        holder->field_0x26c = -1.0f;
        fn_710024fa0c(static_cast<UnkStruct_710024fa0c*>(cameras), true);
        if (UnkCameraCtrl* camera = fn_71010e2080(cameras))
            Place(camera, 0.0f, true);
    }
    fn_7100eeaa48(manager, previous_a, previous_b, current_a, current_b, true);

    bool fade = part ? part->field_0x70 != 2 : true;
    fade &= !static_cast<UnkUiManager_lee5dcc*>(g_unk_7101d47330)->field_0xb14;
    fade &= self->field_0xae0;
    if (fade) {
        base::math::CVector3D black;
        black.x = 0.0f;
        black.y = 0.0f;
        black.z = 0.0f;
        fn_7101053c14(gm->field_0x1040, 0.016f, 0.2f, &black, 1.0f);
    }
    self->field_0x108 = 1;
    self->field_0x110 = 0;
}
