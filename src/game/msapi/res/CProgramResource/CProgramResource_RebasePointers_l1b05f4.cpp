// msapi::res::CProgramResource's unit: rewrites every pointer inside a loaded program block from one base address to
// another. A null base stands for offsets from the start of the block.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkProgramLists_71001b05f4.h"
#include "types.h"

struct UnkCache;

struct UnkProgramResource_l1b05f4 {
    u8 pad_0x0[0x10];
    UnkProgramLists_71001b05f4* source;  // 0x10
};

// Makes a pointer that is still written for the block at `from` point into the present block.
inline void ResolveAddress_l1b05f4(void*& pointer, const void* from, const void* block) {
    if (pointer && from != block)
        pointer = static_cast<u8*>(pointer) + (static_cast<const u8*>(block) - static_cast<const u8*>(from));
}

// Moves a pointer into the block at `from` to the same place in the block at `to`.
template <class T>
inline void RebasePointer_l1b05f4(T*& pointer, const void* from, const void* to) {
    if (pointer && from != to)
        pointer = reinterpret_cast<T*>(const_cast<char*>(static_cast<const char*>(to)) - reinterpret_cast<u64>(from) +
                                       reinterpret_cast<u64>(pointer));
}

inline void RebaseObject_l1b05f4(UnkWordPointers_71001b05f4* program, const void* from, const void* to) {
    RebasePointer_l1b05f4(program->field_0x0.field_0x8, from, to);
    RebasePointer_l1b05f4(program->field_0x10.field_0x8, from, to);
    RebasePointer_l1b05f4(program->field_0x20.field_0x8, from, to);
}

inline void RebaseObject_l1b05f4(UnkMaskedWord_71001b05f4* variant, const void* from, const void* to) {
    RebasePointer_l1b05f4(variant->field_0x8, from, to);
}

inline void RebaseObject_l1b05f4(UnkNamedWord_71001b05f4* name, const void* from, const void* to) {
    RebasePointer_l1b05f4(name->name, from, to);
}

// Walks a list whose links still hold addresses in the block at `from`, while the block itself is at `block`.
template <class T>
struct UnkLinkRebaser_l1b05f4 {
    UnkLink_71001b05f4<T>*& cursor;
    const void* from;
    const void* block;
    const void* to;

    UnkLinkRebaser_l1b05f4(UnkLink_71001b05f4<T>*& cursor, const void* from, const void* block, const void* to)
        : cursor(cursor), from(from), block(block), to(to) {}

    inline void RebaseNext() {
        ResolveAddress_l1b05f4(reinterpret_cast<void*&>(cursor), from, block);
        ResolveAddress_l1b05f4(reinterpret_cast<void*&>(cursor->object), from, block);
        UnkLink_71001b05f4<T>* link = cursor;
        T* object = link->object;
        RebasePointer_l1b05f4(link->object, block, to);
        cursor = link->next;
        RebasePointer_l1b05f4(link->next, from, to);
        RebaseObject_l1b05f4(object, from, to);
    }

    inline void RebaseAll() {
        while (cursor)
            RebaseNext();
    }
};

bool fn_71001b05f4(UnkCache* resource, void* from, void* to) {
    UnkProgramResource_l1b05f4* self = reinterpret_cast<UnkProgramResource_l1b05f4*>(resource);
    const void* block = self->source;
    if (!block)
        return false;

    auto* program = self->source->field_0x8;
    UnkLinkRebaser_l1b05f4<UnkWordPointers_71001b05f4> programs(program, from, block, to);
    programs.RebaseAll();
    RebasePointer_l1b05f4(self->source->field_0x8, from, to);

    auto* variant = self->source->field_0x10;
    UnkLinkRebaser_l1b05f4<UnkMaskedWord_71001b05f4> variants(variant, from, block, to);
    variants.RebaseAll();
    RebasePointer_l1b05f4(self->source->field_0x10, from, to);

    RebasePointer_l1b05f4(self->source->field_0x18, from, to);

    auto* name_2 = self->source->field_0x20;
    UnkLinkRebaser_l1b05f4<UnkNamedWord_71001b05f4> names_2(name_2, from, block, to);
    names_2.RebaseAll();
    RebasePointer_l1b05f4(self->source->field_0x20, from, to);

    auto* name_0 = self->source->field_0x28;
    UnkLinkRebaser_l1b05f4<UnkNamedWord_71001b05f4> names_0(name_0, from, block, to);
    names_0.RebaseAll();
    RebasePointer_l1b05f4(self->source->field_0x28, from, to);

    auto* name_1 = self->source->field_0x30;
    UnkLinkRebaser_l1b05f4<UnkNamedWord_71001b05f4> names_1(name_1, from, block, to);
    names_1.RebaseAll();
    RebasePointer_l1b05f4(self->source->field_0x30, from, to);

    auto* block_name = self->source->field_0x38;
    UnkLinkRebaser_l1b05f4<UnkNamedWord_71001b05f4> blocks(block_name, from, block, to);
    blocks.RebaseAll();
    RebasePointer_l1b05f4(self->source->field_0x38, from, to);
    return true;
}
