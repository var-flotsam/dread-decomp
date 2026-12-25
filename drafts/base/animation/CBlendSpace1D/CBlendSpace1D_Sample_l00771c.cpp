// base::animation::CBlendSpace1D's unit (unit 13): samples the blend space at a position into a pose: the
// entry at that place, or the blend of the two entries around it.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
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

struct UnkBlendSpace_l00771c {
    u8 pad_0x0[0x34];
    f32 time;  // 0x34
    u8 pad_0x38[0x10];
    UnkBlendEntry_l00771c* entries;  // 0x48
    u32 count;                       // 0x50
};
static_assert(__builtin_offsetof(UnkBlendSpace_l00771c, count) == 0x50, "layout");

void fn_710000771c(UnkAimBlendSpace_b8fb48* blend, f32 position, UnkAimPose_b8fb48* out) {
    const UnkBlendSpace_l00771c* self = reinterpret_cast<const UnkBlendSpace_l00771c*>(blend);
    UnkBlendPose13* pose = reinterpret_cast<UnkBlendPose13*>(out);
    if (self->count == 0)
        return;
    UnkBlendEntry_l00771c* lower;
    UnkBlendEntry_l00771c* upper;
    f32 lowerWeight;
    f32 upperWeight;
    if (self->count == 1) {
        lower = self->entries;
        lowerWeight = 1.0f;
        upper = nullptr;
        upperWeight = 0.0f;
    } else {
        UnkBlendEntry_l00771c* first = self->entries;
        const u64 lastIndex = static_cast<u64>(self->count) - 1;
        if (first->position >= position) {
            lower = first;
            lowerWeight = 1.0f;
            upper = nullptr;
            upperWeight = 0.0f;
        } else if (first[lastIndex].position <= position) {
            lower = &first[lastIndex];
            lowerWeight = 1.0f;
            upper = nullptr;
            upperWeight = 0.0f;
        } else {
            lower = first;
            upper = &first[lastIndex];
            if (lastIndex != 1) {
                const UnkBlendEntry_l00771c* last = upper;
                UnkBlendEntry_l00771c* entry = first + 1;
                do {
                    if (!(entry->position <= position)) {
                        upper = entry;
                        break;
                    }
                    lower = entry;
                } while (++entry != last);
            }
            upperWeight = (position - lower->position) / (upper->position - lower->position);
            lowerWeight = 1.0f - upperWeight;
        }
    }
    const bool hasBoth = upper && lower && upperWeight > 0.0f;
    if (lowerWeight > 0.0f) {
        if (hasBoth) {
            lower->Sample(self->time, pose);
            UnkBlendPose13 other(*pose);
            upper->Sample(self->time, &other);
            fn_71000157f4(pose, pose, &other, upperWeight);
            return;
        }
        if (lower) {
            lower->Sample(self->time, pose);
            return;
        }
    }
    if (upper && upperWeight > 0.0f)
        upper->Sample(self->time, pose);
}
