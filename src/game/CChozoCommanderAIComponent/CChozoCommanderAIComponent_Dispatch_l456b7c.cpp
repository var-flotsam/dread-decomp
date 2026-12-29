// Unit 665 (CChozoCommanderAIComponent's neighbours): sends a message to every listener (newest first),
// dropping those that report it handled, then applies the queued removals and additions.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/DeferredSet.h"
#include "base/UnkPooledStrId.h"
#include "base/global/CRntVector.h"
#include "game/CChozoCommanderAIComponent.h"
#include "game/UnkIdList_l457274.h"
#include "types.h"

struct UnkMsg_l457274 {
    u32 field_0x0;
    base::UnkPooledStrId<g_string_pool> id;  // 0x8
    UnkIdList_l457274 ids;                      // 0x10
};
static_assert(sizeof(UnkMsg_l457274) == 0x38, "UnkMsg_l457274 layout");

struct UnkMsgHandler_l457274 {
    void* context;
    u32 (*fn)(void* context, UnkMsg_l457274 msg);
};

u32 fn_7100457274(UnkMsgHandler_l457274* handler, const UnkMsg_l457274& msg);

struct UnkListener_l456b7c {
    void* field_0x0;
    UnkMsgHandler_l457274 handler;  // 0x8
};

struct UnkDispatcher_l456b7c;

// The listeners' GrowAt.
UnkListener_l456b7c** fn_7100457124(UnkDispatcher_l456b7c* self, u32 index);

// Removes the element at `index` by moving the last one into its place.
static inline void EraseUnordered(base::global::CRntVector<UnkListener_l456b7c*>& list, u32 index) {
    u32 last = list.count - 1;
    if (last > index)
        list.data[index] = list.data[last];
    list.count = last;
}

// Removes `listener` from `list`, if it is there, by moving the last one into its place.
static inline void RemoveUnordered(base::global::CRntVector<UnkListener_l456b7c*>& list,
                                   UnkListener_l456b7c* const& listener) {
    u32 count = list.count;
    UnkListener_l456b7c** entry = list.data;
    for (u64 i = 0; count != i; ++i, ++entry) {
        if (*entry == listener) {
            u32 last = count - 1;
            if (last > static_cast<u32>(i))
                *entry = list.data[last];
            list.count = last;
            return;
        }
    }
}

void fn_7100456b7c(void* callbacks, const UnkMlogMessage_b42a1* message) {
    auto* self = static_cast<base::DeferredSet<UnkListener_l456b7c>*>(callbacks);
    const auto& msg = *reinterpret_cast<const UnkMsg_l457274*>(message);
    self->locked = true;
    for (s32 i = self->items.count - 1; i >= 0; --i) {
        UnkListener_l456b7c* listener = *fn_7100457124(reinterpret_cast<UnkDispatcher_l456b7c*>(self), i);
        if (fn_7100457274(&listener->handler, UnkMsg_l457274(msg))) {
            listener->field_0x0 = nullptr;
            if (self->items.count > static_cast<u32>(i))
                EraseUnordered(self->items, i);
        }
    }
    self->locked = false;

    for (UnkListener_l456b7c* const& listener : self->pending_remove)
        RemoveUnordered(self->items, listener);
    self->pending_remove.Clear();

    for (UnkListener_l456b7c* listener : self->pending_add)
        self->items.PushBack(listener);
    self->pending_add.Clear();
}
