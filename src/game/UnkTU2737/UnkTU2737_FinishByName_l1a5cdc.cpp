// UnkTU2737 (unit 2737): finishes every object with a given name and drops the waiting ones with that name.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "game/UnkListPair_71011a50cc.h"
#include "game/UnkObj_71011a50cc.h"
#include "game/UnkTU2737.h"

struct UnkScheduler_b0253;
struct UnkTimed_b0253;

const char* fn_7101073c20(UnkTimed_b0253* object);

using base::global::CRntString;

using Node = base::UnkSList<UnkListTag_71011a50cc>::Node;

static inline UnkTimed_b0253* ObjectOf(Node* node) {
    return reinterpret_cast<UnkTimed_b0253*>(node->value);
}

void fn_71011a5cdc(UnkObj_71011a50cc* scheduler, const CRntString& string) {
    UnkListPair_71011a50cc* self = reinterpret_cast<UnkListPair_71011a50cc*>(scheduler);
    const CRntString* name = &string;
    for (Node* n = self->field_0x0.head; n; n = n->next) {
        if (CRntString_EqualsCString(name, fn_7101073c20(ObjectOf(n))))
            fn_71011a5958(reinterpret_cast<UnkScheduler_b0253*>(self), ObjectOf(n));
    }
    Node* node = self->field_0x30.head;
    while (node) {
        if (CRntString_EqualsCString(name, fn_7101073c20(ObjectOf(node)))) {
            // Unlink the matching node, found again from the head.
            Node* prev = nullptr;
            Node* cur = self->field_0x30.head;
            Node* next;
            Node* last = nullptr;
            for (;;) {
                if (!cur)
                    return;
                prev = last;
                next = cur->next;
                if (cur == node)
                    break;
                last = cur;
                cur = next;
            }
            if (prev) {
                prev->next = next;
                if (self->field_0x30.tail == node)
                    self->field_0x30.tail = prev;
            } else {
                self->field_0x30.head = next;
            }
            if (--self->field_0x30.count == 0) {
                self->field_0x30.head = nullptr;
                self->field_0x30.tail = nullptr;
            }
            self->field_0x30.allocator->Free(node);
            node = next;
        } else {
            node = node->next;
        }
    }
}
