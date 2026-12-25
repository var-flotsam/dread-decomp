// CCollisionComponent unit (tools/tu_map.py unit 1319): loads the collision file at a path: per named
// group it reads the records into the record array, then the group nodes.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkHashStream.h"
#include "base/UnkStrIdPathPair.h"
#include "base/UnkStrPair.h"
#include "base/file/CThreadSafeDevice.h"
#include "base/global/CRntFile.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "game/CCollisionComponent.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkTU56.h"
#include "types.h"

using base::global::CStrId;

struct UnkLoader_ld45fd8;
struct UnkCollider_ld45fd8;

// A record as it comes out of the file (src/game/logic/collision/CCollisionImporter defines the
// reader), before it moves into the array as an UnkCollisionRecord.
struct UnkColliderRecord_ld45fd8 {
    CStrId name;                    // 0x0
    CStrId group;                   // 0x8
    CStrId type;                    // 0x10
    u16 field_0x18;                 // 0x18
    u32 field_0x1c;                 // 0x1c
    u32 kind;                       // 0x20
    UnkCollider_ld45fd8* collider;  // 0x28

    UnkColliderRecord_ld45fd8(const CStrId& n, const CStrId& g, const CStrId& t, u32 k, UnkCollider_ld45fd8* c)
        : name(n), group(g), type(t), field_0x18(1), field_0x1c(0), kind(k), collider(c) {}
};
static_assert(sizeof(UnkColliderRecord_ld45fd8) == sizeof(UnkCollisionRecord), "record layout");

UnkColliderRecord_ld45fd8 fn_7100d45fd8(UnkLoader_ld45fd8* self, base::global::CRntFile* stream, bool enabled);
struct UnkCollisionComponentOwner;
void fn_710086697c(UnkCollisionComponentOwner* self, base::global::CRntFile* stream,
                   base::global::CRntVector<UnkCollisionRecord>* records,
                   base::global::CRntVector<UnkColliderNode*>* groups);

void fn_7100860830(UnkCollisionFileReader* self, const char* path,
                   base::global::CRntVector<UnkCollisionRecord>* out, bool a, void* b) {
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
                UnkColliderRecord_ld45fd8 record =
                    fn_7100d45fd8(reinterpret_cast<UnkLoader_ld45fd8*>(self), &file, a);
                out->EmplaceBack(reinterpret_cast<UnkCollisionRecord&&>(record));
            }
            if (file.position < file.size) {
                u32 nodeCount = 0;
                CRntFile_Read(&file, &nodeCount, 4, 1);
                if (b != nullptr) {
                    for (u32 k = 0; k < nodeCount; ++k)
                        fn_710086697c(reinterpret_cast<UnkCollisionComponentOwner*>(self), &file, out,
                                      static_cast<base::global::CRntVector<UnkColliderNode*>*>(b));
                }
            }
        }
        fn_710007c144(&file);
    }
    fn_710007c0e4(&file);
}
