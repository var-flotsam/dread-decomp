// Unit 2543: loads a behavior tree's file into a new node of the registry of loaded paths: the node is appended
// to the registry's list, then the file's parameters go to the "Params" section of the node's blackboard, each
// by the letter its name starts with, and the tree's nodes under the node. Returns the node, or null when the
// file cannot be opened.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../game_aca57c/UnkBufferString.h"
#include "base/UnkHashStream.h"
#include "base/UnkStrIdPathPair.h"
#include "base/UnkStrPair.h"
#include "base/file/CThreadSafeDevice.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntFile.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "base/math/Vector3.h"
#include "base/reflection/ReflectedAttributes.h"
#include "game/CAbilityShinespark.h"
#include "game/CBlackboard.h"
#include "game/UnkGameManagerIdTable.h"
#include "game/UnkTU56.h"
#include "game/UnkTypedValue.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntFile;
using base::global::CRntString;
using base::global::CStrId;
using base::math::CVector3D;
using base::math::Vector3;
using base::reflection::CType;

struct UnkEnumType;
UnkEnumType* fn_710009ffd4();  // base::global::TRntString256's type

struct UnkNode_ldb40dc;
UnkNode_ldb40dc* fn_7100db40dc(CRntFile* file);  // reads a tree's node with its children

// A loaded path: its blackboard and its behavior tree.
struct UnkPathNode_ldb3b28 {
    CFilePathStrId path;
    s32 refs;  // 0x8
    u8 pad_0xc[4];
    u8 board[0xf0];  // 0x10
    u8 pad_0x100[0x88];
    UnkNode_ldb40dc* root;  // 0x188
    u8 pad_0x190[0x10];
    UnkPathNode_ldb3b28* next;  // 0x1a0

    UnkPathNode_ldb3b28() asm("fn_7100db44f8");
};
static_assert(__builtin_offsetof(UnkPathNode_ldb3b28, root) == 0x188, "UnkPathNode_ldb3b28 layout");
static_assert(sizeof(UnkPathNode_ldb3b28) == 0x1a8, "UnkPathNode_ldb3b28 layout");

// The registry: a list of nodes, each from its allocator.
struct UnkPathRegistry_ldb3b28 {
    void* vtable;
    u32 count;
    UnkPathNode_ldb3b28* head;
    UnkPathNode_ldb3b28* tail;
    base::IAllocator* allocator;
    u32 flags;

    // Appends a new node.
    UnkPathNode_ldb3b28* Add() {
        void* memory = allocator->Allocate(sizeof(UnkPathNode_ldb3b28), 8, flags);
        UnkPathNode_ldb3b28* node = static_cast<UnkPathNode_ldb3b28*>(memory);
        if (node)
            new (node) UnkPathNode_ldb3b28;
        if (count == 0) {
            head = node;
            tail = node;
            count = 1;
        } else {
            tail->next = node;
            node->next = nullptr;
            tail = node;
            ++count;
        }
        return node;
    }
};

struct UnkTreeFile_ldb3b28 : CRntFile {
    UnkTreeFile_ldb3b28() { fn_710007be8c(this, 4, nullptr); }
    ~UnkTreeFile_ldb3b28() { fn_710007c0e4(this); }

    bool Open(const CFilePathStrId* path) {
        UnkStrPair_0x10 pair;
        fn_710008d2ec(&pair, path);
        bool opened;
        {
            CRntString mode("rb");
            opened = fn_710007c1ac(reinterpret_cast<UnkFileReader*>(this), &pair, &mode);
        }
        fn_710008d8e8(reinterpret_cast<UnkStrIdPathPair*>(&pair));
        return opened;
    }

    template <class T>
    void Read(T* out) {
        CRntFile_Read(this, out, sizeof(T), 1);
    }
};

// Stores a value in a blackboard's section.
static inline void Store_ldb3b28(CBlackboard::CSection* section, CStrId& name, const CType* type, void* value) {
    UnkTypedValue typed = {type, value};
    fn_7100332c80(section, reinterpret_cast<UnkPropertyName*>(&name), &typed);
}

// Stores a text there, as a string with inline storage.
static inline void StoreText_ldb3b28(CBlackboard::CSection* section, CStrId& name, const char* text) {
    UnkTypedValue typed;
    UnkBufferString<0x100, g_inline_string_256_allocator_vtable> value(text);
    typed.type = reinterpret_cast<const CType*>(fn_710009ffd4());
    typed.value = &value;
    fn_7100332c80(section, reinterpret_cast<UnkPropertyName*>(&name), &typed);
}

UnkPathNode_ldb3b28* fn_7100db3b28(UnkPathRegistry_ldb3b28* self, const CFilePathStrId* path) {
    UnkPathNode_ldb3b28* node = self->Add();
    node->path = *path;
    node->refs = 0;

    UnkTreeFile_ldb3b28 file;
    if (!file.Open(path))
        return nullptr;

    const char* text;
    s32 count;
    CRntFile_Seek(&file, 8, 0);
    file.Read(&count);
    CBlackboard::CSection* section =
        fn_71010472e0(reinterpret_cast<CBlackboard*>(node->board), GameManagerIdTable().field_0x1b58);
    for (s32 i = 0; i < count; ++i) {
        CRntFile_ReadCString(&file, &text);
        CStrId name(text, true);
        switch (text[0]) {
        case 's':
        case 'e': {
            char buffer[0x200];
            fn_710007ca94(&file, buffer);
            StoreText_ldb3b28(section, name, buffer);
            break;
        }
        case 'u': {
            u32 raw;
            file.Read(&raw);
            s32 value = raw;
            Store_ldb3b28(section, name, base::reflection::ValueType<s32>(), &value);
            break;
        }
        case 'b': {
            bool value;
            file.Read(&value);
            Store_ldb3b28(section, name, base::reflection::ValueType<bool>(), &value);
            break;
        }
        case 'f': {
            f32 value;
            file.Read(&value);
            Store_ldb3b28(section, name, base::reflection::ValueType<f32>(), &value);
            break;
        }
        case 'i': {
            s32 value;
            file.Read(&value);
            Store_ldb3b28(section, name, base::reflection::ValueType<s32>(), &value);
            break;
        }
        case 'v': {
            Vector3 value(0.0f, 0.0f, 0.0f);
            file.Read(&value);
            Store_ldb3b28(section, name, base::reflection::ValueType<CVector3D>(), &value);
            break;
        }
        default:
            break;
        }
    }
    node->root = fn_7100db40dc(&file);
    return node;
}
