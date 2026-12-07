// CLifeComponent unit: when the owner is the player, shows the heal on the HUD and the reserve tank;
// then asks the life object to apply the amount. Names and layouts are placeholders.
#include "game/CReserveTankInfo.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"

struct UnkLifeTarget;

struct UnkLifeTargetVtable {
    void* pad_0x0[0x168 / 8];
    void (*vf_0x168)(UnkLifeTarget* self, f32 amount, bool flag);
};

struct UnkLifeTarget {
    const UnkLifeTargetVtable* vtable;
};

struct UnkLifeTargetData {
    u8 pad_0x0[0x50];
    f32 current;
    f32 limit;
};

struct UnkLifeOwner {
    u8 pad_0x0[0x1b8];
    UnkLifeTarget* field_0x1b8;
};

void fn_71011e33a8(f32 amount, UnkIngameMenuHud* hud);
void fn_7100f10bf4(UnkReserveTankInfo_b49a6* self);

void fn_71011610f4(UnkLifeOwner* self, f32 amount) {
    UnkLifeTarget* target = self->field_0x1b8;
    if (!target)
        return;
    UnkGameManager* mgr = g_unk_7101d47310;
    UnkPlayer* player = fn_7100dec788(mgr);
    if (player && player == reinterpret_cast<UnkPlayer*>(self)) {
        if (amount > 0.0f)
            fn_71011e33a8(amount, fn_7100deac84(mgr)->field_0x2d0);
        auto* info = reinterpret_cast<UnkReserveTankInfo_b49a6*>(reinterpret_cast<u8*>(mgr) + 0x188);
        if (fn_7100f10960(info))
            fn_7100f10bf4(info);
    }
    auto* data = reinterpret_cast<UnkLifeTargetData*>(target);
    if (data->current > 0.0f) {
        if (data->limit < data->current)
            target->vtable->vf_0x168(target, data->current + data->limit, true);
    }
}
