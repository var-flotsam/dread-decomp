// CCollisionComponent unit (tools/tu_map.py unit 1319): loads the collision file at a path: per named
// group it reads the records into the record array, then the group nodes. Names and layouts are placeholders.
#include <new>

#include "base/UnkHashStream.h"
#include "base/UnkStrIdPathPair.h"
#include "base/UnkStrPair.h"
#include "base/file/CThreadSafeDevice.h"
#include "base/global/CRntFile.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkTU56.h"
#include "types.h"

struct UnkCollisionComponentOwner;
struct UnkColliderNode;

UnkCollisionRecord fn_7100d45fd8(UnkCollisionComponentOwner* self, base::global::CRntFile* file, bool flag);
void fn_710086697c(UnkCollisionComponentOwner* self, base::global::CRntFile* stream,
                   base::global::CRntVector<UnkCollisionRecord>* records, base::global::CRntVector<UnkColliderNode*>* groups);

// Appends a moved record, growing the array to the next multiple of its step first.
static void AppendRecord(base::global::CRntVector<UnkCollisionRecord>* v, UnkCollisionRecord&& record) {
    u32 n = v->count;
    u32 old_capacity = v->capacity;
    u32 new_capacity = old_capacity;
    if (old_capacity <= n && v->step != 0)
        new_capacity = (n / v->step + 1) * v->step;
    if ((s32)n >= (s32)new_capacity)
        for (;;) {
        }
    UnkCollisionRecord* p;
    if (old_capacity < new_capacity) {
        v->Reserve(new_capacity);
        n = v->count;
    }
    p = v->data;
    new (&p[n]) UnkCollisionRecord(static_cast<UnkCollisionRecord&&>(record));
    ++v->count;
}

void fn_7100860830(UnkCollisionComponentOwner* self, const char* path, base::global::CRntVector<UnkCollisionRecord>* records,
                   bool flag, base::global::CRntVector<UnkColliderNode*>* groups) {
    if (path == nullptr || path[0] == 0)
        return;
    base::global::CRntFile file;
    fn_710007be8c(&file, 0x16, nullptr);
    bool opened;
    {
        UnkStrPair_0x10 s;
        fn_710008d680(&s, path);
        {
            base::global::CRntString mode("rb");
            opened = fn_710007c1ac(reinterpret_cast<UnkFileReader*>(&file), &s, &mode);
        }
        fn_710008d8e8(reinterpret_cast<UnkStrIdPathPair*>(&s));
    }
    if (opened) {
        CRntFile_Seek(&file, 8, 0);
        u32 groupCount = 0;
        CRntFile_Read(&file, &groupCount, 4, 1);
        for (u32 g = 0; g < groupCount; ++g) {
            const char* name;
            CRntFile_ReadCString(&file, &name);
            u32 recordCount = 0;
            CRntFile_Read(&file, &recordCount, 4, 1);
            for (u32 i = 0; i < recordCount; ++i) {
                UnkCollisionRecord record = fn_7100d45fd8(self, &file, flag);
                AppendRecord(records, static_cast<UnkCollisionRecord&&>(record));
            }
            if (file.position < file.size) {
                u32 nodeCount = 0;
                CRntFile_Read(&file, &nodeCount, 4, 1);
                if (groups != nullptr) {
                    for (u32 k = 0; k < nodeCount; ++k)
                        fn_710086697c(self, &file, records, groups);
                }
            }
        }
        fn_710007c144(&file);
    }
    fn_710007c0e4(&file);
}
