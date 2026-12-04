#include "game/UnkTU2621.h"
#include "types.h"
#include "base/UnkCloneHelpers.h"
#include "base/UnkHashStream.h"
#include "base/file/nx/CDeviceNX.h"
#include "game/UnkTU56.h"
#include "base/global/CRntFile.h"
#include "base/global/CRntString.h"
#include "base/reflection/CClass.h"
#include "game/CBlackboard.h"
#include "game/UnkUserId_b0235.h"

u64 fn_7100fc3510();
using base::global::CRntFile;
using base::global::CRntString;
using base::reflection::ReflectedObject;

struct UnkSaveState_7100fc6c14 {
    u8 pad_0x0[0x10];
    bool field_0x10;  // 0x10
};

struct UnkSaveDevice_7100fc6c14 {
    u8 pad_0x0[0x30];
    base::global::CRntString field_0x30;  // 0x30
};

struct UnkSaveBuffer_7100fc6c14 {
    virtual void vf_0x0();
    virtual void vf_0x8();
};

struct UnkSaveObject_7100fc6c14 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
};

// Mounts the user's save while the flag at +0x10 asks for it; true once the flag is clear.
static inline bool EnsureMounted(UnkSaveState_7100fc6c14* self) {
    if (self->field_0x10) {
        fn_71001329f0();
        if (!static_cast<u32>(fn_7100fc3510()))
            self->field_0x10 = false;
    }
    return !self->field_0x10;
}

// NON_MATCHING(functional): Operations differ from the original; behaves the same on every input tools/equiv_test.py --any-kind tried, with full coverage. Owes a match.
s32 fn_7100fc6c14(UnkSaveState_7100fc6c14* self, UnkSaveObject_7100fc6c14* obj) {
    bool mounted = EnsureMounted(self);
    s32 result = 5;
    if (obj && mounted) {
        auto* device = reinterpret_cast<UnkSaveDevice_7100fc6c14*>(g_unk_71729f0020);
        if (!fn_710002ec40(device, &device->field_0x30)) {
            UnkSaveBuffer_7100fc6c14* buffer = nullptr;
            if (!fn_710002ed98(device, &device->field_0x30, &buffer, 1, nullptr, 8, 0x16)) {
                base::global::CRntFile file;
                fn_710007c080(&file, buffer, 0x16, 0);
                obj->vf_0x18();
                if (fn_71010477f0(reinterpret_cast<base::reflection::ReflectedObject*>(obj), &file))
                    result = 0;
                fn_710007c144(&file);
                fn_710007c0e4(&file);
            }
            if (buffer) {
                buffer->vf_0x8();
                buffer = nullptr;
            }
        }
    }
    return result;
}
