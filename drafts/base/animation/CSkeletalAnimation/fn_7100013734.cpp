// The base::animation::CSkeletalAnimation unit: makes a playback of an animation resource, taken from the
// unit's block pool and given back by its owner's deleter.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

// This unit calls its own copy of libc++'s std::__throw_bad_function_call, at 0x7100014160, so it is
// declared under that address before <functional> defines it.
namespace std {
inline namespace __1 {
[[noreturn]] void __throw_bad_function_call() asm("fn_7100014160");
}  // namespace __1
}  // namespace std

#include <functional>
#include <memory>

#include "base/UnkAssetResRef.h"
#include "base/UnkBlockArrayPool.h"
#include "base/reflection/CClass.h"
#include "base/reflection/UnkClassGetters.h"
#include "base/reflection/UnkReflCast.h"
#include "game/operator_new.h"
#include "types.h"

using base::reflection::ReflectedObject;

extern UnkBlockArrayPool g_unk_7101d4d418;
extern f32 g_unk_7101647568;

// The playback object (base::animation::CSkeletalAnimation): a counted resource, a rate and the step the
// resource's length gives.
struct UnkSharedFnPointee2 {  // vtable g_unk_7101a19380
    virtual ~UnkSharedFnPointee2();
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

using UnkMadeUnique_lc965a0 = std::unique_ptr<UnkSharedFnPointee2, std::function<void(UnkSharedFnPointee2*)>>;

// Takes a playback from the pool (while it allows), owned by a pointer that gives it back.
inline UnkMadeUnique_lc965a0 NewPlayback(UnkBlockArrayPool* pool) {
    void* memory = nullptr;
    if (pool->count != 0) {
        --pool->count;
        memory = BlockFreeList_Pop(reinterpret_cast<UnkVoicePool_b56*>(&pool->list));
    }
    return UnkMadeUnique_lc965a0(new (memory) UnkSharedFnPointee2, [pool](UnkSharedFnPointee2* playback) {
        playback->~UnkSharedFnPointee2();
        BlockFreeList_Push(reinterpret_cast<UnkVoicePool_b56*>(&pool->list),
                           reinterpret_cast<UnkSoundVoice2_b56*>(playback));
        ++pool->count;
    });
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

UnkMadeUnique_lc965a0 fn_7100013734(UnkAssetResRef asset) {
    UnkMadeUnique_lc965a0 playback;
    if (asset.ptr) {
        playback = NewPlayback(&g_unk_7101d4d418);
        playback->resource = AsAnimation(asset.ptr);
        UnkSharedFnPointee2* created = playback.get();
        playback->step = created->GetLength() / (g_unk_7101647568 * created->rate);
    }
    return playback;
}
