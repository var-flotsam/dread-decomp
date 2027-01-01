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

struct UnkBlendShare_l00771c {
    UnkBlendEntry_l00771c* entry = nullptr;
    f32 weight = 0.0f;
};

// CLEANUP(steering): empty barrier after the shares for a position at or before the first entry: that case keeps a block of its own, with its own zero.
// CLEANUP(steering): empty barrier after the shares for a position at or past the last entry: that case keeps a block of its own, with its own zero.
// CLEANUP(steering): empty barrier on low.entry after the search: the null test of low.entry stays.
void fn_710000771c(UnkAimBlendSpace_b8fb48* blend, f32 position, UnkAimPose_b8fb48* out) {
    const UnkBlendSpace_l00771c* self = reinterpret_cast<const UnkBlendSpace_l00771c*>(blend);
    UnkBlendPose13* pose = reinterpret_cast<UnkBlendPose13*>(out);
    if (self->count == 0)
        return;
    UnkBlendShare_l00771c low;
    UnkBlendShare_l00771c high;
    if (self->count == 1) {
        high.entry = nullptr;
        high.weight = 0.0f;
        low.entry = self->entries;
        low.weight = 1.0f;
    } else {
        UnkBlendEntry_l00771c* first = self->entries;
        const u64 lastIndex = static_cast<u64>(self->count) - 1;
        if (first->position >= position) {
            high.entry = nullptr;
            high.weight = 0.0f;
            low.entry = first;
            low.weight = 1.0f;
            // barrier: this case keeps a block of its own
            asm volatile("");
        } else {
            UnkBlendEntry_l00771c* last = first + lastIndex;
            if (!(last->position <= position)) {
                low.entry = first;
                high.entry = last;
                if (last != first + 1) {
                    UnkBlendEntry_l00771c* next = first + 1;
                    do {
                        if (!(next->position <= position)) {
                            high.entry = next;
                            break;
                        }
                        low.entry = next;
                        ++next;
                    } while (next != last);
                }
                high.weight = (position - low.entry->position) / (high.entry->position - low.entry->position);
                low.weight = 1.0f - high.weight;
                // barrier: the null test of low.entry stays
                asm("" : "+r"(low.entry));
            } else {
                high.entry = nullptr;
                high.weight = 0.0f;
                low.entry = last;
                low.weight = 1.0f;
                // barrier: this case keeps a block of its own
                asm volatile("");
            }
        }
    }
    if (low.weight > 0.0f) {
        if (high.entry && low.entry && high.weight > 0.0f) {
            low.entry->Sample(self->time, pose);
            UnkBlendPose13 other(*pose);
            high.entry->Sample(self->time, &other);
            fn_71000157f4(pose, pose, &other, high.weight);
            return;
        }
        if (low.entry) {
            low.entry->Sample(self->time, pose);
            return;
        }
    }
    if (high.entry && high.weight > 0.0f)
        high.entry->Sample(self->time, pose);
}
