// CPackSetManager unit: reads the pack set table from an opened file: for each set, its name and the paths it
// lists. Each set becomes a node of the owner's chained hash map, holding the indices of its paths in
// the owner's path array (a path is added there the first time it is seen).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkResPathVec.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntDictionary.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkTU67.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CRntVector;

struct UnkOpenedFile;

// The opened table file: its contents and their size.
struct UnkPackSetTableFile {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual const u8* Data();  // vf_0x28
    virtual s64 Size();        // vf_0x30
};

// A cursor over the file's contents.
struct UnkTableReader {
    UnkPackSetTableFile* file;
    const u8* cur;
    const u8* end;

    bool ReadS32(s32& out) {
        bool ok = cur + 4 <= end;
        s32 value = 0;
        if (ok) {
            value = *reinterpret_cast<const s32*>(cur);
            cur += 4;
        }
        out = value;
        return ok;
    }
};

// Copies `size` bytes from the reader into `out`; false when fewer are left.
bool fn_71000812ac(UnkTableReader* reader, char* out, s64 size);
// Sets up the map's storage: `buckets` buckets and a pool of `nodes` nodes.
void fn_710008c020(char* map, u32 buckets, u32 nodes);

// The path array: PushBack with its growth out of line (fn_7100018450).
struct UnkPathList_l08badc : UnkResPathVec {
    void Append(const CFilePathStrId& path) {
        u32 size = count;
        u32 new_capacity = capacity;
        if (new_capacity <= size && step != 0)
            new_capacity = (size / step + 1) * step;
        if ((s32)size >= (s32)new_capacity)
            for (;;) {
            }
        fn_7100018450(this, new_capacity);
        new (&data[count]) CFilePathStrId(path);
        ++count;
    }
};

using UnkPathSets = base::global::CRntDictionary<CFilePathStrId, CRntVector<u32>>;

struct UnkPathSetTable : UnkPathSets {
    u8 pad_0x48[0x40];
    UnkPathList_l08badc paths;  // 0x88

    // Adds an empty list under `key`.
    TNode* Add(const CFilePathStrId& key) {
        TNode** bucket = nullptr;
        if (buckets.count != 0) {
            u32 index = key.Hash() % buckets.capacity;
            bucket = buckets.data + index;
        }
        TNode* old = *bucket;
        auto* node = static_cast<TNode*>(allocator->Allocate(sizeof(TNode), 8, flags));
        if (node)
            new (node) TNode{key, CRntVector<u32>(3), nullptr, nullptr, nullptr};
        node->bucket_next = old;
        *bucket = node;
        if (!first)
            first = node;
        else if (last) {
            node->Prev() = last;
            last->Next() = node;
        }
        last = node;
        ++count;
        return node;
    }

    // The index of `path` in the path array, appending it when it is not there yet.
    s32 FindOrAddPath(const CFilePathStrId& path) {
        s32 n = paths.count;
        s32 i = 0;
        bool found = false;
        s32 index = 0;
        while (!found && i < n) {
            found = fn_710008c174(reinterpret_cast<CRntVector<UnkPathIdMember>*>(&paths), i)->data == path.data;
            if (found)
                index = i;
            else
                ++i;
        }
        if (!found) {
            index = n;
            paths.Append(path);
        }
        return index;
    }
};

bool fn_710008badc(UnkPathSetTable* self, UnkOpenedFile* opened) {
    UnkPackSetTableFile* file = reinterpret_cast<UnkPackSetTableFile*>(opened);
    UnkTableReader reader;
    reader.file = file;
    reader.cur = file->Data();
    reader.end = reader.cur + file->Size();
    reader.cur += 8;  // past the header
    s32 set_count;
    bool ok = reader.ReadS32(set_count);
    fn_710008c020(reinterpret_cast<char*>(self), set_count, set_count);
    char name[256];
    for (s32 i = 0; ok && i < set_count; ++i) {
        s32 length;
        ok = reader.ReadS32(length) && fn_71000812ac(&reader, name, length);
        name[length] = '\0';
        CFilePathStrId set_name(name, true);
        s32 path_count;
        reader.ReadS32(path_count);
        UnkPathSets::TNode* node = self->Add(set_name);
        node->value.Reserve(path_count);
        for (s32 j = 0; ok && j < path_count; ++j) {
            ok = reader.ReadS32(length) && fn_71000812ac(&reader, name, length);
            name[length] = '\0';
            CFilePathStrId path(name, true);
            node->value.PushBack(self->FindOrAddPath(path));
        }
    }
    return ok;
}
