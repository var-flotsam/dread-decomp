// CSubAreaManager's unit (tools/tu_map.py unit 2577): finishes a change of sub-area. In state 3 it first shows
// the new sub-area, hands it to the camera and the environment and tells everyone; then it hides the previous
// one, restores the faded render items and runs the listeners.
// Inferred names, layouts and comments are unchecked unless marked.
#include "base/DeferredSet.h"
#include "base/global/CStrId.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/CActorComponent.h"
#include "game/CChozoCommanderAIComponent.h"
#include "game/CGrabComponent.h"
#include "game/UnkCameraCtrl.h"
#include "game/UnkGameManager.h"
#include "game/UnkMask.h"
#include "game/UnkRenderManager.h"
#include "game/UnkScenario.h"
#include "game/UnkScenarioSub.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2510.h"
#include "game/UnkTU2553.h"
#include "game/UnkTU2577.h"
#include "game/UnkTU2611.h"
#include "game/UnkTU2656.h"
#include "game/UnkTU2730.h"
#include "game/UnkTU39.h"
#include "types.h"

using base::global::CStrId;

using UnkBoolListeners_lee62bc = base::DeferredSet<base::DeferredCallback<bool>>;

struct UnkSubArea_lee62bc {
    CStrId field_0x0;
    u8 pad_0x8[0x48];
    CStrId field_0x50;
    u8 pad_0x58[0x120];
    u32 field_0x178;  // the layers shown (nine bits)
    u8 pad_0x17c[0x5];
    bool field_0x181;
};
static_assert(__builtin_offsetof(UnkSubArea_lee62bc, field_0x181) == 0x181, "layout");

struct UnkRenderItems_lee62bc {
    void** data;
    u32 count;

    void** begin() { return data; }
    void** end() { return data + count; }
};

struct UnkSubAreaMgr_lee62bc {
    u8 pad_0x0[0x8];
    UnkBoolListeners_lee62bc field_0x8;
    UnkBoolListeners_lee62bc field_0x88;
    u32 field_0x108;
    u32 field_0x10c;
    u32 field_0x110;
    u8 pad_0x114[0x2dc];
    UnkSubArea_lee62bc* field_0x3f0;  // the current sub-area
    UnkSubArea_lee62bc* field_0x3f8;  // the previous one
    u8 pad_0x400[0x538];
    UnkRenderItems_lee62bc field_0x938;  // fading in
    u8 pad_0x948[0x18];
    UnkRenderItems_lee62bc field_0x960;  // fading out
    u8 pad_0x970[0x18];
    f32 field_0x988;
    u8 pad_0x98c[0x154];
    bool field_0xae0;

    bool HasStateListeners() const { return field_0x8.items.count != 0; }
    bool HasEndListeners() const { return field_0x88.items.count != 0; }
};
static_assert(__builtin_offsetof(UnkSubAreaMgr_lee62bc, field_0x3f0) == 0x3f0, "layout");
static_assert(__builtin_offsetof(UnkSubAreaMgr_lee62bc, field_0x938) == 0x938, "layout");
static_assert(__builtin_offsetof(UnkSubAreaMgr_lee62bc, field_0x988) == 0x988, "layout");
static_assert(__builtin_offsetof(UnkSubAreaMgr_lee62bc, field_0xae0) == 0xae0, "layout");

struct UnkCameraHolder_lee62bc {
    u8 pad_0x0[0x258];
    f32 field_0x258;
    u8 pad_0x25c[0xc];
    f32 field_0x268;
    f32 field_0x26c;
};

struct UnkPlayerPart_lee62bc {
    u8 pad_0x0[0x70];
    s32 field_0x70;
};
struct UnkPlayer_lee62bc {
    u8 pad_0x0[0x1b8];
    UnkPlayerPart_lee62bc* field_0x1b8;
    u8 pad_0x1c0[0xa0];
    void* field_0x260;
};

struct UnkUiManager_lee62bc {
    u8 pad_0x0[0xb14];
    bool field_0xb14;
};

struct UnkBitMaskHolder_b47a3;
struct UnkCommanderAI_l450950;
void fn_7100faced0(UnkBitMaskHolder_b47a3* self, u32 bit, bool set);
void fn_7100219560(UnkRenderManager* self, void* item, f32 value, bool flag);
void fn_7100eea25c(char* p0);

static inline const CStrId& FirstId(const UnkSubArea_lee62bc* area) { return area ? area->field_0x0 : CStrId::Empty(); }
static inline const CStrId& SecondId(const UnkSubArea_lee62bc* area) { return area ? area->field_0x50 : CStrId::Empty(); }

static inline UnkUiManager_lee62bc* Ui() { return static_cast<UnkUiManager_lee62bc*>(g_unk_7101d47330); }

static inline bool IsUiFree() {
    bool free = true;
    if (fn_7101196fd8(g_unk_7101d47330) || Ui()->field_0xb14)
        free = false;
    return free;
}

static inline UnkPlayer_lee62bc* Player() {
    return reinterpret_cast<UnkPlayer_lee62bc*>(fn_7100dec788(g_unk_7101d47310));
}

