// msapi::res::CProgramResource's unit: rewrites every pointer inside a loaded program block from one base address to
// another. A null base stands for offsets from the start of the block.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkCache;

struct UnkProgramName_l1b0050 {
    const char* name;
    s32 id;  // 0x8
};

struct UnkShaderCode_l1b0050 {
    u32 size;
    const void* data;  // 0x8
};

struct UnkProgramCode_l1b0050 {
    UnkShaderCode_l1b0050 stage_2;
    UnkShaderCode_l1b0050 stage_0;  // 0x10
    UnkShaderCode_l1b0050 stage_1;  // 0x20
};

struct UnkVariantCode_l1b0050 {
    u32 mask;
    u32 value;
    UnkProgramCode_l1b0050* program;  // 0x8
};

template <class T>
struct UnkLink_l1b0050 {
    T* object;
    UnkLink_l1b0050* next;
};

struct UnkProgramSource_l1b0050 {
    u8 pad_0x0[0x8];
    UnkLink_l1b0050<UnkProgramCode_l1b0050>* programs;  // 0x8
    UnkLink_l1b0050<UnkVariantCode_l1b0050>* variants;  // 0x10
    UnkProgramCode_l1b0050* default_program;            // 0x18
    UnkLink_l1b0050<UnkProgramName_l1b0050>* names_2;   // 0x20
    UnkLink_l1b0050<UnkProgramName_l1b0050>* names_0;   // 0x28
    UnkLink_l1b0050<UnkProgramName_l1b0050>* names_1;   // 0x30
    UnkLink_l1b0050<UnkProgramName_l1b0050>* blocks;    // 0x38
};

struct UnkProgramResource_l1b05f4 {
    u8 pad_0x0[0x10];
    UnkProgramSource_l1b0050* source;  // 0x10
};

// Makes a pointer that is still written for the block at `from` point into the present block.
template <class T>
inline void ResolvePointer_l1b05f4(T*& pointer, const void* from, const void* block) {
    if (pointer && from != block)
        pointer = reinterpret_cast<T*>(reinterpret_cast<u8*>(pointer) +
                                       (static_cast<const u8*>(block) - static_cast<const u8*>(from)));
}

// Moves a pointer into the block at `from` to the same place in the block at `to`.
template <class T>
inline void RebasePointer_l1b05f4(T*& pointer, const void* from, const void* to) {
    if (pointer && from != to)
        pointer = reinterpret_cast<T*>(reinterpret_cast<u64>(pointer) + reinterpret_cast<u64>(to) -
                                       reinterpret_cast<u64>(from));
}

inline void RebaseObject_l1b05f4(UnkProgramCode_l1b0050* program, const void* from, const void* to) {
    RebasePointer_l1b05f4(program->stage_2.data, from, to);
    RebasePointer_l1b05f4(program->stage_0.data, from, to);
    RebasePointer_l1b05f4(program->stage_1.data, from, to);
}

inline void RebaseObject_l1b05f4(UnkVariantCode_l1b0050* variant, const void* from, const void* to) {
    RebasePointer_l1b05f4(variant->program, from, to);
}

inline void RebaseObject_l1b05f4(UnkProgramName_l1b0050* name, const void* from, const void* to) {
    RebasePointer_l1b05f4(name->name, from, to);
}

// Walks a list whose links still hold addresses in the block at `from`, while the block itself is at `block`.
template <class T>
struct UnkLinkRebaser_l1b05f4 {
    UnkLink_l1b0050<T>*& cursor;
    const void* from;
    const void* block;
    const void* to;

    UnkLinkRebaser_l1b05f4(UnkLink_l1b0050<T>*& cursor, const void* from, const void* block, const void* to)
        : cursor(cursor), from(from), block(block), to(to) {}

    void RebaseNext() {
        ResolvePointer_l1b05f4(cursor, from, block);
        ResolvePointer_l1b05f4(cursor->object, from, block);
        UnkLink_l1b0050<T>* link = cursor;
        T* object = link->object;
        RebasePointer_l1b05f4(link->object, block, to);
        cursor = link->next;
        RebasePointer_l1b05f4(link->next, from, to);
        RebaseObject_l1b05f4(object, from, to);
    }
};

bool fn_71001b05f4(UnkCache* resource, void* from, void* to) {
    UnkProgramResource_l1b05f4* self = reinterpret_cast<UnkProgramResource_l1b05f4*>(resource);
    const void* block = self->source;
    if (!block)
        return false;

    auto* program = self->source->programs;
    UnkLinkRebaser_l1b05f4<UnkProgramCode_l1b0050> programs(program, from, block, to);
    while (program)
        programs.RebaseNext();
    RebasePointer_l1b05f4(self->source->programs, from, to);

    auto* variant = self->source->variants;
    UnkLinkRebaser_l1b05f4<UnkVariantCode_l1b0050> variants(variant, from, block, to);
    while (variant)
        variants.RebaseNext();
    RebasePointer_l1b05f4(self->source->variants, from, to);

    RebasePointer_l1b05f4(self->source->default_program, from, to);

    auto* name_2 = self->source->names_2;
    UnkLinkRebaser_l1b05f4<UnkProgramName_l1b0050> names_2(name_2, from, block, to);
    while (name_2)
        names_2.RebaseNext();
    RebasePointer_l1b05f4(self->source->names_2, from, to);

    auto* name_0 = self->source->names_0;
    UnkLinkRebaser_l1b05f4<UnkProgramName_l1b0050> names_0(name_0, from, block, to);
    while (name_0)
        names_0.RebaseNext();
    RebasePointer_l1b05f4(self->source->names_0, from, to);

    auto* name_1 = self->source->names_1;
    UnkLinkRebaser_l1b05f4<UnkProgramName_l1b0050> names_1(name_1, from, block, to);
    while (name_1)
        names_1.RebaseNext();
    RebasePointer_l1b05f4(self->source->names_1, from, to);

    auto* block_name = self->source->blocks;
    UnkLinkRebaser_l1b05f4<UnkProgramName_l1b0050> blocks(block_name, from, block, to);
    while (block_name)
        blocks.RebaseNext();
    RebasePointer_l1b05f4(self->source->blocks, from, to);
    return true;
}
