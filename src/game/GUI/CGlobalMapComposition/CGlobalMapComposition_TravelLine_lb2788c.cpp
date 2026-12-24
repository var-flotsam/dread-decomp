// GUI::CGlobalMapComposition's traveling line: drops the old line, makes a new "_TravelingLine_" sprite
// (a white arrow, gamma-corrected colour), places it between two points, turns and sizes it, and starts the
// timed curve whose value it gives the sprite (fn_71011f9254). Names and layouts are placeholders.
#include <math.h>

#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/tunable/CTunable.h"
#include "game/GUI/CSprite.h"
#include "game/UnkGuiDisplayObject.h"
#include "game/UnkGuiRoot.h"
#include "game/UnkGuiSprite.h"
#include "game/UnkTU0.h"
#include "game/UnkTU2567.h"
#include "game/UnkTU2744.h"
#include "game/UnkTU2747.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;

namespace unk_gui {
struct UnkColor;
void fn_71011cfc24(UnkGuiObj* object, const UnkColor& color, u32 value);
}  // namespace unk_gui

// Same layout as unk_gui::UnkColor (four floats).
struct UnkTravelColor_lb2788c {
    f32 r, g, b, a;
};

struct UnkTravelPair_lb2788c {
    u32 first;
    u32 second;
};

void fn_71011f92b4(UnkGuiDisplayObject* self, const base::math::CVector2D* value);
void fn_71011f9314(UnkGuiDisplayObject* self, bool value);
void fn_71011f9254(UnkGuiDisplayObject* self, const UnkTravelPair_lb2788c& value);
void fn_71011cf9e0(UnkGuiDisplayObject* self, f32 angle);

// The line sprite, as the add step sees it.
struct UnkTravelLineView_lb2788c {
    u8 pad_0x0[0x130];
    CStrId name;
    u8 pad_0x138[0x4c];
    bool field_0x184;
    u8 pad_0x185[2];
    bool field_0x187;
    bool field_0x188;
};

struct UnkTravelLine_lb2788c : UnkGuiDisplayObject {
    u8 pad_0x198[0x1c0 - 0x198];
    u32 field_0x1c0;
};

// The parameters of a timed curve (unk_static_init::UnkTimedCurveParams).
struct UnkTravelParams_lb2788c {
    base::math::CVector3D range;  // the off value, the on value and the duration
    u8 pad_0xc[4];
    u8 field_0x10[0x30];  // the modifier letters, a CRntString
    u8 pad_0x40[0x38];
    u32 repeat_mode;  // 0x78
    u8 pad_0x7c[4];

    CRntString* Str() { return reinterpret_cast<CRntString*>(field_0x10); }
    const CRntString* Str() const { return reinterpret_cast<const CRntString*>(field_0x10); }

    bool operator!=(const UnkTravelParams_lb2788c& other) const {
        return range.y != other.range.y || CRntString_KeysDiffer(Str(), other.Str());
    }
    UnkTravelParams_lb2788c& operator=(const UnkTravelParams_lb2788c& other) {
        range = other.range;
        CRntString_Assign(Str(), other.Str());
        repeat_mode = other.repeat_mode;
        return *this;
    }
};
static_assert(sizeof(UnkTravelParams_lb2788c) == 0x80, "layout");

namespace unk_static_init {
struct UnkTimedCurveParams;
}
using unk_static_init::UnkTimedCurveParams;
extern UnkTimedCurveParams g_unk_7172762b18;  // the line's: 0 to -4 in 3 seconds, again and again

// The composition's timed curve for the line (as fn_7100eb7358 drives it), with its parameters.
struct UnkTravelCurve_lb2788c {
    u8 pad_0x0[0x50];
    UnkTravelParams_lb2788c params;  // 0x50
    u32 value;  // 0xd0: the curve's value, an f32 copied as a word
    u8 pad_0xd4;
    bool on;  // 0xd5

    void SetParams(const UnkTravelParams_lb2788c& p) {
        (void)(p != params);
        params = p;
        if (on)
            fn_7100eb7358(this, 0, 1);
    }
};
static_assert(__builtin_offsetof(UnkTravelCurve_lb2788c, on) == 0xd5, "layout");

