#include "types.h"

#include <memory>

#include "base/animation/CAnimationBlendSkeletonTransformer.h"
#include "base/animation/CAnimationSkeletonTransformer.h"

struct UnkBlendTransformer_71000038f8 {
    u8 pad_0x0[0x18];
    void* field_0x18;  // 0x18
    u8 pad_0x20[0xb0];
    std::shared_ptr<void> field_0xd0;  // 0xd0
    f32 field_0xe0;  // 0xe0
    f32 field_0xe4;  // 0xe4
    f32 field_0xe8;  // 0xe8
    s32 field_0xec;  // 0xec
    unsigned __int128 field_0xf0;  // 0xf0
    bool field_0x100;  // 0x100
};

bool fn_7100199ef4(void* obj, s64 index, unsigned __int128* out);

// time > 0: start a blend of that length; time < 0: keep the current blend; otherwise drop the blend state.
// Then the base class sets the shared pointer.
void fn_71000038f8(void* obj, std::shared_ptr<void> value, s32 flag, s64 index, f32 time) {
    auto* self = static_cast<UnkBlendTransformer_71000038f8*>(obj);
    if (time > 0.0f) {
        self->field_0xf0 = 0;
        self->field_0xec = flag;
        self->field_0xe8 = time;
        self->field_0xe0 = 0.0f;
        self->field_0xe4 = 0.0f;
        if (index != -1) {
            unsigned __int128 target = 0;
            if (fn_7100199ef4(self->field_0x18, index, &target)) {
                self->field_0xf0 = target;
            }
        }
        self->field_0x100 = true;
    } else if (time < 0.0f) {
        self->field_0x100 = true;
    } else {
        self->field_0xe8 = 0.0f;
        self->field_0xf0 = 0;
        self->field_0xe0 = 0.0f;
        self->field_0xe4 = 1.0f;
        self->field_0xd0.reset();
    }
    CAnimationSkeletonTransformer_SetSharedPtr(obj, value, true, -1, -1.0f);
}
