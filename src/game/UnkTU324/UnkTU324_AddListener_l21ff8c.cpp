// Unit 324 of tools/tu_map.py: a media instance adds a listener (an object and a function) to its list at
// +0x720 under the lock at +0x960, unless the same pair is already listed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <nn/os.h>

#include "base/UnkDefaultAllocator.h"
#include "base/global/CRntVector.h"
#include "types.h"

// A listed callback, copied field by field.
struct UnkListener_l21ff8c {
    void* object;
    void (*fn)();

    UnkListener_l21ff8c(const UnkListener_l21ff8c& o) : object(o.object), fn(o.fn) {}

    bool operator==(const UnkListener_l21ff8c& o) const { return fn == o.fn && object == o.object; }
};

struct UnkMedia_l21ff8c {
    u8 pad_0x0[0x720];
    base::global::CRntVector<UnkListener_l21ff8c> listeners;  // 0x720
    u8 pad_0x748[0x218];
    nn::os::MutexType lock;  // 0x960
};
static_assert(__builtin_offsetof(UnkMedia_l21ff8c, lock) == 0x960, "UnkMedia_l21ff8c layout");

// The listed pair equal to `listener`, or the end of the list.
static inline UnkListener_l21ff8c* Find(base::global::CRntVector<UnkListener_l21ff8c>& list,
                                        const UnkListener_l21ff8c& listener) {
    for (u32 i = 0; i < list.count; ++i)
        if (list.data[i] == listener)
            return &list.data[i];
    return &list.data[list.count];
}

void fn_710021ff8c(void* obj, void* pair) {
    auto* self = static_cast<UnkMedia_l21ff8c*>(obj);
    const auto& listener = *static_cast<const UnkListener_l21ff8c*>(pair);
    fn_710006691c(&self->lock);
    base::global::CRntVector<UnkListener_l21ff8c>& list = self->listeners;
    if (Find(list, listener) == &list.data[list.count])
        list.PushBackCopy(listener);
    fn_7100066920(&self->lock);
}
