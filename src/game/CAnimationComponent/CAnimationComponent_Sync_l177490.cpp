// CAnimationComponent's unit: gives another track's blend skeleton transformer the animation (or blend
// space) an action plays and moves it to the given time.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

// This unit calls its own copy of libc++'s std::__throw_bad_function_call, at 0x710117c420, so it is
// declared under that address before <functional> defines it.
// Only the matching compiler needs the label: elsewhere one copy serves every unit.
#if defined(__clang__) && __clang_major__ <= 9
namespace std {
inline namespace __1 {
[[noreturn]] void __throw_bad_function_call() asm("fn_710117c420");
}  // namespace __1
}  // namespace std
#endif

#include <functional>
#include <memory>
#include <utility>

#include "base/UnkSharedFn.h"
#include "base/UnkAssetResRef.h"
#include "base/animation/CAnimationResource.h"
#include "base/animation/UnkAnimInstanceMaker.h"
#include "base/core/CAsset.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkActionPlayback.h"
#include "types.h"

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

using UnkBlendInstancePtr = std::unique_ptr<UnkSharedFnPointee, std::function<void(UnkSharedFnPointee*)>>;

UnkBlendInstancePtr fn_7100006560(base::core::CAsset* blend_space);

// The made object, shared (std::shared_ptr's layout), built from the unique one.
struct UnkMadeShared_l177490 {
    UnkSharedFnPointee* ptr;
    std::__shared_weak_count* ctrl;

    explicit UnkMadeShared_l177490(UnkBlendInstancePtr&& made) {
        fn_7100008bbc(reinterpret_cast<UnkSharedFnPtr<UnkSharedFnPointee>*>(this), &made, nullptr);
    }
    explicit UnkMadeShared_l177490(UnkAnimInstancePtr&& made) {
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
static inline void AssignShared_l177490(std::shared_ptr<UnkSharedFnPointee>& shared, Unique&& made) {
    UnkMadeShared_l177490 result(std::forward<Unique>(made));
    shared = result.Take();
}

struct UnkTrack_l177490 {
    u8 pad_0x0[0x18];
    ReflectedObject* transformer;  // 0x18
};

// A counted reference to the asset when there is one and it is an animation, else an empty one.
static inline UnkAssetResRef AnimationRef_l177490(base::core::CAsset* asset, bool has_asset) {
    bool is_animation =
        fn_710009d50c(reinterpret_cast<ReflectedObject*>(asset)->refl_GetDynamicClass(), fn_710000430c());
    UnkAssetResRef ref;
    if (has_asset && is_animation) {
        ++asset->ref_count;
        ref.ptr = asset;
    }
    return ref;
}

static inline base::core::CAsset* AsBlendSpace_l177490(base::core::CAsset* asset) {
    return fn_710009d50c(reinterpret_cast<ReflectedObject*>(asset)->refl_GetDynamicClass(), fn_71000092e4()) ? asset
                                                                                                            : nullptr;
}

// Hands the transformer what it plays.
static inline void Play_l177490(ReflectedObject* transformer, std::shared_ptr<void> played) {
    fn_7100003a40(reinterpret_cast<UnkBlendTransformer_b66a1*>(transformer), played);
}

void fn_7101177490(UnkTrackAction* action, UnkSyncTag tag, UnkTrack* other, void* data, f32 time) {
    UnkPlaybackSegment* segment = fn_7100c959bc(static_cast<UnkPlaybackSegmentList*>(data), time);
    if (!segment)
        return;
    ReflectedObject* transformer = reinterpret_cast<UnkTrack_l177490*>(other)->transformer;
    if (!transformer)
        return;
    base::core::CAsset* asset = segment->asset;
    const bool has_asset = asset != nullptr;
    if (!fn_710009d50c(transformer->refl_GetDynamicClass(), fn_7100003520()))
        return;
    std::shared_ptr<UnkSharedFnPointee> shared;
    if (asset->asset_id.id == *reinterpret_cast<const base::global::CStrId*>(g_unk_7101d4b418))
        AssignShared_l177490(shared, fn_7100013734(AnimationRef_l177490(asset, has_asset)));
    else
        AssignShared_l177490(shared, fn_7100006560(AsBlendSpace_l177490(asset)));
    Play_l177490(transformer, shared);
    shared->SetTime(time);
}
