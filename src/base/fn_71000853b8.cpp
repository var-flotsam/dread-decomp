// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkHashMap.h"
#include "base/UnkTrivialKey.h"
#include "base/file/CFileCacheDevice.h"
#include "base/file/UnkFlaggedFileCacheSet.h"
char** fn_7100085afc(char* set, u32 index);
void fn_7100085478(char* set);
struct UnkTag_71000853b8;
template <> struct base::UnkChainedSetTraits<UnkTag_71000853b8> {
    static char** bucket(char* self, u32 i) { return fn_7100085afc(self, i); }
};
void fn_71000853b8(char* self) {
    UnkFlaggedFileCacheSet* holder = reinterpret_cast<UnkFlaggedFileCacheSet*>(self);
    char* set = reinterpret_cast<char*>(&holder->set);
    base::refl_ChainedSetClear<UnkTag_71000853b8, UnkTrivialKey, 0x10>(set);
    holder->field_0x0 = false;
    fn_7100085478(set);
}
