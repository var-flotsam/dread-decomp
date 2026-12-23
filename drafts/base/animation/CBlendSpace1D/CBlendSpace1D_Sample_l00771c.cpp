// base::animation::CBlendSpace1D's unit (unit 13): samples the blend space at a position into a pose: the
// entry at that place, or the blend of the two entries around it. Names and layouts are placeholders.
#include "game/UnkTU23.h"
#include "types.h"

struct UnkAimBlendSpace_b8fb48;
struct UnkAimPose_b8fb48;

void fn_71000157f4(void* out, const void* a, const void* b, f32 t);

struct UnkBlendPose13 {
    u8 data[0x38];
    UnkBlendPose13(const UnkBlendPose13& other) { fn_7100014dfc(this, &other); }
    ~UnkBlendPose13() { fn_7100014e88(this); }
};

struct UnkBlendSource_l00771c {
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
    virtual void vf_0x50(f32 time);
    virtual void vf_0x58();
    virtual void vf_0x60();
    virtual void vf_0x68(UnkBlendPose13* pose);
};

struct UnkBlendEntry_l00771c {
    f32 position;
    UnkBlendSource_l00771c* source;  // 0x8
    void* source_owner;

    void Sample(f32 time, UnkBlendPose13* pose) {
        source->vf_0x50(time);
        source->vf_0x68(pose);
    }
};

struct UnkBlendInput_l00771c {
    f32 weight = 0.0f;
    UnkBlendEntry_l00771c* entry = nullptr;

    void Set(f32 w, UnkBlendEntry_l00771c* e) {
        weight = w;
        entry = e;
    }
};

struct UnkBlendSpace_l00771c {
    u8 pad_0x0[0x34];
    f32 time;  // 0x34
    u8 pad_0x38[0x10];
    UnkBlendEntry_l00771c* entries;  // 0x48
    u32 count;                       // 0x50

    // The entries around the position, with their weights.
    void Pick(f32 position, UnkBlendInput_l00771c& a, UnkBlendInput_l00771c& b) const {
        if (count == 0)
            return;
        UnkBlendEntry_l00771c* first = entries;
        if (count == 1) {
            a.Set(1.0f, first);
            b.Set(0.0f, nullptr);
            return;
        }
        if (first->position >= position) {
            a.Set(1.0f, first);
            b.Set(0.0f, nullptr);
            return;
        }
        UnkBlendEntry_l00771c* last = entries + count - 1;
        if (last->position <= position) {
            a.Set(1.0f, last);
            b.Set(0.0f, nullptr);
            return;
        }
        UnkBlendEntry_l00771c* lower = first;
        UnkBlendEntry_l00771c* upper = last;
        for (UnkBlendEntry_l00771c* entry = first + 1; entry != last; ++entry) {
            if (!(entry->position <= position)) {
                upper = entry;
                break;
            }
            lower = entry;
        }
        f32 t = (position - lower->position) / (upper->position - lower->position);
        a.Set(1.0f - t, lower);
        b.Set(t, upper);
    }
};
static_assert(__builtin_offsetof(UnkBlendSpace_l00771c, count) == 0x50, "layout");

void fn_710000771c(UnkAimBlendSpace_b8fb48* blend, f32 position, UnkAimPose_b8fb48* out) {
    const UnkBlendSpace_l00771c* self = reinterpret_cast<const UnkBlendSpace_l00771c*>(blend);
    UnkBlendPose13* pose = reinterpret_cast<UnkBlendPose13*>(out);
    UnkBlendInput_l00771c a;
    UnkBlendInput_l00771c b;
    self->Pick(position, a, b);
    if (a.weight > 0.0f && b.entry && a.entry && b.weight > 0.0f) {
        a.entry->Sample(self->time, pose);
        UnkBlendPose13 other(*pose);
        b.entry->Sample(self->time, &other);
        fn_71000157f4(pose, pose, &other, b.weight);
    } else if (a.weight > 0.0f && a.entry) {
        a.entry->Sample(self->time, pose);
    } else if (b.entry && b.weight > 0.0f) {
        b.entry->Sample(self->time, pose);
    }
}
