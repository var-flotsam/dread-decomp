// SCameraRailNode's unit (tools/tu_map.py): copy-constructs a cached (index, node) value from
// another, which owns its pair (state 1) or refers to an index and a node (state 2); either way
// the copy owns its own.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "game/SCameraRailNode.h"
#include "game/UnkCallbackSet_7101a20950.h"
#include "types.h"

struct UnkCameraRailNode_c08704 {
    UnkCameraRailNode_c08704(const UnkCameraRailNode_c08704& other)
        : vtable(g_unk_7101aa2888 + 0x10), field_0x8(other.field_0x8), field_0xc(other.field_0xc),
          field_0x10(other.field_0x10), set(other.set) {}
    void* vtable;
    u32 field_0x8;
    u32 field_0xc;
    u32 field_0x10;
    UnkCallbackSet_7101a20950 set;
};

struct UnkCameraRailValue_c08704 {
    struct Value {
        u32 index;
        UnkCameraRailNode_c08704 node;

        Value(u32 i, const UnkCameraRailNode_c08704& n) : index(i), node(n) {}
    };
    struct Ref {
        const u32* index;
        const UnkCameraRailNode_c08704* node;
    };
    alignas(8) u8 storage[sizeof(Value)];
    u32 state;
};

// CLEANUP(steering): disable_tail_calls: the shared assignment of the callbacks is called, not jumped to
__attribute__((disable_tail_calls)) void fn_7100c08704(UnkCameraRailValue_c08704* self,
                                                       const UnkCameraRailValue_c08704* other) {
    self->state = 0;
    if (other->state == 1) {
        self->state = 1;
        auto* from = reinterpret_cast<const UnkCameraRailValue_c08704::Value*>(other->storage);
        new (self->storage) UnkCameraRailValue_c08704::Value(from->index, from->node);
    } else if (other->state == 2) {
        self->state = 1;
        UnkCameraRailValue_c08704::Ref ref = *reinterpret_cast<const UnkCameraRailValue_c08704::Ref*>(other->storage);
        new (self->storage) UnkCameraRailValue_c08704::Value(*ref.index, *ref.node);
    }
}
