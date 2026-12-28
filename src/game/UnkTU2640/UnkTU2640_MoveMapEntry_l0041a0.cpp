// Unit 2640: the move assignment of an iterator value over id maps keyed by string ids. The key is taken
// over; the map receives the other's nodes (fn_7101005fcc) and keeps its own id.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkCollectionIter.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkTU2640.h"
#include "types.h"

using base::global::CStrId;

struct UnkMapNode_ovb0214 {
    CStrId key;
    u8 value[0x30];  // an UnkMapValue_b0213
    UnkMapNode_ovb0214* next;
};

namespace {

// An id map as this file moves it (include/game/UnkIdMap_b0213.h has the shared layout).
struct UnkNamedMapElem_l0041a0 {
    CStrId id;
    base::IAllocator* allocator;  // 0x8
    u32 flags;
    u32 count;
    base::global::CRntVector<UnkMapNode_ovb0214*> buckets;  // 0x18
    UnkMapNode_ovb0214* tail;  // 0x40
    UnkMapNode_ovb0214* head;  // 0x48

    UnkNamedMapElem_l0041a0& operator=(UnkNamedMapElem_l0041a0&& other) {
        if (this != &other) {
            for (UnkMapNode_ovb0214* it = other.head; it; it = it->next)
                fn_7101005fcc(reinterpret_cast<UnkMap_b0213*>(&allocator), &it->key,
                              reinterpret_cast<UnkMapValue_b0213*>(it->value));
        }
        return *this;
    }
};
static_assert(sizeof(UnkNamedMapElem_l0041a0) == 0x50, "UnkNamedMapElem_l0041a0 layout");

}  // namespace

// Moves the (id, map) pair `src` holds or refers to into the one `dst` holds or refers to.
void* fn_71010041a0(void* dst, void* src) {
    using V = base::UnkIterValue<UnkNamedMapElem_l0041a0, CStrId>;
    V* self = static_cast<V*>(dst);
    V* other = static_cast<V*>(src);
    if (other->state == 1) {
        self->Index().ReleaseAndTake(other->value.index);
        self->Element() = static_cast<UnkNamedMapElem_l0041a0&&>(other->value.element);
    } else if (other->state == 2) {
        CStrId& key = *const_cast<CStrId*>(other->ref.index);
        self->Index().ReleaseAndTake(key);
        UnkNamedMapElem_l0041a0& from = *other->ref.element;
        self->Element() = static_cast<UnkNamedMapElem_l0041a0&&>(from);
    }
    return self;
}
