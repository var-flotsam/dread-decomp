// The game::logic::collision::CCollider unit: moving a collider (game/logic/collision/UnkCollider188.h) into
// place.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntVector.h"
#include "game/logic/collision/CCollider.h"
#include "game/logic/collision/UnkCollider188.h"
#include "types.h"

struct UnkBroadphaseObject_ld3678c;
void fn_7100d3678c(UnkBroadphaseObject_ld3678c* self, UnkBroadphaseObject_ld3678c* other);

static inline void PushBack(UnkColliderHandlerList* list, void* const& handler) {
    auto* node = static_cast<UnkColliderHandlerNode*>(
        list->allocator->Allocate(sizeof(UnkColliderHandlerNode), 8, list->flags));
    if (node) {
        node->handler = handler;
        node->next = nullptr;
        if (list->count == 0) {
            list->head = node;
            list->tail = node;
            list->count++;
        } else {
            list->tail->next = node;
            node->next = nullptr;
            list->tail = node;
            list->count++;
        }
    }
}

void fn_7100d36688(UnkCollider188* self, UnkCollider188* other) {
    fn_7100d3678c(reinterpret_cast<UnkBroadphaseObject_ld3678c*>(self),
                  reinterpret_cast<UnkBroadphaseObject_ld3678c*>(other));
    self->vtable = g_unk_7101aa85b0 + 0x10;

    // The list is copied node by node, not taken over.
    UnkColliderHandlerList* list = &self->handlers;
    list->vtable = g_unk_7101aa8660 + 0x10;
    list->count = 0;
    list->head = nullptr;
    list->tail = nullptr;
    list->allocator = other->handlers.allocator;
    list->flags = other->handlers.flags;
    for (UnkColliderHandlerNode* node = other->handlers.head; node; node = node->next)
        PushBack(list, node->handler);

    self->shape = other->shape;
    self->owns_shape = other->owns_shape;
    __builtin_memcpy(self->field_0x168, other->field_0x168, sizeof(void*) * other->field_0x164);
    self->field_0x164 = other->field_0x164;
    self->shape = nullptr;
    self->owns_shape = false;
}
