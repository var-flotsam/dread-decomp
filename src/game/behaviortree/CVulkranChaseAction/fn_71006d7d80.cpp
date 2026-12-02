#include "types.h"

struct UnkVulkranChaseAction;
struct UnkVulkranAI_ovb0121;
struct UnkVulkranTimeline_b59a4;
struct UnkVulkranAIComponent;

extern "C" int rand();
bool fn_71006dcfa8(UnkVulkranAI_ovb0121* self, bool quiet);
void fn_71006dcb94(UnkVulkranTimeline_b59a4* self);
void fn_71006dcc90(UnkVulkranTimeline_b59a4* self);
void fn_71006dcaa4(UnkVulkranAIComponent* self, bool reset);

struct UnkVulkranTarget_71006d7d80 {
    u8 pad_0x0[0x14f4];
    f32 field_0x14f4;  // 0x14f4
    f32 field_0x14f8;  // 0x14f8
};

struct UnkVulkranAnims_71006d7d80 {
    u8 pad_0x0[0x6b8];
    f32 field_0x6b8;  // 0x6b8
    f32 field_0x6bc;  // 0x6bc
    f32 field_0x6c0;  // 0x6c0
    f32 field_0x6c4;  // 0x6c4
    u8 pad_0x6c8[4];
    f32 field_0x6cc;  // 0x6cc
    f32 field_0x6d0;  // 0x6d0
};

struct UnkVulkranChase_71006d7d80 {
    u8 pad_0x0[0x30];
    UnkVulkranTarget_71006d7d80* field_0x30;  // 0x30
    UnkVulkranAnims_71006d7d80* field_0x38;  // 0x38
    u8 pad_0x40[0x1a];
    bool field_0x5a;  // 0x5a
    bool field_0x5b;  // 0x5b
    f32 field_0x5c;  // 0x5c
    f32 field_0x60;  // 0x60
};

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
bool fn_71006d7d80(UnkVulkranChaseAction* self_, f32 dt) {
    UnkVulkranChase_71006d7d80* self = reinterpret_cast<UnkVulkranChase_71006d7d80*>(self_);
    if (!self->field_0x5a)
        return true;
    UnkVulkranTarget_71006d7d80* target = self->field_0x30;
    if (!target)
        return false;
    UnkVulkranAnims_71006d7d80* anims = self->field_0x38;
    if (!anims)
        return false;
    if (self->field_0x60 > 0.001f) {
        self->field_0x60 -= dt;
        if (self->field_0x60 < 0.001f && anims->field_0x6c4 > 0.001f) {
            if (target->field_0x14f4 >= anims->field_0x6cc &&
                fn_71006dcfa8(reinterpret_cast<UnkVulkranAI_ovb0121*>(target), self->field_0x5b)) {
                fn_71006dcb94(reinterpret_cast<UnkVulkranTimeline_b59a4*>(self->field_0x30));
                f32 delay;
                if (UnkVulkranAnims_71006d7d80* range = self->field_0x38) {
                    f32 lo = range->field_0x6c0;
                    f32 hi = range->field_0x6c4;
                    f32 r = (f32)((rand() & 0x7fff) * (1.0 / 32767.0));
                    delay = lo + (hi - lo) * r;
                } else {
                    delay = -1.0f;
                }
                self->field_0x5c = delay;
                self->field_0x5b = false;
                return true;
            }
            self->field_0x60 += dt;
        }
    } else if (self->field_0x5c > 0.001f) {
        self->field_0x5c -= dt;
        if ((self->field_0x5c < 0.001f || target->field_0x14f8 >= anims->field_0x6d0) && anims->field_0x6bc > 0.001f) {
            fn_71006dcaa4(reinterpret_cast<UnkVulkranAIComponent*>(target), true);
            fn_71006dcc90(reinterpret_cast<UnkVulkranTimeline_b59a4*>(self->field_0x30));
            f32 delay;
            if (UnkVulkranAnims_71006d7d80* range = self->field_0x38) {
                f32 lo = range->field_0x6b8;
                f32 hi = range->field_0x6bc;
                f32 r = (f32)((rand() & 0x7fff) * (1.0 / 32767.0));
                delay = lo + (hi - lo) * r;
            } else {
                delay = -1.0f;
            }
            self->field_0x60 = delay;
        }
    }
    return true;
}
