// GUI::CDisplayObject's y setter for mode 0 (layout in game/UnkGuiDisplayObject.h); its siblings for modes 1 to 3
// stay in src/game/GUI/CDisplayObject.cpp. Out of src/ since its verdict under rules 14 is no longer `behaves`
// (R2-17: it uses SetY, a template of its own file, so the small-body exception does not apply).
#include "base/math/CVector.h"
#include "base/math/UnkScaleTolerance.h"
#include "game/UnkGuiDisplayObject.h"
#include "types.h"

// The placement as the setter sees it: the two modes and the position, and the scale after them.
struct UnkGuiPlacement {
    u8 pad_0x0[0x78];
    u32 h_mode;  // 0x78
    u32 v_mode;  // 0x7c
    base::math::CVector2D position;  // 0x80
    u8 pad_0x88[0xc];
    f32 scale_x;  // 0x94
    f32 scale_y;  // 0x98
};

// Marks the object changed: a unit scale (within the tolerance) changes only the position (bit 0),
// any other also the size (bit 4); the first change runs vf_0xa0.
static inline void MarkPlaced(UnkGuiDisplayObject* self, const UnkGuiPlacement* p) {
    f32 sx = p->scale_x;
    f32 eps = g_unk_7101647774;
    u32 bits;
    if (sx - eps > 1.0f || sx + eps < 1.0f || p->scale_y - eps > 1.0f || eps + p->scale_y < 1.0f) {
        if (!self->field_0x184) {
            self->field_0x184 = true;
            self->vf_0xa0();
        }
        bits = 0x11;
    } else {
        bits = 1;
        if (!self->field_0x184) {
            self->field_0x184 = true;
            self->vf_0xa0();
        }
    }
    self->field_0x183 = true;
    self->field_0x144 |= bits;
}

// Sets the y coordinate and the mode it is measured by (x is kept as it is; the unchanged test compares it with
// itself, so a NaN there always counts as a change).
template <u32 Mode>
inline void SetY(f32 y, UnkGuiDisplayObject* self) {
    UnkGuiPlacement* p = reinterpret_cast<UnkGuiPlacement*>(self);
    if (p->v_mode == Mode && p->position.x - p->position.x == 0.0f && y - p->position.y == 0.0f)
        return;
    p->position.y = y;
    p->v_mode = Mode;
    MarkPlaced(self, p);
}

// NON_MATCHING(functional): Control flow differ from the original (the first-change call is laid out in other blocks); behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
void fn_71011cca3c(UnkGuiDisplayObject* self, f32 y) { SetY<0>(y, self); }
