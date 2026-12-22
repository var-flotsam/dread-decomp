// CActionInstance's unit: starts an action instance, giving its target's blend skeleton transformer a
// shared pointer made from the source's asset, then handing the instance to the target.
// Names and layouts are placeholders.

// The original has two copies of libc++'s std::__throw_bad_function_call; this unit calls the one at
// 0x7100c97ed0, so it is declared under that address before <functional> defines it.
namespace std {
inline namespace __1 {
[[noreturn]] void __throw_bad_function_call() asm("fn_7100c97ed0");
}  // namespace __1
}  // namespace std

#include <functional>
#include <memory>

#include "base/core/CAsset.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkEventDispatchA1;
void fn_7100068e08(UnkEventDispatchA1* self);

struct UnkBlendTransformer_b66a1;
void fn_7100003a40(UnkBlendTransformer_b66a1* self, const std::shared_ptr<void>& shared);

struct UnkSharedFnPointee2;

template <class T>
struct UnkSharedFnPtr {
    T* ptr;
    void* ctrl;
};

void fn_7100008ea4(UnkSharedFnPtr<UnkSharedFnPointee2>* self,
                   std::unique_ptr<UnkSharedFnPointee2, std::function<void(UnkSharedFnPointee2*)>>* r);

void fn_710070da30(char* p0, char* p1);

struct UnkAssetResRef {
    base::core::CAsset* ptr;
    ~UnkAssetResRef() {
        if (ptr && --ptr->ref_count == 0)
            fn_710001737c(ptr);
    }
};

using UnkMadeUnique_lc965a0 = std::unique_ptr<UnkSharedFnPointee2, std::function<void(UnkSharedFnPointee2*)>>;

// Makes the object the transformer shares from the asset (null when there is none).
UnkMadeUnique_lc965a0 fn_7100013734(UnkAssetResRef asset);

// The made object, shared (std::shared_ptr's layout), built from the unique one.
struct UnkMadeShared_lc965a0 {
    UnkSharedFnPointee2* ptr;
    std::__shared_weak_count* ctrl;

    explicit UnkMadeShared_lc965a0(UnkMadeUnique_lc965a0&& made) {
        // The constructor is called with libc++'s unused nullptr_t argument.
        using Construct = void (*)(UnkSharedFnPtr<UnkSharedFnPointee2>*, UnkMadeUnique_lc965a0*,
                                   decltype(nullptr));
        reinterpret_cast<Construct>(&fn_7100008ea4)(
            reinterpret_cast<UnkSharedFnPtr<UnkSharedFnPointee2>*>(this), &made, nullptr);
    }
    ~UnkMadeShared_lc965a0() {
        if (ctrl)
            ctrl->__release_shared();
    }

    const std::shared_ptr<void>& Get() const { return reinterpret_cast<const std::shared_ptr<void>&>(*this); }
};

struct UnkActionSource_lc965a0 {
    u8 pad_0x0[0x50];
    base::core::CAsset* asset;  // 0x50
};

struct UnkActionTarget_lc965a0 {
    u8 pad_0x0[0x18];
    ReflectedObject* transformer;  // 0x18
};

struct UnkActionInstance_lc965a0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();           // the last reference was dropped
    s32 ref_count;                    // 0x8
    UnkActionSource_lc965a0* source;  // 0x10
    u8 pad_0x18[0x8];
    UnkActionTarget_lc965a0* target;  // 0x20
    u8 pad_0x28[0x8];
    u8 events_0x30[0x48];
    u8 events_0x78[0x48];
};

// A counted reference to the resource when it is an asset, else null.
static inline UnkAssetResRef AsAsset(base::core::CAsset* res) {
    UnkAssetResRef ref{nullptr};
    if (res && fn_710009d50c(reinterpret_cast<ReflectedObject*>(res)->refl_GetDynamicClass(),
                             fn_7100016894())) {
        ++res->ref_count;
        ref.ptr = res;
    }
    return ref;
}

void fn_7100c965a0(UnkActionInstance_lc965a0* self, UnkActionInstance_lc965a0** out) {
    if (self->source->asset) {
        ReflectedObject* transformer = self->target->transformer;
        if (transformer && fn_710009d50c(transformer->refl_GetDynamicClass(), fn_7100003520()))
            fn_7100003a40(reinterpret_cast<UnkBlendTransformer_b66a1*>(transformer),
                          UnkMadeShared_lc965a0(fn_7100013734(AsAsset(self->source->asset))).Get());
    }
    fn_7100068e08(reinterpret_cast<UnkEventDispatchA1*>(self->events_0x78));
    fn_7100068e08(reinterpret_cast<UnkEventDispatchA1*>(self->events_0x30));
    if (*out != self) {
        ++self->ref_count;
        if (UnkActionInstance_lc965a0* old = *out) {
            if (--old->ref_count == 0)
                old->vf_0x10();
        }
        *out = self;
    }
    fn_710070da30(reinterpret_cast<char*>(self->target), reinterpret_cast<char*>(out));
}
