// Dropped-item manager (unit 2562): registers the billboard requests, sets up two billboard entries and every
// drop kind, then gives the eight drops their attraction distances and lifetimes.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkNoArg.h"
#include "base/color/CColor4F.h"
#include "base/global/CStrId.h"
#include "game/CDizzeanSwarmControllerComponent.h"
#include "game/CLogicDroppedItemManager/CTunableDroppableBillboard.h"
#include "game/UnkDroppableTunable.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2560.h"
#include "game/UnkTU2561.h"
#include "game/UnkTU2562.h"
#include "types.h"

using base::color::CColor4F;
using base::global::CStrId;

struct UnkDroppedItems_e2813c;
struct UnkDroppedItems_e28594;
struct UnkBillboardManager_e289ec;
struct UnkBillboardManager_e28f80;
struct UnkDroppedItems_e29514;
struct UnkDroppedItems_e29aa4;
struct UnkBillboardManager_e2a034;
struct UnkBillboardManager_e2a734;
struct UnkDropManager_e21b8c;

void fn_7100e22744();
void fn_7100e22a74();
void fn_7100e2308c();
void fn_7100e237f4();
void fn_7100e23fa8();
void fn_7100e24780();
void fn_7100e2813c(UnkDroppedItems_e2813c* self);
void fn_7100e28594(UnkDroppedItems_e28594* self);
void fn_7100e289ec(UnkBillboardManager_e289ec* self);
void fn_7100e28f80(UnkBillboardManager_e28f80* self);
void fn_7100e29514(UnkDroppedItems_e29514* self);
void fn_7100e29aa4(UnkDroppedItems_e29aa4* self);
void fn_7100e2a034(UnkBillboardManager_e2a034* self);
void fn_7100e2a734(UnkBillboardManager_e2a734* self);
void fn_7100e21b8c(UnkDropManager_e21b8c* self);
char* fn_71001b70b4(char* p0, char* p1);

__attribute__((visibility("hidden"))) extern CStrId g_unk_71727c1378;
__attribute__((visibility("hidden"))) extern CStrId g_unk_71727c1388[6];

struct UnkBillboardModel_e222a0 {
    u8 pad_0x0[0x370];
    bool field_0x370;
};

struct UnkBillboardInner_e222a0 {
    u8 pad_0x0[0x113];
    bool field_0x113;
    u8 pad_0x114[0x128 - 0x114];
    UnkBillboardModel_e222a0* model;  // 0x128
};

struct UnkBillboardEntry_e222a0 {
    u8 pad_0x0[0x10];
    UnkBillboardInner_e222a0* inner;  // 0x10
};

struct UnkBillboardDrop_e222a0 {
    u8 pad_0x0[0x48c];
    f32 sqrAttractionDistance;  // 0x48c
    f32 maxTimeAlive;           // 0x490
    f32 timeToStartBlinking;    // 0x494
    u32 isMiniX;                // 0x498
};

struct UnkDropManager_e222a0 {
    u8 pad_0x0[0x7808];
    u32 field_0x7808;
    u32 field_0x780c;
    u32 field_0x7810;
    u32 field_0x7814;
    u32 field_0x7818;
    u8 pad_0x781c[0x7848 - 0x781c];
    UnkBillboardDrop_e222a0* drops[8];  // 0x7848
    u8 pad_0x7888[0xa01c - 0x7888];
    u32 field_0xa01c;
};

static inline void* Billboards() {
    void* p = g_unk_71726da048;
    if (p == nullptr) {
        p = AllocateObject(0xe0, 0x3f);
        fn_7100e1bca4(p);
        g_unk_71726da048 = p;
    }
    return p;
}

static inline UnkBillboardEntry_e222a0* FindEntry(const u32& id) {
    return reinterpret_cast<UnkBillboardEntry_e222a0*>(fn_7100e1caf0(Billboards(), id));
}

static inline void Show(UnkBillboardEntry_e222a0* entry) {
    UnkBillboardInner_e222a0* inner = entry->inner;
    inner->model->field_0x370 = false;
    inner->field_0x113 = true;
}

