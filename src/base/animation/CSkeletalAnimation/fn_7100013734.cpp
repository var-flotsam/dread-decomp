// The base::animation::CSkeletalAnimation unit: makes a playback of an animation resource, taken from the
// unit's block pool and given back by its owner's deleter.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include <functional>
#include <memory>

#include "base/UnkAssetResRef.h"
#include "base/UnkBlockArrayPool.h"
#include "base/animation/UnkAnimInstanceMaker.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/UnkBoundFunction.h"
#include "game/operator_new.h"
#include "types.h"

// The unit's copy of libc++'s std::__throw_bad_function_call, which CSkeletalAnimation_Create_l013484.cpp defines.
namespace unit21 {
[[noreturn]] void __throw_bad_function_call() asm("fn_7100014160");
}  // namespace unit21
#if defined(__clang__) && __clang_major__ <= 9
namespace std {
inline namespace __1 {
namespace __function {
template <>
inline void __value_func<void(UnkSharedFnPointee2*)>::operator()(UnkSharedFnPointee2*&& playback) const {
    if (!__f_)
        unit21::__throw_bad_function_call();
    (*__f_)(static_cast<UnkSharedFnPointee2*&&>(playback));
}
}  // namespace __function
}  // namespace __1
}  // namespace std
#endif

using base::reflection::ReflectedObject;

extern UnkBlockArrayPool g_unk_7101d4d418;
extern f32 g_unk_7101647568;

// The playback object (base::animation::CSkeletalAnimation): a counted resource, a rate and the step the
// resource's length gives.
struct UnkPlayback_l013734 {  // vtable g_unk_7101a19380
    virtual ~UnkPlayback_l013734();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual f32 GetLength();  // 0x38

    UnkAssetResRef resource;  // 0x8
    f32 rate = 1.0f;          // 0x10
    f32 step = 0.0f;          // 0x14
    u32 field_0x18 = 0;       // 0x18
};

// What the deleter keeps: the pool the playback goes back to.
struct UnkPlaybackRelease_l013734 {
    UnkBlockArrayPool* pool;
};
extern char g_unk_7101a19410[];  // the vtable of the deleter's callable

// Takes a playback from the pool (while it allows), owned by a pointer that gives it back.
static inline UnkAnimInstancePtr NewPlayback(UnkBlockArrayPool* pool) {
    void* memory = nullptr;
    if (pool->count != 0) {
        --pool->count;
        memory = BlockFreeList_Pop(reinterpret_cast<UnkVoicePool_b56*>(&pool->list));
    }
    auto* playback = new (memory) UnkPlayback_l013734;
    UnkAnimInstancePtr made;
    made.reset(reinterpret_cast<UnkSharedFnPointee2*>(playback));
    new (&made.get_deleter()) UnkFunctionMembers<g_unk_7101a19410, UnkPlaybackRelease_l013734>({pool});
    return made;
}

// A counted reference to the resource when it is an animation, else an empty one.
static inline UnkAssetResRef AsAnimation(base::core::CAsset* resource) {
    UnkAssetResRef ref;
    if (resource && fn_710009d50c(reinterpret_cast<ReflectedObject*>(resource)->refl_GetDynamicClass(),
                                  fn_710000430c())) {
        ++resource->ref_count;
        ref.ptr = resource;
    }
    return ref;
}

static inline UnkPlayback_l013734* Get(const UnkAnimInstancePtr& playback) {
    return reinterpret_cast<UnkPlayback_l013734*>(playback.get());
}

UnkAnimInstancePtr fn_7100013734(const UnkAssetResRef& asset) {
    UnkAnimInstancePtr playback;
    if (asset.ptr) {
        playback = NewPlayback(&g_unk_7101d4d418);
        Get(playback)->resource = AsAnimation(asset.ptr);
        UnkPlayback_l013734* created = Get(playback);
        Get(playback)->step = created->GetLength() / (g_unk_7101647568 * created->rate);
    }
    return playback;
}
