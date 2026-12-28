#pragma once

// Getters of guarded function-local statics that are templates in the original: their guard and object are
// weak, so both are reached through the GOT, and the object's destructor is passed to __cxa_atexit
// (base/UnkAtExit.h). G is a tag naming one instantiation (tools/gen_statics.py); UnkReflStatic<G> gives its
// constants.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.

#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/global/timeline/TLayers.h"
#include "base/reflection/PropertyBlackboardIds.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTimelineCalls.h"

namespace base::reflection {

template <class G>
struct UnkReflStatic;

// An attribute key (e.g. "Description"): name, value type, its targets (a small mask, 0x2 in most keys;
// AttributeKey in ReflectedAttributes.h says what the name rests on).
template <class G>
const AttributeKey& refl_GetAttrKey() {
    static AttributeKey s_key(base::global::CStrId(UnkReflStatic<G>::name, true), UnkReflStatic<G>::type(),
                              UnkReflStatic<G>::targets);
    return s_key;
}

// The same for a key whose value goes into its element's digest (AttributeKey::hashed).
struct HashedAttributeKey : AttributeKey {
    HashedAttributeKey(const base::global::CStrId& name, const CType* type, u32 targets)
        : AttributeKey(name, type, targets) {
        hashed = true;
    }
};

template <class G>
const AttributeKey& refl_GetHashedAttrKey() {
    static HashedAttributeKey s_key(base::global::CStrId(UnkReflStatic<G>::name, true), UnkReflStatic<G>::type(),
                                    UnkReflStatic<G>::targets);
    return s_key;
}

// A string id built once from a literal.
template <class G>
const base::global::CStrId& refl_GetStaticStrId() {
    static base::global::CStrId s_id(UnkReflStatic<G>::name, true);
    return s_id;
}

// A string id copied once from a global one.
template <class G>
const base::global::CStrId& refl_GetStaticStrIdCopy() {
    static base::global::CStrId s_id(UnkReflStatic<G>::source());
    return s_id;
}

// A typed lookup by a static name: find(owner, name) returns an object, kept only if is_a(its class, type())
// holds (an actor's component by its name: fn_710023341c and fn_710023348c, the finds seen, search the
// actor's map at +0xa0).
template <class G>
ReflectedObject* refl_FindTyped(void* owner) {
    static base::global::CStrId s_name(UnkReflStatic<G>::name, true);
    ReflectedObject* obj = UnkReflStatic<G>::find(owner, s_name);
    return obj && UnkReflStatic<G>::is_a(obj->refl_GetDynamicClass(), UnkReflStatic<G>::type()) ? obj : nullptr;
}

// The same with a class whose descriptor has internal linkage elsewhere (reached directly, not
// through the GOT): init() is its getter, called for the initialisation only.
template <class G>
ReflectedObject* refl_FindTypedHidden(void* owner) {
    using S = UnkReflStatic<G>;
    static base::global::CStrId s_name(S::name, true);
    ReflectedObject* obj = S::find(owner, s_name);
    if (!obj)
        return nullptr;
    const CClass* cls = obj->refl_GetDynamicClass();
    S::init();
    return S::is_a(cls, &S::type) ? obj : nullptr;
}

// A list that items register themselves in (allocation flags 0xf, not the default 0x3e).
struct UnkReflRegistry {
    base::global::CRntVector<void*> items;

    explicit UnkReflRegistry(u32 flags) : items(flags) {}
    ~UnkReflRegistry();
};

template <class G>
UnkReflRegistry& refl_GetRegistry() {
    static UnkReflRegistry s_registry(UnkReflStatic<G>::flags);
    return s_registry;
}

template <class G>
void refl_Register(void* item) {
    refl_GetRegistry<G>().items.PushBack(item);
}

}  // namespace base::reflection

// refl_Register<UnkRefl_fn_71004fd2cc> (src/reflection_statics/, flags 0xf): adds a property object to its
// registry. InitPropertyEx's callers pass it as add_to_registry, but none of their objects is added: their
// slot 2 returns false (game/UnkTUProperty.h).
void fn_71004fd2cc(void* item);