static inline void SetColor(UnkBillboardInner_e222a0* inner, CColor4F color) {
    fn_71001b70b4(reinterpret_cast<char*>(inner->model), reinterpret_cast<char*>(&color));
}

static inline UnkDropTarget_ovb0208* Target(int i) {
    return reinterpret_cast<UnkDropTarget_ovb0208*>(&g_unk_71727c1388[i]);
}

void fn_7100e222a0(UnkDropManager_e222a0* self) {
    self->field_0xa01c = 0;
    self->field_0x7814 = fn_7100e225e4(UnkNoArg(), 0x180, Target(0), 3, 3, 1);
    self->field_0x7818 = fn_7100e225e4(UnkNoArg(), 0x80, Target(3), 1, 2, 0);
    self->field_0x7808 = fn_7100e225e4(UnkNoArg(), 0x80, Target(2), 1, 2, 0);
    self->field_0x780c = fn_7100e225e4(UnkNoArg(), 0x80, Target(4), 0x10, 8, 0);
    self->field_0x7810 = fn_7100e225e4(UnkNoArg(), 0x80, Target(5), 8, 8, 0);

    {
        UnkBillboardEntry_e222a0* entry = FindEntry(self->field_0x7814);
        Show(entry);
        SetColor(entry->inner, CColor4F(0.4f, 0.4f, 0.4f, 1.0f));
    }
    Show(FindEntry(self->field_0x7808));

    fn_7100e22744();
    fn_7100e22a74();
    fn_7100e2308c();
    fn_7100e237f4();
    fn_7100e23fa8();
    fn_7100e24780();
    fn_7100e2c124(0.5f, UnkNoArg(), reinterpret_cast<UnkDropTarget_ovb0208*>(&g_unk_71727c1078), &g_unk_71727c1378,
                  0x10, 0x10, 9, 0, 1, false);
    fn_7100e2813c(reinterpret_cast<UnkDroppedItems_e2813c*>(self));
    fn_7100e28594(reinterpret_cast<UnkDroppedItems_e28594*>(self));
    fn_7100e289ec(reinterpret_cast<UnkBillboardManager_e289ec*>(self));
    fn_7100e28f80(reinterpret_cast<UnkBillboardManager_e28f80*>(self));
    fn_7100e29514(reinterpret_cast<UnkDroppedItems_e29514*>(self));
    fn_7100e29aa4(reinterpret_cast<UnkDroppedItems_e29aa4*>(self));
    fn_7100e2a034(reinterpret_cast<UnkBillboardManager_e2a034*>(self));
    fn_7100e2a734(reinterpret_cast<UnkBillboardManager_e2a734*>(self));

    const UnkDroppableTunable& tunable = g_tunable_droppable_billboard;
    const f32 distance = tunable.fDefaultAttractionDistanceCm * tunable.fDefaultAttractionDistanceCm;
    for (int i = 0; i < 6; i++)
        self->drops[i]->sqrAttractionDistance = distance;
    const f32 miniXDistance = tunable.fMiniXAttractionDistanceCm * tunable.fMiniXAttractionDistanceCm;
    for (int i = 6; i < 8; i++)
        self->drops[i]->sqrAttractionDistance = miniXDistance;

    const f32 maxTimeAlive = tunable.fMaxTimeAlive;
    const f32 timeToStartBlinking = tunable.fTimeToStartBlinking;
    for (int i = 0; i < 6; i++) {
        self->drops[i]->maxTimeAlive = maxTimeAlive;
        self->drops[i]->timeToStartBlinking = timeToStartBlinking;
    }
    const f32 miniXMaxTimeAlive = tunable.fMiniXMaxTimeAlive;
    const f32 miniXTimeToStartBlinking = tunable.fMiniXTimeToStartBlinking;
    for (int i = 6; i < 8; i++) {
        self->drops[i]->maxTimeAlive = miniXMaxTimeAlive;
        self->drops[i]->timeToStartBlinking = miniXTimeToStartBlinking;
    }

    for (int i = 0; i < 6; i++)
        self->drops[i]->isMiniX = 0;
    for (int i = 6; i < 8; i++)
        self->drops[i]->isMiniX = 1;

    fn_7100e21b8c(reinterpret_cast<UnkDropManager_e21b8c*>(self));
}
