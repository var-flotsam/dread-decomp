// Unit 285: the update of a timed fade effect that can also be switched off: while pending or still
// accepted it advances its clock, scales the time step, counts down its timers (the second one fades
// every slot of the model between two levels), then steps the model.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/color/CColor4F.h"
#include "game/UnkGlobal_710b372a98.h"
#include "game/UnkTU167.h"
#include "game/UnkTU211.h"
#include "game/UnkTU248.h"
#include "types.h"

using base::color::CColor4F;

struct UnkXformHolder_0x84;
char* fn_71001bc940(char* p0, char* p1);

struct UnkFadeModel_l2084f8 {
    u8 pad_0x0[0x24];
    u32 count;  // 0x24
    u8 pad_0x28[0x231];
    bool flag_0x259;  // 0x259
};

struct UnkFadeOwner_l2084f8 {
    u8 pad_0x0[0x78];
    UnkFadeModel_l2084f8* list;  // 0x78
};

struct UnkFadeEffect_l2084f8 {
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
    virtual void vf_0x50(bool flag);
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70();
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();
    virtual void vf_0x98();
    virtual bool vf_0xa0();
    u8 pad_0x8[0x10];
    u8 xform[0xc8];  // 0x18
    f32 time_limit;  // 0xe0
    u8 pad_0xe4[0x11];
    bool field_0xf5;
    u8 pad_0xf6[4];
    bool follow;  // 0xfa
    u8 pad_0xfb[0xd];
    UnkFadeOwner_l2084f8* model;  // 0x108
    f32 clock;  // 0x110
    f32 timer_a;  // 0x114
    f32 level;  // 0x118
    f32 duration;  // 0x11c
    f32 timer_b;  // 0x120
    f32 level_from;  // 0x124
    f32 level_to;  // 0x128
    f32 timer_c;  // 0x12c
    bool restart_b;  // 0x130
    bool arg_c;  // 0x131
    bool scaled;  // 0x132
    u8 pad_0x133;
    bool pending;  // 0x134
};
static_assert(__builtin_offsetof(UnkFadeEffect_l2084f8, pending) == 0x134, "layout");

static inline void SetSlotColor(UnkFadeModel_l2084f8* entries, u32 index, const CColor4F& color) {
    fn_7100193410(reinterpret_cast<UnkEntryListA1_134*>(entries), index, 0, fn_7100030878(&color), 1);
}

bool fn_71002084f8(UnkFadeEffect_l2084f8* self, f32 dt) {
    if (!self->pending && !self->vf_0xa0())
        return false;
    self->clock = self->clock + dt;
    UnkFadeOwner_l2084f8* owner = self->model;
    bool linked = self->field_0xf5 ? true : self->follow;
    owner->list->flag_0x259 = linked;
    if (g_unk_710b372a98->field_0x318367c)
        dt = 0.0f;
    f32 scale = fn_7100150e50();
    if (scale > 0.0f) {
        if (self->scaled && (!(scale + 0.01f >= 1.0f) || !(scale - 0.01f <= 1.0f))) {
            f32 limit = self->time_limit;
            if (limit > 0.0f) {
                f32 factor = !(limit <= 0.5f) ? (!(limit >= 1.0f) ? limit : 1.0f) : 0.5f;
                dt = dt * factor;
            } else {
                dt = scale * dt;
            }
        }
    }
    if (self->follow) {
        fn_71001bc940(reinterpret_cast<char*>(self->model), reinterpret_cast<char*>(self->xform));
        fn_71001bc69c(reinterpret_cast<UnkXformHolder_0x84*>(self->model));
        self->follow = false;
    }
    self->timer_a = self->timer_a - dt;
    if (self->timer_b > 0.0f) {
        f32 remaining = self->timer_b - dt;
        self->timer_b = remaining;
        if (remaining <= 0.0f) {
            bool restart = self->restart_b;
            self->timer_b = 0.0f;
            if (restart) {
                self->vf_0x50(false);
                remaining = self->timer_b;
            } else {
                remaining = 0.0f;
            }
        }
        f32 level = self->level_from;
        f32 ratio = remaining / self->duration;
        f32 to = self->level_to;
        if (!(ratio >= 1.0f)) {
            if (ratio < 0.0f)
                level = to;
            else {
                f32 toward = to * (1.0f - ratio);
                level = level * ratio + toward;
            }
        }
        UnkFadeOwner_l2084f8* owner = self->model;
        self->level = level;
        UnkFadeModel_l2084f8* entries = owner->list;
        u32 count = entries->count;
        CColor4F color(1.0f, 1.0f, 1.0f, 1.0f);
        if (count) {
            f32 alpha = !(level <= 0.0f) ? level : 0.0f;
            u32 last = count - 1;
            u32 i = 0;
            for (;;) {
                fn_71001934e0(reinterpret_cast<UnkEntryListA1_134*>(entries), i, 0, &color, 1);
                color.a = alpha;
                SetSlotColor(self->model->list, i, color);
                if (last == i)
                    break;
                i++;
                entries = self->model->list;
            }
        }
    }
    fn_7100192f6c(reinterpret_cast<char*>(self->model->list), dt, false);
    if (self->timer_c > 0.0f) {
        f32 remaining = self->timer_c - dt;
        self->timer_c = remaining;
        if (remaining <= 0.0f) {
            self->timer_c = 0.0f;
            self->vf_0x50(self->arg_c);
        }
    }
    if (!self->vf_0xa0())
        self->vf_0x50(false);
    self->pending = false;
    return true;
}
