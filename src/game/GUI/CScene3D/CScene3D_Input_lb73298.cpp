// GUI::CScene3D's unit (tools/tu_map.py): applies the queued input events of a frame (scrubbing the camera
// track or the model's value forward and back, and turning), then empties the queue.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/GUI/CModel3D.h"
#include "types.h"

struct UnkModel3DRange_b47a3;

struct UnkScene3DTrack_lb73298 {
    u8 pad_0x0[0xdc];
    f32 duration;  // 0xdc
};

struct UnkScene3DEvent_lb73298 {
    s32 key;
    s32 type;
    s32 field_0x8;
    f32 value;
    s32 field_0x10;
};

struct UnkScene3D_lb73298;

struct UnkScene3DVtbl_lb73298 {
    void* pad_0x0[20];
    void (*refresh)(UnkScene3D_lb73298* self);  // 0xa0
};

struct UnkScene3D_lb73298 {
    UnkScene3DVtbl_lb73298* vtbl;
    u8 pad_0x8[0x80];
    f32 rotation;  // 0x88
    u8 pad_0x8c[0xf8];
    bool dirty;  // 0x184
    u8 pad_0x185[0xa3];
    f32 value;  // 0x228
    u8 pad_0x22c[0x234];
    f32 turnSpeed;   // 0x460
    f32 valueSpeed;  // 0x464
    u8 pad_0x468[0x40];
    UnkScene3DEvent_lb73298 events[120];  // 0x4a8
    s32 eventCount;                       // 0xe08
    u8 pad_0xe0c[0x4];
    UnkScene3DTrack_lb73298* track;  // 0xe10
    u8 pad_0xe18[0x30];
    f32 time;       // 0xe48
    f32 timeSpeed;  // 0xe4c

    UnkScene3DEvent_lb73298& EventAt(s32 index) { return events[index]; }
    void MarkDirty() {
        if (!dirty) {
            dirty = true;
            vtbl->refresh(this);
        }
    }
    void SetTime(f32 t) {
        time = !(t < 0.0f) ? t : 0.0f;
        time = time < track->duration ? time : track->duration;
        MarkDirty();
    }
};
static_assert(__builtin_offsetof(UnkScene3D_lb73298, value) == 0x228, "");
static_assert(__builtin_offsetof(UnkScene3D_lb73298, events) == 0x4a8, "");
static_assert(__builtin_offsetof(UnkScene3D_lb73298, eventCount) == 0xe08, "");
static_assert(__builtin_offsetof(UnkScene3D_lb73298, timeSpeed) == 0xe4c, "");

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_7100b73298(UnkScene3D_lb73298* self, f32 dt) {
    f32 turn = 0.0f;
    const u32 count = self->eventCount;
    for (u32 i = 0; i != count; i++) {
        if (self->EventAt(i).type != 2) {
            continue;
        }
        switch (self->EventAt(i).key) {
        case 0x10000:
            if (self->track) {
                self->SetTime(self->time + self->timeSpeed * dt);
            } else {
                fn_71011f48b0(reinterpret_cast<UnkModel3DRange_b47a3*>(self), true,
                              self->value + self->valueSpeed * dt);
            }
            break;
        case 0x20000:
            if (self->track) {
                self->SetTime(self->time - self->timeSpeed * dt);
            } else {
                fn_71011f48b0(reinterpret_cast<UnkModel3DRange_b47a3*>(self), true,
                              self->value - self->valueSpeed * dt);
            }
            break;
        case 0x100000:
            turn += self->EventAt(i).value;
            break;
        case 0x200000:
            turn -= self->EventAt(i).value;
            break;
        }
    }
    self->eventCount = 0;
    if (turn < 0.0f || turn > 0.0f) {
        self->rotation += turn * self->turnSpeed * dt;
    }
}
