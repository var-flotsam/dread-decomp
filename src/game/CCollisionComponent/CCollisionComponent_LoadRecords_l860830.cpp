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
#include "game/CCollisionComponent.h"
#include "game/UnkBlock_7100d45fd8.h"
#include "game/UnkCollisionRecord.h"
#include "game/UnkTU56.h"
#include "types.h"

struct UnkLoader_ld45fd8;

static_assert(sizeof(UnkBlock_7100d45fd8) == sizeof(UnkCollisionRecord), "record layout");

// A record as it comes out of the file (src/game/logic/collision/CCollisionImporter defines the
// reader), before it moves into the array as an UnkCollisionRecord.
UnkBlock_7100d45fd8 fn_7100d45fd8(UnkLoader_ld45fd8* self, base::global::CRntFile* stream, bool enabled);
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
                UnkBlock_7100d45fd8 record =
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
