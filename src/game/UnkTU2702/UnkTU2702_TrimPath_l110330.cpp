// Unit 2702 (hint CAIComponent): cuts an AI component's list of path segments from its tail until its length is
// at most `limit`; the last segment cut into is shortened.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkIdKindKey.h"
#include "base/UnkLinkedList.h"
#include "base/global/CRntVector.h"
#include "game/UnkPathList_ovb0146.h"
#include "game/UnkTU2702.h"
#include "types.h"

// A segment as the walk over the list copies it.
struct UnkPathSegCopy_l110330 {
    UnkIdKindKey key;
    f32 start_x;  // 0x4
    f32 start_y;  // 0x8
    f32 end_x;    // 0xc
    f32 end_y;    // 0x10
    f32 length;   // 0x14
    f32 dir_x;    // 0x18
    f32 dir_y;    // 0x1c

    UnkPathSegCopy_l110330(const UnkPathSegCopy_l110330& other)
        : key(other.key),
          start_x(other.start_x),
          start_y(other.start_y),
          end_x(other.end_x),
          end_y(other.end_y),
          length(other.length),
          dir_x(other.dir_x),
          dir_y(other.dir_y) {}

    bool HasKey() const { return key.id != 0xffff && key.kind != 0xff; }
};

struct UnkPathNode_l110330 : UnkPathSegCopy_l110330 {
    UnkPathNode_l110330* next;  // 0x20
};

struct UnkPathBody_l110330 : base::UnkLinkedList<UnkPathNode_l110330> {
    f32 Length() const {
        f32 length = 0.0f;
        for (UnkPathNode_l110330* node = head; node; node = node->next) {
            UnkPathSegCopy_l110330 segment = *node;
            length += segment.length;
        }
        return length;
    }

    // Unlinks `node`, destroys and frees it; nothing happens if it is not in the list.
    void Erase(UnkPathNode_l110330* node) {
        UnkPathNode_l110330* prev = nullptr;
        UnkPathNode_l110330* it = head;
        while (it) {
            UnkPathNode_l110330* cur = it;
            it = it->next;
            if (cur == node) {
                if (prev) {
                    prev->next = it;
                    if (tail == node)
                        tail = prev;
                } else {
                    head = it;
                }
                if (--count == 0) {
                    head = nullptr;
                    tail = nullptr;
                }
                node->~UnkPathNode_l110330();
                allocator->Free(node);
                return;
            }
            prev = cur;
        }
    }
};

struct UnkPathList_l110330 {
    u8 pad_0x0[8];
    UnkPathBody_l110330 body;  // 0x8
};

void fn_7101110330(UnkPathList_ovb0146* self_, f32 limit) {
    UnkPathList_l110330* self = reinterpret_cast<UnkPathList_l110330*>(self_);
    f32 length = self->body.Length();
    bool done = false;
    while (!done && self->body.tail) {
        UnkPathNode_l110330* last = self->body.tail;
        f32 excess = length - limit;
        if (!(excess > 0.0f)) {
            done = true;
        } else if (!last->HasKey() || excess >= last->length) {
            length -= last->length;
            self->body.Erase(last);
        } else {
            last->start_x = excess * last->dir_x + last->start_x;
            last->start_y = excess * last->dir_y + last->start_y;
            last->length -= excess;
            done = true;
        }
    }
}
