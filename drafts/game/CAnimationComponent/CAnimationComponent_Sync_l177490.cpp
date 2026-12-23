// CAnimationComponent's unit: gives another track's blend skeleton transformer the animation (or blend
// space) an action plays and moves it to the given time. Names and layouts are placeholders.

// This unit calls its own copy of libc++'s std::__throw_bad_function_call, at 0x710117c420, so it is
// declared under that address before <functional> defines it.
namespace std {
inline namespace __1 {
[[noreturn]] void __throw_bad_function_call() asm("fn_710117c420");
}  // namespace __1
}  // namespace std

#include <functional>
#include <memory>
#include <utility>

#include "base/UnkSharedFn.h"
#include "base/animation/CAnimationResource.h"
#include "base/core/CAsset.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "types.h"

using base::global::CStrId;
using base::reflection::ReflectedObject;

struct UnkTrackAction;
struct UnkTrack;
struct UnkSyncTag {};

// What the transformer plays.
struct UnkSharedFnPointee {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void SetTime(f32 time);  // 0x48
};
struct UnkSharedFnPointee2 : UnkSharedFnPointee {};

struct UnkBlendTransformer_b66a1;
void fn_7100003a40(UnkBlendTransformer_b66a1* self, const std::shared_ptr<void>& shared);

struct UnkAssetResRef {
    base::core::CAsset* ptr;
    ~UnkAssetResRef() {
        if (ptr && --ptr->ref_count == 0)
            fn_710001737c(ptr);
    }
};

using UnkMadeUnique_l013484 = std::unique_ptr<UnkSharedFnPointee, std::function<void(UnkSharedFnPointee*)>>;
using UnkMadeUnique_lc965a0 = std::unique_ptr<UnkSharedFnPointee2, std::function<void(UnkSharedFnPointee2*)>>;

UnkMadeUnique_l013484 fn_7100006560(ReflectedObject* blend_space);
UnkMadeUnique_lc965a0 fn_7100013734(UnkAssetResRef asset);
// The constructor takes libc++'s unused nullptr_t, as fn_7100008ea4 does.
void fn_7100008bbc(UnkSharedFnPtr<UnkSharedFnPointee>* self, UnkMadeUnique_l013484* r, decltype(nullptr));

// The made object, shared (std::shared_ptr's layout), built from the unique one.
struct UnkMadeShared_l177490 {
    UnkSharedFnPointee* ptr;
    std::__shared_weak_count* ctrl;

    explicit UnkMadeShared_l177490(UnkMadeUnique_l013484&& made) {
        fn_7100008bbc(reinterpret_cast<UnkSharedFnPtr<UnkSharedFnPointee>*>(this), &made, nullptr);
    }
    explicit UnkMadeShared_l177490(UnkMadeUnique_lc965a0&& made) {
        fn_7100008ea4(reinterpret_cast<UnkSharedFnPtr<UnkSharedFnPointee2>*>(this), &made, nullptr);
    }
    ~UnkMadeShared_l177490() {
        if (ctrl)
            ctrl->__release_shared();
    }

    std::shared_ptr<UnkSharedFnPointee>&& Take() {
        return reinterpret_cast<std::shared_ptr<UnkSharedFnPointee>&&>(*this);
    }
};

// shared_ptr's assignment from a unique_ptr: the made pointer is a local that ends here.
template <class Unique>
static inline void AssignShared(std::shared_ptr<UnkSharedFnPointee>& shared, Unique&& made) {
    UnkMadeShared_l177490 result(std::forward<Unique>(made));
    shared = result.Take();
}

struct UnkActionSource_l177490 {
    void* vtable;
    const void* type;  // 0x8
};

struct UnkActionData_l177490 {
    u8 pad_0x0[0x18];
    UnkActionSource_l177490* source;  // 0x18
};

UnkActionData_l177490* fn_7100c959bc(void* data);

struct UnkTrack_l177490 {
    u8 pad_0x0[0x18];
    ReflectedObject* transformer;  // 0x18
};

// A counted reference to the resource when it is an animation, else null.
static inline UnkAssetResRef AsAnimation(ReflectedObject* res) {
    UnkAssetResRef ref{nullptr};
    if (res && fn_710009d50c(res->refl_GetDynamicClass(), fn_710000430c())) {
        base::core::CAsset* asset = reinterpret_cast<base::core::CAsset*>(res);
        ++asset->ref_count;
        ref.ptr = asset;
    }
    return ref;
}

static inline ReflectedObject* AsBlendSpace(ReflectedObject* res) {
    if (res && fn_710009d50c(res->refl_GetDynamicClass(), fn_71000092e4()))
        return res;
    return nullptr;
}

void fn_7101177490(UnkTrackAction* action, UnkSyncTag tag, UnkTrack* other, void* data, f32 time) {
    UnkActionData_l177490* found = fn_7100c959bc(data);
    if (!found)
        return;
    ReflectedObject* transformer = reinterpret_cast<UnkTrack_l177490*>(other)->transformer;
    if (!transformer)
        return;
    UnkActionSource_l177490* source = found->source;
    if (!fn_710009d50c(transformer->refl_GetDynamicClass(), fn_7100003520()))
        return;
    std::shared_ptr<UnkSharedFnPointee> shared;
    if (source->type != *reinterpret_cast<const void* const*>(g_unk_7101d4b418))
        AssignShared(shared, fn_7100006560(AsBlendSpace(reinterpret_cast<ReflectedObject*>(source))));
    else
        AssignShared(shared, fn_7100013734(AsAnimation(reinterpret_cast<ReflectedObject*>(source))));
    fn_7100003a40(reinterpret_cast<UnkBlendTransformer_b66a1*>(transformer), shared);
    shared->SetTime(time);
}
