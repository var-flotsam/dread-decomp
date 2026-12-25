// Unit 2543: reads a behaviour node from a runtime file: its class id, its field values and its
// children, recursively.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "types.h"
#include "base/animation/CBlendSpaceResource.h"
#include "base/core/CBaseObject.h"
#include "base/global/CRntFile.h"
#include "base/global/CRntVector.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkClassGetters.h"
#include "game/UnkTU83.h"
#include "reflected/behaviortree/CBehavior.h"

extern s32 g_unk_71727bca10;

// One field descriptor of a node's class (0xb0 bytes).
struct UnkNodeField {
    u8 pad_0x0[0xb0];
};

// The class of a node: its field descriptors by id.
struct UnkNodeClass {
    u8 pad_0x0[0xe8];
    UnkNodeField* fields;  // 0xe8
    u64* ids;              // 0xf0
    u32 count;             // 0xf8

    UnkNodeField* Find(u64 id) {
        for (u32 i = 0; i < count; ++i) {
            if (ids[i] == id) {
                return &fields[i];
            }
        }
        return &fields[count];
    }
};

struct UnkNode_ldb40dc {
    virtual UnkNodeClass* GetClass();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void AddChild(UnkNode_ldb40dc* child);

    // The descriptor of the field with this id in the node's class, or null.
    UnkNodeField* FindField(u64 id) {
        UnkNodeClass* cls = GetClass();
        UnkNodeField* field = cls->Find(id);
        return field == &cls->fields[cls->count] ? nullptr : field;
    }
};

// A registered type: the constructor and size of the objects it builds.
struct UnkTypeEntry {
    virtual const base::reflection::CType* GetType();
    u8 pad_0x8[0x10];
    u64 size;                    // 0x18
    u8 pad_0x20[0x8];
    void (*construct)(void* obj);  // 0x28
};

UnkNode_ldb40dc* fn_7100db40dc(base::global::CRntFile* file) {
    u64 typeId;
    s32 fieldCount;
    CRntFile_Read(file, &typeId, 8, 1);
    CRntFile_Read(file, &fieldCount, 4, 1);

    u64 key = typeId;
    UnkTypeEntry* entry = (UnkTypeEntry*)fn_71000a5118(g_unk_7101d4c8d0, &key);
    if (entry != nullptr) {
        const base::reflection::CType* type = entry->GetType();
        if (!fn_710009d50c(type, (const base::reflection::CType*)fn_7100096100())) {
            entry = nullptr;
        }
    }

    UnkNode_ldb40dc* node = nullptr;
    if (fn_710009d50c((const base::reflection::CType*)entry,
                      (const base::reflection::CType*)behaviortree::CBehavior::refl_GetClass()) &&
        entry->construct != nullptr) {
        node = (UnkNode_ldb40dc*)GetDefaultAllocator()->Allocate(entry->size, 8, 4);
        if (node != nullptr) {
            entry->construct(node);
        }
    }

    ++g_unk_71727bca10;
    for (s32 i = 0; i < fieldCount; ++i) {
        u64 fieldId;
        CRntFile_Read(file, &fieldId, 8, 1);
        fn_7100023d2c(node, node->FindField(fieldId), file);
    }

    s32 childCount;
    CRntFile_Read(file, &childCount, 4, 1);
    for (s32 i = 0; i < childCount; ++i) {
        node->AddChild(fn_7100db40dc(file));
    }
    --g_unk_71727bca10;
    return node;
}
