// Unit 235 (msapi::res::CModelResource): moves the pointers in the model block's linked lists, and in the data
// each list entry refers to, from one base address to another.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"

struct UnkSAlphaPointers;
struct UnkNode_71001ae374;

template <class T>
struct UnkRelocEntry_71001ad4fc {
    T* data;                         // 0x0
    UnkRelocEntry_71001ad4fc* next;  // 0x8
};

struct UnkTrack_71001ad4fc {
    u8 pad_0x0[0x18];
    u8* field_0x18;  // 0x18
};

struct UnkMeshPart_71001ad4fc {
    u8 pad_0x0[0x10];
    u8* field_0x10;  // 0x10
};

struct UnkMesh_71001ad4fc {
    u8 pad_0x0[0x50];
    u8* field_0x50;  // 0x50
    u8* field_0x58;  // 0x58
    u8 pad_0x60[0x8];
    UnkRelocEntry_71001ad4fc<UnkMeshPart_71001ad4fc>* parts;  // 0x68
};

struct UnkTriple_71001ad4fc {
    u8* field_0x0;   // 0x0
    u8* field_0x8;   // 0x8
    u8* field_0x10;  // 0x10
};

struct UnkSingle_71001ad4fc {
    u8* field_0x0;  // 0x0
};

struct UnkSkeleton_71001ad4fc {
    u8 pad_0x0[0x8];
    UnkRelocEntry_71001ad4fc<UnkTriple_71001ad4fc>* field_0x8;  // 0x8
    UnkRelocEntry_71001ad4fc<u8>* field_0x10;                   // 0x10
};

struct UnkBlock_71001ad4fc {
    u8 pad_0x0[0x8];
    UnkRelocEntry_71001ad4fc<UnkTrack_71001ad4fc>* field_0x8;    // 0x8
    UnkRelocEntry_71001ad4fc<UnkTrack_71001ad4fc>* field_0x10;   // 0x10
    UnkRelocEntry_71001ad4fc<UnkMesh_71001ad4fc>* field_0x18;    // 0x18
    UnkRelocEntry_71001ad4fc<UnkSAlphaPointers>* field_0x20;     // 0x20
    UnkRelocEntry_71001ad4fc<UnkTriple_71001ad4fc>* field_0x28;  // 0x28
    UnkRelocEntry_71001ad4fc<UnkSingle_71001ad4fc>* field_0x30;  // 0x30
    UnkRelocEntry_71001ad4fc<u8>* field_0x38;                    // 0x38
    UnkSkeleton_71001ad4fc* field_0x40;                          // 0x40
    UnkRelocEntry_71001ad4fc<UnkSingle_71001ad4fc>* field_0x48;  // 0x48
    UnkRelocEntry_71001ad4fc<UnkNode_71001ae374>* field_0x50;    // 0x50
};

// The same block as its lists alone: the skeleton is read through this view once its pointer has been moved.
struct UnkBlockLists_71001ad4fc {
    u64 lists[8];
    UnkSkeleton_71001ad4fc* skeleton;  // 0x40
};

struct UnkOwner_71001ad4fc {
    UnkBlock_71001ad4fc* block;  // 0x0: where the block is now
};

struct UnkHolder_b0231;

void fn_71001a8c38(UnkSAlphaPointers* self, u8* oldBase, u8* current, u8* newBase);
void fn_71001ae374(UnkOwner_71001ad4fc* self, UnkNode_71001ae374* node, u8* from, u8* to);

// Makes the pointer stored at a location usable while the block is still at `current`; a null pointer stays null.
static inline void Resolve(u64 location, u8* from, u8* current) {
    u64& address = *reinterpret_cast<u64*>(location);
    const u64 value = address;
    if (from == current || value == 0)
        return;
    address = reinterpret_cast<u64>(reinterpret_cast<u8*>(value) + (current - from));
}

// The same for a pointer the caller has tested already.
static inline void ResolveNonNull(u64 location, u8* from, u8* current) {
    if (from == current)
        return;
    u8*& pointer = *reinterpret_cast<u8**>(location);
    pointer += current - from;
}

// Where what `pointer` refers to lies while the block is at `current`.
template <class T>
static inline T* Moved(T* pointer, u8* from, u8* current) {
    return reinterpret_cast<T*>(reinterpret_cast<u8*>(pointer) + (current - from));
}

// Stores the pointer at a location as it will be once the block is at `to`.
static inline void Rebase(u64 location, u8* from, u8* to) {
    u64& address = *reinterpret_cast<u64*>(location);
    const u64 value = address;
    if (from == to || value == 0)
        return;
    address = value + (to - from);
}

