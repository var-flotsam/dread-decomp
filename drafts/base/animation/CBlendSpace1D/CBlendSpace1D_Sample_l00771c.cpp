// base::animation::CBlendSpace1D's unit (unit 13): samples the blend space at a position, blending
// the poses of the two entries around it. Names and layouts are placeholders.
#include "game/UnkTU23.h"
#include "types.h"

void fn_71000157f4(void* out, const void* a, const void* b, f32 t);

struct UnkBlendPose13 {
    u8 data[0x38];
    UnkBlendPose13(const UnkBlendPose13& other) { fn_7100014dfc(this, &other); }
    ~UnkBlendPose13() { fn_7100014e88(this); }
};

struct UnkBlendSpaceSource13 {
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
    virtual void SetTime(f32 time);
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void GetPose(UnkBlendPose13* pose);
};

struct UnkBlendSpaceEntry13 {
    f32 position;
    UnkBlendSpaceSource13* source;  // 0x8
    u64 field_0x10;

    void Sample(f32 time, UnkBlendPose13* pose) {
        source->SetTime(time);
        source->GetPose(pose);
    }
};

struct UnkBlendSpaceSampler13 {
    u8 pad_0x0[0x34];
    f32 time;  // 0x34
    u8 pad_0x38[0x10];
    UnkBlendSpaceEntry13* entries;  // 0x48
    u32 count;  // 0x50
};

void fn_710000771c(UnkBlendSpaceSampler13* self, f32 position, UnkBlendPose13* pose) {
    u32 count = self->count;
    if (count == 0)
        return;

    UnkBlendSpaceEntry13* lo;
    UnkBlendSpaceEntry13* hi = nullptr;
    f32 t = 0.0f;
    f32 loWeight = 1.0f;
    if (count == 1) {
        lo = self->entries;
    } else {
        UnkBlendSpaceEntry13* first = self->entries;
        UnkBlendSpaceEntry13* last = first + count - 1;
        if (position <= first->position) {
            lo = first;
        } else if (last->position <= position) {
            lo = last;
        } else {
            hi = first + 1;
            while (hi != last && hi->position <= position)
                ++hi;
            lo = hi - 1;
            t = (position - lo->position) / (hi->position - lo->position);
            loWeight = 1.0f - t;
        }
    }

    if (loWeight > 0.0f) {
        if (hi && lo && t > 0.0f) {
            lo->Sample(self->time, pose);
            UnkBlendPose13 other(*pose);
            hi->Sample(self->time, &other);
            fn_71000157f4(pose, pose, &other, t);
            return;
        }
        if (lo) {
            lo->Sample(self->time, pose);
            return;
        }
    }
    if (hi && t > 0.0f) {
        hi->Sample(self->time, pose);
    }
}