// The camera controller's slot 9: goes to its place over `time`.
static inline void Place(UnkCameraCtrl* camera, f32 time, bool flag) {
    reinterpret_cast<void (*)(UnkCameraCtrl*, f32, bool)>(camera->vtable[9])(camera, time, flag);
}

static inline bool IsAnimated(UnkCameraCtrl* camera) {
    return fn_710009d50c(camera->vf_0x0(), fn_71010e7f90());
}

void fn_7100ee62bc(CSubAreaManager* manager, UnkSubArea* keep) {
    UnkSubAreaMgr_lee62bc* self = reinterpret_cast<UnkSubAreaMgr_lee62bc*>(manager);
    if (self->field_0x108 == 3) {
        fn_7100fac120(reinterpret_cast<UnkSubArea*>(self->field_0x3f0), UnkMaskOf<UnkSubAreaMaskTag>::All(), true, false,
                      self->field_0x3f8, false);
        UnkGameManager* gm = g_unk_7101d47310;
        SubArea_ApplyCameraSettings(UnkSubAreaTag(), reinterpret_cast<UnkSubArea*>(self->field_0x3f0), true);
        if (void* cameras = fn_7100defcec(g_unk_7101d47310)) {
            UnkCameraHolder_lee62bc* holder = static_cast<UnkCameraHolder_lee62bc*>(cameras);
            if (self->field_0x3f0->field_0x181) {
                holder->field_0x268 = holder->field_0x258;
                holder->field_0x26c = -1.0f;
            }
            fn_710024fa0c(static_cast<UnkStruct_710024fa0c*>(cameras), true);
            if (UnkCameraCtrl* camera = fn_71010e2080(cameras)) {
                bool drop = IsUiFree();
                UnkPlayer_lee62bc* player = Player();
                if (player && drop && player->field_0x260)
                    drop &= !fn_710113d83c(player->field_0x260);
                if (drop && IsAnimated(camera)) {
                    fn_7100450950(static_cast<UnkCommanderAI_l450950*>(cameras));
                    if (UnkCameraCtrl* next = fn_71010e2080(cameras))
                        Place(next, 0.0f, true);
                } else {
                    Place(camera, 0.0f, true);
                }
            }
        }
        SubArea_ApplyEnvironmentSettings(UnkSubAreaTag(), reinterpret_cast<UnkSubArea*>(self->field_0x3f0), false, true,
                                         UnkMask(0x1c0));
        fn_7100eeaa48(manager, FirstId(self->field_0x3f8), SecondId(self->field_0x3f8), FirstId(self->field_0x3f0),
                      SecondId(self->field_0x3f0), true);
        bool fade = true;
        if (UnkPlayer_lee62bc* player = Player())
            fade = player->field_0x1b8 ? player->field_0x1b8->field_0x70 != 2 : true;
        fade &= !Ui()->field_0xb14;
        fade &= self->field_0xae0;
        if (fade) {
            base::math::CVector3D black;
            black.x = 0.0f;
            black.y = 0.0f;
            black.z = 0.0f;
            fn_7101053c14(gm->field_0x1040, 0.033f, 0.2f, &black, 1.0f);
        }
        self->field_0x108 = 1;
        fn_7100eea25c(reinterpret_cast<char*>(manager));
    }
    if (self->field_0x3f8 && self->field_0x3f8 != reinterpret_cast<UnkSubArea_lee62bc*>(keep)) {
        if (self->field_0x3f0->field_0x181) {
            for (u32 bit = 0; bit < 9; ++bit) {
                if (self->field_0x3f8->field_0x178 & (1u << bit))
                    fn_7100faced0(reinterpret_cast<UnkBitMaskHolder_b47a3*>(self->field_0x3f8), bit, false);
            }
        }
        fn_7100fac120(reinterpret_cast<UnkSubArea*>(self->field_0x3f8), UnkMaskOf<UnkSubAreaMaskTag>::All(), false, false,
                      self->field_0x3f0, false);
    }
    UnkScenarioSub* sub = reinterpret_cast<UnkScenario*>(g_unk_7101d47310->field_0x608)->field_0x820;
    sub->field_0x58 = true;
    fn_7100d59dd8(sub);
    self->field_0x988 = 0.0f;
    for (void** it = self->field_0x960.begin(); it != self->field_0x960.end(); ++it)
        fn_7100219560(g_unk_7101d47300, *it, 0.0f, false);
    for (void** it = self->field_0x938.begin(); it != self->field_0x938.end(); ++it)
        fn_7100219560(g_unk_7101d47300, *it, 1.0f, false);
    if (self->HasStateListeners()) {
        bool value = fn_7100eea7b0(self);
        fn_71000303c0(&self->field_0x8, &value);
    }
    if (self->HasEndListeners()) {
        bool value = true;
        fn_71000303c0(&self->field_0x88, &value);
    }
    self->field_0x960.count = 0;
    self->field_0x938.count = 0;
    self->field_0x110 = 0;
}
