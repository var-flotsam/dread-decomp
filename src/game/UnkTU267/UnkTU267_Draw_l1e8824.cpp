// Unit 267 (render pass, no reliable name): runs one draw on the render target with a viewport taken from
// the given settings or rectangle, with the target's counter swapped for the draw.
// Names and layouts are placeholders.
#include "base/global/CStrId.h"
#include "base/math/Vector3.h"
#include "game/UnkRenderTargetA1.h"
#include "game/UnkTU259.h"
#include "types.h"

using base::global::CStrId;

struct UnkRect_l1e8824 {
    u32 x, y, w, h, min_depth, max_depth;
};

struct UnkDrawSettings_l1e8824 {
    u8 pad_0x0[8];
    u32 field_0x8;
    UnkRect_l1e8824 rect_0xc;
    u8 field_0x24;
};

struct UnkPassOwner_l1e8824 {
    u8 pad_0x0[0xa0];
    UnkRenderTargetA1* target;  // 0xa0
    void* field_0xa8;
    UnkRect_l1e8824 rect_0xb0;
    u8 pad_0xc8[0x16b - 0xc8];
    u8 field_0x16b;
    u8 pad_0x16c[4];
    u8 field_0x170;
};

struct UnkTargetCounter_l1e8824 {
    u8 pad_0x0[0x3183658];
    u32 field_0x3183658;
};

extern CStrId g_unk_716e5969b8 __attribute__((visibility("hidden")));

bool fn_71001d206c(UnkRenderTargetA1* target);
bool fn_71001cb51c(UnkRenderTargetA1* target);
void fn_71001d44bc(UnkRenderTargetA1* target, void* a);
void fn_71001e8670(UnkPassOwner_l1e8824* self, UnkRect_l1e8824* rect, bool a, bool b, base::math::Vector3 v,
                   f32 f);

static inline void CopyRect(UnkRect_l1e8824& dst, const UnkRect_l1e8824& src) {
    dst.x = src.x;
    dst.y = src.y;
    dst.w = src.w;
    dst.h = src.h;
    dst.min_depth = src.min_depth;
    dst.max_depth = src.max_depth;
}

void fn_71001e8824(UnkPassOwner_l1e8824* self, void* object, UnkDrawSettings_l1e8824* settings,
                   UnkRect_l1e8824* rect, bool a, bool b, const base::math::Vector3* v, f32 f) {
    if (!self->field_0x16b && fn_71001d206c(self->target))
        return;
    fn_71001cdd6c(self->target, g_unk_716e5969b8);
    if (fn_71001cb51c(self->target)) {
        self->field_0xa8 = object;
        fn_71001d44bc(self->target, object);
        if (settings) {
            CopyRect(self->rect_0xb0, settings->rect_0xc);
            self->field_0x170 = settings->field_0x24;
        } else {
            CopyRect(self->rect_0xb0, *rect);
            self->field_0x170 = 0;
        }
        UnkTargetCounter_l1e8824* counter = reinterpret_cast<UnkTargetCounter_l1e8824*>(self->target);
        u32 saved = counter->field_0x3183658;
        counter->field_0x3183658 = settings ? settings->field_0x8 : saved;
        fn_71001e8670(self, rect, a, b, *v, f);
        reinterpret_cast<UnkTargetCounter_l1e8824*>(self->target)->field_0x3183658 = saved;
    }
    fn_71001cdd70(self->target);
}
