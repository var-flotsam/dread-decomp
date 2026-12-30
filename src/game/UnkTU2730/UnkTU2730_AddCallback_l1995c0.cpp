// Unit 2730 (tools/tu_map.py): registers a callback with the callback registry unless the same one (object and
// function) is already listed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkRegistryCallbackEqual.h"
#include "base/global/CRntVector.h"
#include "game/UnkTU2730.h"
#include "types.h"

struct UnkCallbackRegistry_l1995c0 {
    u8 pad_0x0[0x30];
    base::global::CRntVector<UnkRegistryCallback> callbacks;  // 0x30
};

// The listed entry equal to `entry`, or the end of the list.
static inline UnkRegistryCallback* Find(base::global::CRntVector<UnkRegistryCallback>& list,
                                        const UnkRegistryCallback& entry) {
    for (u32 i = 0; i < list.count; ++i)
        if (IsSameCallback(&list.data[i], entry))
            return &list.data[i];
    return &list.data[list.count];
}

void fn_71011995c0(void* owner, const UnkCallback_kr& callback) {
    auto* self = static_cast<UnkCallbackRegistry_l1995c0*>(owner);
    const auto& entry = reinterpret_cast<const UnkRegistryCallback&>(callback);
    base::global::CRntVector<UnkRegistryCallback>& list = self->callbacks;
    if (Find(list, entry) != &list.data[list.count])
        return;
    list.PushBackCopy(entry);
}
