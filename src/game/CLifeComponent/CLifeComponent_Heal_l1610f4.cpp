// CLifeComponent unit: when the owner is the player, shows the heal on the HUD and the reserve tank;
// then asks the life object to apply the amount.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/CReserveTankInfo.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2553.h"

struct UnkLifeTarget {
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
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual void vf_0xa0();
    virtual void vf_0xa8();
    virtual void vf_0xb0();
    virtual void vf_0xb8();
    virtual void vf_0xc0();
    virtual void vf_0xc8();
    virtual void vf_0xd0();
    virtual void vf_0xd8();
    virtual void vf_0xe0();
    virtual void vf_0xe8();
    virtual void vf_0xf0();
    virtual void vf_0xf8();
    virtual void vf_0x100();
    virtual void vf_0x108();
    virtual void vf_0x110();
    virtual void vf_0x118();
    virtual void vf_0x120();
    virtual void vf_0x128();
    virtual void vf_0x130();
    virtual void vf_0x138();
    virtual void vf_0x140();
    virtual void vf_0x148();
    virtual void vf_0x150();
    virtual void vf_0x158();
    virtual void vf_0x160();
    virtual void vf_0x168(f32 amount, bool flag);

    u8 pad_0x8[0x50 - 0x8];
    f32 current;
    f32 limit;
};

struct UnkLifeOwner {
    u8 pad_0x0[0x1b8];
    UnkLifeTarget* field_0x1b8;
};

struct UnkHud_33a8;
void fn_71011e33a8(UnkHud_33a8* hud, f32 amount);

void fn_71011610f4(UnkLifeOwner* self, f32 amount) {
    UnkLifeTarget* target = self->field_0x1b8;
    if (!target)
        return;
    UnkGameManager* mgr = g_unk_7101d47310;
    UnkPlayer* player = fn_7100dec788(mgr);
    if (player && player == reinterpret_cast<UnkPlayer*>(self)) {
        if (amount > 0.0f)
            fn_71011e33a8(reinterpret_cast<UnkHud_33a8*>(fn_7100deac84(mgr)->field_0x2d0), amount);
        auto* info = reinterpret_cast<UnkReserveTankInfo_b49a6*>(mgr->field_0x188);
        if (fn_7100f10960(info))
            fn_7100f10bf4(info);
    }
    if (target->current > 0.0f) {
        if (target->limit < target->current)
            target->vf_0x168(target->current + target->limit, true);
    }
}
