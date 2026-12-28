// Unit 236 (msapi::res::CParticleSystemResource): moves the pointers in the resource block's six linked
// lists, and in the data their entries refer to, from one base address to another.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "game/UnkBlockRelocation.h"
#include "types.h"

struct UnkSAlphaPointers;
struct UnkRelocNode;

// An entry of one of the block's lists.
template <class T>
struct UnkEntry_71001aee74 {
    T* data;                    // 0x0
    UnkEntry_71001aee74* next;  // 0x8
};

struct UnkEmitter_71001aee74 {
    u8 pad_0x0[0x78];
    UnkEntry_71001aee74<u8>* field_0x78;  // 0x78
    UnkEntry_71001aee74<u8>* field_0x80;  // 0x80
};

struct Unk20_71001aee74 {
    u8 pad_0x0[0x8];
    u8* field_0x8;  // 0x8
};

struct Unk28_71001aee74 {
    u8 pad_0x0[0x48];
    u8* field_0x48;  // 0x48
};

struct Unk38_71001aee74 {
    u8* field_0x0;  // 0x0
};

struct UnkBlock_71001aee74 {
    u8 pad_0x0[0x10];
    UnkEntry_71001aee74<UnkEmitter_71001aee74>* emitters;  // 0x10
    UnkEntry_71001aee74<UnkSAlphaPointers>* materials;     // 0x18
    UnkEntry_71001aee74<Unk20_71001aee74>* field_0x20;     // 0x20
    UnkEntry_71001aee74<Unk28_71001aee74>* field_0x28;     // 0x28
    UnkEntry_71001aee74<UnkRelocNode>* systems;    // 0x30
    UnkEntry_71001aee74<Unk38_71001aee74>* field_0x38;     // 0x38
};

struct UnkOwner_71001aee74 {
    UnkBlock_71001aee74* block;  // 0x0
};

void fn_71001a8c38(UnkSAlphaPointers* self, u8* oldBase, u8* current, u8* newBase);
void fn_71001af824(char** buffer, UnkRelocNode* node, const char* oldBase, const char* newBase);

// Makes the pointer stored at a location usable while the block is still at `current`.
static inline void Resolve(u64 location, u8* from, u8* current) {
    u64& address = *reinterpret_cast<u64*>(location);
    const u64 value = address;
    if (from == current || value == 0)
        return;
    address = reinterpret_cast<u64>(reinterpret_cast<u8*>(value) + (current - from));
}

// The same for a list's cursor, which is not null.
static inline void ResolveCursor(u64 location, u8* from, u8* current) {
    u64& address = *reinterpret_cast<u64*>(location);
    if (from != current)
        address = reinterpret_cast<u64>(reinterpret_cast<u8*>(address) + (current - from));
}

// The address at a location, usable where the block is now.
static inline void ResolveNode(u64 location, u8* from, u8* current) {
    u64& address = *reinterpret_cast<u64*>(location);
    u8* const value = reinterpret_cast<u8*>(address);
    address = reinterpret_cast<u64>(from == current ? value : value + (current - from));
}

// Moves the pointers of the entry at `cursor`, whose data needs nothing else, and steps to the next one.
static inline void RelocateNode(UnkEntry_71001aee74<u8>*& cursor, u8* current, u8* from, u8* to) {
    ResolveNode(reinterpret_cast<u64>(&cursor), from, current);
    UnkEntry_71001aee74<u8>* entry = cursor;
    RebasePointer(entry->data, from, to);
    cursor = entry->next;
    RebasePointer(entry->next, from, to);
}