namespace base::reflection {

// What registers itself: its name is virtual slot 0x28.
struct UnkReflRegistryItem {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual const base::global::CStrId& vf_0x28();
};

// Fills a PropertyBlackboardIds from a registry (UnkReflStatic<G>::Registry names its
// refl_Register): one blackboard id per registered item, constructed from the item and the table's
// name, and the item's name as its key.
// UnkReflStatic<G>::grow(&values, n) resizes both arrays; construct(value, item, name) builds a
// value. The key is copied as raw bytes, then its string referenced: the original reloads
// `count` after the copy on both paths, which only an untyped copy gives.
template <class G>
bool refl_InitPropertyBlackboardIds(PropertyBlackboardIds* self, const base::global::CStrId& name) {
    using S = UnkReflStatic<G>;
    self->name = name;
    UnkReflRegistry& registry = refl_GetRegistry<typename S::Registry>();
    for (void **p = registry.items.data, **e = p + registry.items.count; p != e; ++p) {
        UnkReflRegistryItem* item = static_cast<UnkReflRegistryItem*>(*p);
        const base::global::CStrId& key = item->vf_0x28();
        if (self->ids.count == self->ids.capacity)
            S::grow(&self->ids.values, self->ids.count + self->ids.step);
        base::global::CStrId* k = &self->ids.keys[self->ids.count];
        __builtin_memcpy(k, &key, sizeof(*k));
        if (&g_string_pool->empty != k->data)
            ++k->data->ref_count;
        S::construct(&self->ids.values[self->ids.count], item, name);
        ++self->ids.count;
    }
    self->initialized = true;
    return true;
}

// A word passed by address. It holds no type id, for all its name: the uses are an animation request's flags
// and a mask of timeline layers.
struct UnkReflTypeIdArg {
    u32 id;
    u32 unk_0x4;
};

}  // namespace base::reflection

bool CAnimationComponent_SendActionToTrack(void* target, u64 action, u64 track,
                                           base::reflection::UnkReflTypeIdArg* flags, const void* blend_time, const void* start_time,
                                           base::reflection::UnkReflTypeIdArg* layers);

namespace base::reflection {

// Asks an animation component to play the action whose name hashes to `action` on the track whose name hashes
// to `track` ("FullBody" in the calls read), with the request's flags, blend time and start time and the mask
// of all timeline layers (base/global/timeline/TLayers.h). Game code inlines it (tools/gen_statics.py parses
// the callers).
inline bool refl_SendActionToTrack(void* target, u64 action, u64 track, u32 flags, const void* blend_time,
                                   const void* start_time) {
    UnkReflTypeIdArg request_flags;
    request_flags.id = flags;
    UnkReflTypeIdArg layers;
    layers.id = base::global::timeline::AllLayers().bits;
    return CAnimationComponent_SendActionToTrack(target, action, track, &request_flags, blend_time, start_time,
                                                 &layers);
}

// Calls fn_7100a2cb7c on the timeline component at +0x2e8 of a context (at UnkReflStatic<G>::offset of
// `self`), if there is one: starts the action UnkReflStatic<G>::key() names on all timeline layers, at once
// (delay -1), or queued while the component's table is locked.
template <class G>
void refl_StartTimelineAction(void* self) {
    char* ctx = *reinterpret_cast<char**>(static_cast<char*>(self) + UnkReflStatic<G>::offset);
    void* target = *reinterpret_cast<void**>(ctx + 0x2e8);
    if (target) {
        UnkReflTypeIdArg arg;
        arg.id = base::global::timeline::AllLayers().bits;
        fn_7100a2cb7c(static_cast<UnkTimelineComponent*>(target), static_cast<const u64*>(UnkReflStatic<G>::key()),
                      &arg.id, false, -1.0f);
    }
}

// One string id of the game manager's id table (game/UnkGameManagerIdTable.h), at
// UnkReflStatic<G>::offset in it.
template <class G>
void* refl_GetSingletonPart() {
    return reinterpret_cast<char*>(&GameManagerIdTable()) + UnkReflStatic<G>::offset;
}

}  // namespace base::reflection
