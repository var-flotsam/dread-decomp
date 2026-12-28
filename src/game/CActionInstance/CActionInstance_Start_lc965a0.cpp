// CActionInstance's unit: makes an action instance play a segment (builds the segment's animation or blend
// space, gives it the instance's blend values and hands it to the owner's skeleton transformer) and starts
// one, giving its target's blend skeleton transformer a shared pointer made from the source's asset, then
// handing the instance to the target.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

// The original has two copies of libc++'s std::__throw_bad_function_call; this unit calls the one at
// 0x7100c97ed0, so it is declared under that address before <functional> defines it.
// Only the matching compiler needs the label: elsewhere one copy serves every unit.
#if defined(__clang__) && __clang_major__ <= 9
namespace std {
inline namespace __1 {
[[noreturn]] void __throw_bad_function_call() asm("fn_7100c97ed0");
}  // namespace __1
}  // namespace std
#endif

#include <functional>
#include <memory>
#include <utility>

#include "base/UnkSharedFn.h"
#include "base/animation/CAnimationResource.h"
#include "base/animation/UnkAnimInstanceMaker.h"
#include "base/core/CAsset.h"
#include "base/global/CStrId.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/AnimTime.h"
#include "game/UnkActionPlayback.h"
#include "types.h"

using base::reflection::ReflectedObject;

struct UnkBlendSpaceRead13;
void fn_7100007320(UnkBlendSpaceRead13* self, UnkBlendStream13* stream);

using UnkBlendInstancePtr = std::unique_ptr<UnkSharedFnPointee, std::function<void(UnkSharedFnPointee*)>>;

// Makes the blend space's instance (null when there is none).
UnkBlendInstancePtr fn_7100006560(base::core::CAsset* blend_space);

struct UnkEventDispatchA1;
void fn_7100068e08(UnkEventDispatchA1* self);

struct UnkBlendTransformer_b66a1;
void fn_7100003a40(UnkBlendTransformer_b66a1* self, const std::shared_ptr<void>& shared);

void fn_710070da30(char* p0, char* p1);

// The made object, shared (std::shared_ptr's layout), built from the unique one.
struct UnkMadeShared {
    UnkSharedFnPointee* ptr;
    std::__shared_weak_count* ctrl;

    explicit UnkMadeShared(UnkBlendInstancePtr&& made) {
        fn_7100008bbc(reinterpret_cast<UnkSharedFnPtr<UnkSharedFnPointee>*>(this), &made, nullptr);
    }
    explicit UnkMadeShared(UnkAnimInstancePtr&& made) {
        fn_7100008ea4(reinterpret_cast<UnkSharedFnPtr<UnkSharedFnPointee2>*>(this), &made, nullptr);
    }
    ~UnkMadeShared() {
        if (ctrl)
            ctrl->__release_shared();
    }

    const std::shared_ptr<void>& Get() const { return reinterpret_cast<const std::shared_ptr<void>&>(*this); }
    void MoveTo(UnkPlayedPtr& played) { reinterpret_cast<UnkPlayedPtr&>(*this).swap(played); }
};

// shared_ptr's assignment from a unique_ptr.
template <class Unique>
inline void AssignShared(UnkPlayedPtr& played, Unique&& made) {
    UnkMadeShared(std::forward<Unique>(made)).MoveTo(played);
}

// A counted reference to the asset when it is an animation, else null.
static inline UnkAssetResRef AsAnimation(base::core::CAsset* asset) {
    bool is_animation = asset && fn_710009d50c(reinterpret_cast<ReflectedObject*>(asset)->refl_GetDynamicClass(),
                                               fn_710000430c());
    UnkAssetResRef ref;
    if (is_animation) {
        ++asset->ref_count;
        ref.ptr = asset;
    }
    return ref;
}

static inline base::core::CAsset* AsBlendSpace(base::core::CAsset* asset) {
    if (asset && fn_710009d50c(reinterpret_cast<ReflectedObject*>(asset)->refl_GetDynamicClass(), fn_71000092e4()))
        return asset;
    return nullptr;
}

static inline UnkBlendSpaceRead13* AsBlendSpace1D(UnkSharedFnPointee* played) {
    if (played && fn_710009d50c(reinterpret_cast<ReflectedObject*>(played)->refl_GetDynamicClass(), fn_71000062ac()))
        return reinterpret_cast<UnkBlendSpaceRead13*>(played);
    return nullptr;
}

void fn_7100c9619c(UnkPlaybackInstance* self, UnkPlaybackSegment* segment, const ActionBlendTime* blend,
                   UnkPlaybackFlags flags) {
    if (self->segment == segment)
        return;
    self->segment = segment;
    if (segment) {
        UnkPlaybackTransformer* transformer = self->owner->transformer;
        base::core::CAsset* asset = segment->asset;
        if (transformer && asset) {
            if (asset->asset_id.id == *reinterpret_cast<const base::global::CStrId*>(g_unk_7101d4b418))
                AssignShared(self->played, fn_7100013734(AsAnimation(asset)));
            else
                AssignShared(self->played, fn_7100006560(AsBlendSpace(asset)));
            if (UnkBlendStream13* values = self->blend_values) {
                if (UnkBlendSpaceRead13* blend_space = AsBlendSpace1D(self->played.get()))
                    fn_7100007320(blend_space, values);
            }
            transformer->vf_0x40(self->played, blend->time.value, blend->time.unit, blend->bone_mask_id);
            transformer->field_0x21 = (flags.bits & 4) != 0;
        } else {
            self->played.reset();
        }
        self->field_0xa8 = segment->field_0x10;
    } else {
        self->played.reset();
        self->field_0xa8 = 0;
    }
}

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
    UnkAssetResRef ref;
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
                          UnkMadeShared(fn_7100013734(AsAsset(self->source->asset))).Get());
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