bool fn_71001ad4fc(UnkHolder_b0231* holder, u8* from, u8* to) {
    auto* self = reinterpret_cast<UnkOwner_71001ad4fc*>(holder);
    UnkBlock_71001ad4fc* block = self->block;
    if (!block)
        return false;

    u8* const current = reinterpret_cast<u8*>(block);

    UnkRelocEntry_71001ad4fc<UnkTrack_71001ad4fc>* first = block->field_0x8;
    while (first) {
        ResolveNonNull(reinterpret_cast<u64>(&first), from, current);
        Resolve(reinterpret_cast<u64>(&first->data), from, current);
        UnkRelocEntry_71001ad4fc<UnkTrack_71001ad4fc>* entry = first;
        UnkTrack_71001ad4fc* track = entry->data;
        Rebase(reinterpret_cast<u64>(&entry->data), current, to);
        first = entry->next;
        Rebase(reinterpret_cast<u64>(&entry->next), from, to);
        Rebase(reinterpret_cast<u64>(&track->field_0x18), from, to);
    }
    Rebase(reinterpret_cast<u64>(&self->block->field_0x8), from, to);

    UnkRelocEntry_71001ad4fc<UnkTrack_71001ad4fc>* second = self->block->field_0x10;
    while (second) {
        ResolveNonNull(reinterpret_cast<u64>(&second), from, current);
        Resolve(reinterpret_cast<u64>(&second->data), from, current);
        UnkRelocEntry_71001ad4fc<UnkTrack_71001ad4fc>* entry = second;
        UnkTrack_71001ad4fc* track = entry->data;
        Rebase(reinterpret_cast<u64>(&entry->data), current, to);
        second = entry->next;
        Rebase(reinterpret_cast<u64>(&entry->next), from, to);
        Rebase(reinterpret_cast<u64>(&track->field_0x18), from, to);
    }
    Rebase(reinterpret_cast<u64>(&self->block->field_0x10), from, to);

    UnkRelocEntry_71001ad4fc<UnkMesh_71001ad4fc>* meshes = self->block->field_0x18;
    while (meshes) {
        ResolveNonNull(reinterpret_cast<u64>(&meshes), from, current);
        Resolve(reinterpret_cast<u64>(&meshes->data), from, current);
        UnkRelocEntry_71001ad4fc<UnkMesh_71001ad4fc>* entry = meshes;
        UnkMesh_71001ad4fc* mesh = entry->data;
        Rebase(reinterpret_cast<u64>(&entry->data), current, to);
        meshes = entry->next;
        Rebase(reinterpret_cast<u64>(&entry->next), from, to);
        Rebase(reinterpret_cast<u64>(&mesh->field_0x50), from, to);
        Rebase(reinterpret_cast<u64>(&mesh->field_0x58), from, to);
        UnkRelocEntry_71001ad4fc<UnkMeshPart_71001ad4fc>* parts = mesh->parts;
        while (parts) {
            Resolve(reinterpret_cast<u64>(&parts), from, current);
            Resolve(reinterpret_cast<u64>(&parts->data), from, current);
            UnkRelocEntry_71001ad4fc<UnkMeshPart_71001ad4fc>* partEntry = parts;
            UnkMeshPart_71001ad4fc* part = partEntry->data;
            Rebase(reinterpret_cast<u64>(&partEntry->data), current, to);
            parts = partEntry->next;
            Rebase(reinterpret_cast<u64>(&partEntry->next), from, to);
            Rebase(reinterpret_cast<u64>(&part->field_0x10), from, to);
        }
        Rebase(reinterpret_cast<u64>(&mesh->parts), from, to);
    }
    Rebase(reinterpret_cast<u64>(&self->block->field_0x18), from, to);

    UnkRelocEntry_71001ad4fc<UnkSAlphaPointers>* materials = self->block->field_0x20;
    while (materials) {
        ResolveNonNull(reinterpret_cast<u64>(&materials), from, current);
        Resolve(reinterpret_cast<u64>(&materials->data), from, current);
        UnkRelocEntry_71001ad4fc<UnkSAlphaPointers>* entry = materials;
        UnkSAlphaPointers* material = entry->data;
        Rebase(reinterpret_cast<u64>(&entry->data), current, to);
        materials = entry->next;
        Rebase(reinterpret_cast<u64>(&entry->next), from, to);
        fn_71001a8c38(material, from, current, to);
    }
    Rebase(reinterpret_cast<u64>(&self->block->field_0x20), from, to);

    UnkRelocEntry_71001ad4fc<UnkTriple_71001ad4fc>* fifth = self->block->field_0x28;
    while (fifth) {
        ResolveNonNull(reinterpret_cast<u64>(&fifth), from, current);
        Resolve(reinterpret_cast<u64>(&fifth->data), from, current);
        UnkRelocEntry_71001ad4fc<UnkTriple_71001ad4fc>* entry = fifth;
        UnkTriple_71001ad4fc* data = entry->data;
        Rebase(reinterpret_cast<u64>(&entry->data), current, to);
        fifth = entry->next;
        Rebase(reinterpret_cast<u64>(&entry->next), from, to);
        Rebase(reinterpret_cast<u64>(&data->field_0x10), from, to);
        Rebase(reinterpret_cast<u64>(&data->field_0x0), from, to);
        Rebase(reinterpret_cast<u64>(&data->field_0x8), from, to);
    }
    Rebase(reinterpret_cast<u64>(&self->block->field_0x28), from, to);

    UnkRelocEntry_71001ad4fc<UnkSingle_71001ad4fc>* sixth = self->block->field_0x30;
    while (sixth) {
        ResolveNonNull(reinterpret_cast<u64>(&sixth), from, current);
        Resolve(reinterpret_cast<u64>(&sixth->data), from, current);
        UnkRelocEntry_71001ad4fc<UnkSingle_71001ad4fc>* entry = sixth;
        UnkSingle_71001ad4fc* data = entry->data;
        Rebase(reinterpret_cast<u64>(&entry->data), current, to);
        sixth = entry->next;
        Rebase(reinterpret_cast<u64>(&entry->next), from, to);
        Rebase(reinterpret_cast<u64>(&data->field_0x0), from, to);
    }
    Rebase(reinterpret_cast<u64>(&self->block->field_0x30), from, to);

    // Nothing reads what these entries refer to, so their data pointers move in one step.
    UnkRelocEntry_71001ad4fc<u8>* seventh = self->block->field_0x38;
    while (seventh) {
        UnkRelocEntry_71001ad4fc<u8>* entry = from == current ? seventh : Moved(seventh, from, current);
        Rebase(reinterpret_cast<u64>(&entry->data), from, to);
        seventh = entry->next;
        Rebase(reinterpret_cast<u64>(&entry->next), from, to);
    }
    Rebase(reinterpret_cast<u64>(&self->block->field_0x38), from, to);

    if (self->block->field_0x40) {
        Rebase(reinterpret_cast<u64>(&self->block->field_0x40), from, current);

        UnkRelocEntry_71001ad4fc<UnkTriple_71001ad4fc>* joints =
            reinterpret_cast<UnkBlockLists_71001ad4fc*>(self->block)->skeleton->field_0x8;
        while (joints) {
            Resolve(reinterpret_cast<u64>(&joints), from, current);
            Resolve(reinterpret_cast<u64>(&joints->data), from, current);
            UnkRelocEntry_71001ad4fc<UnkTriple_71001ad4fc>* entry = joints;
            UnkTriple_71001ad4fc* joint = entry->data;
            Rebase(reinterpret_cast<u64>(&entry->data), current, to);
            joints = entry->next;
            Rebase(reinterpret_cast<u64>(&entry->next), from, to);
            Rebase(reinterpret_cast<u64>(&joint->field_0x0), from, to);
            Rebase(reinterpret_cast<u64>(&joint->field_0x8), from, to);
            Rebase(reinterpret_cast<u64>(&joint->field_0x10), from, to);
        }
        Rebase(reinterpret_cast<u64>(&self->block->field_0x40->field_0x8), from, to);

        UnkRelocEntry_71001ad4fc<u8>* others = self->block->field_0x40->field_0x10;
        while (others) {
            Resolve(reinterpret_cast<u64>(&others), from, current);
            Resolve(reinterpret_cast<u64>(&others->data), from, current);
            UnkRelocEntry_71001ad4fc<u8>* entry = others;
            Rebase(reinterpret_cast<u64>(&entry->data), current, to);
            others = entry->next;
            Rebase(reinterpret_cast<u64>(&entry->next), from, to);
        }
        Rebase(reinterpret_cast<u64>(&self->block->field_0x40->field_0x10), from, to);

        Rebase(reinterpret_cast<u64>(&self->block->field_0x40), current, to);
    }

    UnkRelocEntry_71001ad4fc<UnkSingle_71001ad4fc>* ninth = self->block->field_0x48;
    while (ninth) {
        Resolve(reinterpret_cast<u64>(&ninth), from, current);
        Resolve(reinterpret_cast<u64>(&ninth->data), from, current);
        UnkRelocEntry_71001ad4fc<UnkSingle_71001ad4fc>* entry = ninth;
        UnkSingle_71001ad4fc* data = entry->data;
        Rebase(reinterpret_cast<u64>(&entry->data), current, to);
        ninth = entry->next;
        Rebase(reinterpret_cast<u64>(&entry->next), from, to);
        Rebase(reinterpret_cast<u64>(&data->field_0x0), from, to);
    }
    Rebase(reinterpret_cast<u64>(&self->block->field_0x48), from, to);

    UnkRelocEntry_71001ad4fc<UnkNode_71001ae374>* nodes = self->block->field_0x50;
    while (nodes) {
        Resolve(reinterpret_cast<u64>(&nodes), from, current);
        Resolve(reinterpret_cast<u64>(&nodes->data), from, current);
        UnkRelocEntry_71001ad4fc<UnkNode_71001ae374>* entry = nodes;
        UnkNode_71001ae374* node = entry->data;
        Rebase(reinterpret_cast<u64>(&entry->data), current, to);
        nodes = entry->next;
        Rebase(reinterpret_cast<u64>(&entry->next), from, to);
        fn_71001ae374(self, node, from, to);
    }
    Rebase(reinterpret_cast<u64>(&self->block->field_0x50), from, to);
    return true;
}