bool fn_71001aee74(UnkOwner_71001aee74* self, u8* from, u8* to) {
    UnkBlock_71001aee74* block = self->block;
    if (!block)
        return false;
    u8* const current = reinterpret_cast<u8*>(block);

    UnkEntry_71001aee74<UnkEmitter_71001aee74>* emitters = block->emitters;
    while (emitters) {
        ResolveCursor(reinterpret_cast<u64>(&emitters), from, current);
        Resolve(reinterpret_cast<u64>(&emitters->data), from, current);
        UnkEntry_71001aee74<UnkEmitter_71001aee74>* entry = emitters;
        UnkEmitter_71001aee74* data = entry->data;
        RebasePointer(entry->data, current, to);
        emitters = entry->next;
        RebasePointer(entry->next, from, to);

        UnkEntry_71001aee74<u8>* node = data->field_0x78;
        while (node)
            RelocateNode(node, current, from, to);
        RebasePointer(data->field_0x78, from, to);

        node = data->field_0x80;
        while (node)
            RelocateNode(node, current, from, to);
        RebasePointer(data->field_0x80, from, to);
    }
    RebasePointer(self->block->emitters, from, to);

    UnkEntry_71001aee74<UnkSAlphaPointers>* materials = self->block->materials;
    while (materials) {
        Resolve(reinterpret_cast<u64>(&materials), from, current);
        Resolve(reinterpret_cast<u64>(&materials->data), from, current);
        UnkEntry_71001aee74<UnkSAlphaPointers>* entry = materials;
        UnkSAlphaPointers* data = entry->data;
        RebasePointer(entry->data, current, to);
        materials = entry->next;
        RebasePointer(entry->next, from, to);
        fn_71001a8c38(data, from, current, to);
    }
    RebasePointer(self->block->materials, from, to);

    UnkEntry_71001aee74<Unk20_71001aee74>* list_0x20 = self->block->field_0x20;
    while (list_0x20) {
        Resolve(reinterpret_cast<u64>(&list_0x20), from, current);
        Resolve(reinterpret_cast<u64>(&list_0x20->data), from, current);
        UnkEntry_71001aee74<Unk20_71001aee74>* entry = list_0x20;
        Unk20_71001aee74* data = entry->data;
        RebasePointer(entry->data, current, to);
        list_0x20 = entry->next;
        RebasePointer(entry->next, from, to);
        RebasePointer(data->field_0x8, from, to);
    }
    RebasePointer(self->block->field_0x20, from, to);

    UnkEntry_71001aee74<Unk28_71001aee74>* list_0x28 = self->block->field_0x28;
    while (list_0x28) {
        Resolve(reinterpret_cast<u64>(&list_0x28), from, current);
        Resolve(reinterpret_cast<u64>(&list_0x28->data), from, current);
        UnkEntry_71001aee74<Unk28_71001aee74>* entry = list_0x28;
        Unk28_71001aee74* data = entry->data;
        RebasePointer(entry->data, current, to);
        list_0x28 = entry->next;
        RebasePointer(entry->next, from, to);
        RebasePointer(data->field_0x48, from, to);
    }
    RebasePointer(self->block->field_0x28, from, to);

    UnkEntry_71001aee74<UnkRelocNode>* systems = self->block->systems;
    while (systems) {
        Resolve(reinterpret_cast<u64>(&systems), from, current);
        Resolve(reinterpret_cast<u64>(&systems->data), from, current);
        UnkEntry_71001aee74<UnkRelocNode>* entry = systems;
        UnkRelocNode* data = entry->data;
        RebasePointer(entry->data, current, to);
        systems = entry->next;
        RebasePointer(entry->next, from, to);
        fn_71001af824(reinterpret_cast<char**>(&self->block), data, reinterpret_cast<const char*>(from),
                      reinterpret_cast<const char*>(to));
    }
    RebasePointer(self->block->systems, from, to);

    UnkEntry_71001aee74<Unk38_71001aee74>* list_0x38 = self->block->field_0x38;
    while (list_0x38) {
        Resolve(reinterpret_cast<u64>(&list_0x38), from, current);
        Resolve(reinterpret_cast<u64>(&list_0x38->data), from, current);
        UnkEntry_71001aee74<Unk38_71001aee74>* entry = list_0x38;
        Unk38_71001aee74* data = entry->data;
        RebasePointer(entry->data, current, to);
        list_0x38 = entry->next;
        RebasePointer(entry->next, from, to);
        RebasePointer(data->field_0x0, from, to);
    }
    RebasePointer(self->block->field_0x38, from, to);
    return true;
}