struct UnkGlobalMapTravel_lb2788c : UnkGuiDisplayObject {
    u8 pad_0x198[0x610 - 0x198];
    UnkGuiDisplayObject* line;  // 0x610
    u8 pad_0x618[8];
    UnkTravelCurve_lb2788c curve;  // 0x620
};
static_assert(__builtin_offsetof(UnkGlobalMapTravel_lb2788c, curve) == 0x620, "layout");

void fn_7100b2788c(UnkGlobalMapTravel_lb2788c* self, const UnkVec2Result& from, const UnkVec2Result& to,
                   const base::math::CVector3D* color) {
    if (self->line) {
        fn_71011b57c4(g_unk_717271e8f8, self->line);
        self->line = nullptr;
    }
    CStrId id("_TravelingLine_", true);
    UnkGuiRoot* root = g_unk_717271e8f8;
    auto* line = static_cast<UnkTravelLine_lb2788c*>(AllocateObject(0x1f0, 0xc));
    fn_71011f890c(line);
    if (line) {
        line->vf_0x18();
        auto* v = reinterpret_cast<UnkTravelLineView_lb2788c*>(line);
        v->name = id;
        if (!v->field_0x187 &&
            (v->field_0x188 || v->field_0x184 ||
             (fn_71011cde14(line)->field_0x3c && (fn_71011ceac0(line) || fn_71011ceb34(line)))))
            fn_71011b5598(root, line);
    }
    self->line = line;
    fn_71011f8bdc(static_cast<UnkGuiSprite*>(self->line), CStrId("transport/WhiteArrow", true));
    line = static_cast<UnkTravelLine_lb2788c*>(self->line);
    line->field_0x1c0 = 1;
    if (!line->field_0x184) {
        line->field_0x184 = true;
        line->vf_0xa0();
    }
    fn_71011d0088(self->line, false);

    f32 gamma = 1.0f / 2.2f;
    f32 gr = powf(color->x, gamma);
    f32 gg = powf(color->y, gamma);
    f32 gb = powf(color->z, gamma);
    UnkTravelColor_lb2788c gamma_color = {gr, gg, gb, 1.0f};
    unk_gui::fn_71011cfc24(self->line, reinterpret_cast<const unk_gui::UnkColor&>(gamma_color), 1);
    fn_71011d968c(self, self->line);
    fn_71011cee40(self->line);
    fn_71011f9878(self->line);

    UnkVec2Result a = fn_71011cf12c(self, from);
    UnkVec2Result b = fn_71011cf12c(self, to);
    base::math::CVector2D sum = {b.x + a.x, b.y + a.y};
    base::math::CVector2D middle = {sum.x * 0.5f, sum.y * 0.5f};
    fn_71011cc940(self->line, middle.x + -0.5f);
    fn_71011ccd20(self->line, middle.y + -0.5f);

    f32 scale = fn_7100132fb0();
    base::math::CVector2D start = {a.x, scale * a.y};
    base::math::CVector2D end = {b.x, scale * b.y};
    f32 dx = end.x - start.x;
    f32 dy = end.y - start.y;
    f32 length_sq = dx * dx + dy * dy;
    f32 length = sqrtf(length_sq);
    f32 cos_angle = dx;
    if (length != 0.0f)
        cos_angle *= 1.0f / length;
    f32 angle = acosf(cos_angle);
    if (dy < 0.0f)
        angle = 6.2831855f - angle;
    fn_71011cf9e0(self->line, angle);

    f32 distance = sqrtf(length_sq);
    UnkGuiDisplayObject* sized = self->line;
    base::math::CVector2D extent = {distance, 0.02f};
    fn_71011cf8d0(sized, &extent);
    extent = {6.0f, 1.0f};
    fn_71011f92b4(self->line, &extent);
    fn_71011f9314(self->line, true);

    self->curve.SetParams(reinterpret_cast<const UnkTravelParams_lb2788c&>(g_unk_7172762b18));
    fn_7100eb7358(&self->curve, 1, 0);
    fn_71011f9254(self->line, UnkTravelPair_lb2788c{self->curve.value, 0});
    fn_71011cd5a0(self->line);
}
