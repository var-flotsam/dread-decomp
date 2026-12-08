// GUI::CMapMenuController's unit (1689): unless the menu is busy or hidden, picks the id at the
// centre of the world's map bounds (fn_7100b43414), then hands that id to fn_7100b43b30.
// Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "game/UnkGameManager.h"
#include "game/UnkMapMenuController.h"
#include "types.h"

using base::global::CStrId;

struct UnkMapWorld_lb3d508 {
    u8 pad_0x0[0xbc];
    f32 field_0xbc;
    u8 pad_0xc0[0xd63d30 - 0xc0];
    f32 bounds[4];  // min x, min y, max x, max y
};
static_assert(__builtin_offsetof(UnkMapWorld_lb3d508, bounds) == 0xd63d30, "");

struct UnkMapMenu_lb3d508 {
    u8 pad_0x0[0xb4];
    bool field_0xb4;
    u8 pad_0xb5[0x231 - 0xb5];
    bool field_0x231;
    u8 pad_0x232[6];
    UnkMapMenuHolder* field_0x238;
    u8 pad_0x240[0x4b5 - 0x240];
    bool field_0x4b5;
    u8 pad_0x4b6[0x8c0 - 0x4b6];
    u32 field_0x8c0;
};
static_assert(__builtin_offsetof(UnkMapMenu_lb3d508, field_0x8c0) == 0x8c0, "");

struct UnkMapPoint_lb3d508 {
    f32 x;
    f32 y;
    UnkMapPoint_lb3d508(f32 x_, f32 y_) : x(x_), y(y_) {}
};

void fn_7100b43414(UnkMapMenu_lb3d508* self, const UnkMapPoint_lb3d508* point, CStrId* id, u32* mode, f32 scale);
// The base handler takes a flag here, where src/game/GUI/CMapMenuController_3.cpp passes an argument pointer: the
// same symbol under a flag signature.
void fn_7100b43b30_flag(UnkMapMenuController* self, const CStrId* id, u32 flag) asm("_Z13fn_7100b43b30P20UnkMapMenuControllerPKN4base6global6CStrIdEPv");

inline bool IsHidden(const UnkMapMenu_lb3d508* self) {
    UnkMapMenuHolder* holder = self->field_0x238;
    return holder && holder->field_0x10 && holder->field_0x10->field_0xb4;
}

inline bool IsBusy(const UnkMapMenu_lb3d508* self) {
    return IsHidden(self) || self->field_0x231 || self->field_0x4b5 || self->field_0x8c0 != 0;
}

void fn_7100b3d508(UnkMapMenu_lb3d508* self) {
    UnkMapWorld_lb3d508* world = static_cast<UnkMapWorld_lb3d508*>(g_unk_7101d47310->field_0x2228);
    CStrId id;
    u32 mode = 0;
    bool busy = self->field_0xb4 || IsBusy(self);
    if (!busy) {
        const f32* b = world->bounds;
        UnkMapPoint_lb3d508 center((b[0] + b[2]) * 0.5f, (b[1] + b[3]) * 0.5f);
        fn_7100b43414(self, &center, &id, &mode, world->field_0xbc * 100.0f);
    }
    fn_7100b43b30_flag(reinterpret_cast<UnkMapMenuController*>(self), &id, mode);
}
