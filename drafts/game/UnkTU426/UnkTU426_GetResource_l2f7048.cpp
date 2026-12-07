// Unit 426: asks an object (virtual slot 2) for a counted resource and returns it by value.
// Names and layouts are placeholders.
#include "base/UnkCountedResource.h"
#include "types.h"

struct UnkResRef_l2f7048 {
    UnkCountedResource* ptr;

    UnkResRef_l2f7048() : ptr(nullptr) {}
    UnkResRef_l2f7048& operator=(const UnkResRef_l2f7048& other) {
        if (ptr != other.ptr) {
            UnkCountedResource* p = other.ptr;
            if (p)
                ++p->ref_count;
            UnkCountedResource* old = ptr;
            if (old && --old->ref_count == 0)
                fn_710001737c(old);
            ptr = p;
        }
        return *this;
    }
    ~UnkResRef_l2f7048() {
        if (ptr && --ptr->ref_count == 0)
            fn_710001737c(ptr);
    }
};

struct UnkResProvider_l2f7048 {
    virtual ~UnkResProvider_l2f7048();
    virtual UnkResRef_l2f7048 GetResource(void* a, s32 kind, void* arg);
};

UnkResRef_l2f7048 fn_71002f7048(UnkResProvider_l2f7048* self, void* a) {
    UnkResRef_l2f7048 found = self->GetResource(a, 5, nullptr);
    UnkResRef_l2f7048 res;
    res = found;
    return res;
}
