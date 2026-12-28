// Unit 2666 (lua bindings): resolves the reflected path named by the string on top of the Lua stack
// and pushes the value it names.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "../../../lib/lua/lua.h"
#include "../../../lib/lua/lauxlib.h"
#include "base/ErasedValueVector.h"
#include "base/UnkResolvedValue.h"
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/global/StrIdInline.h"
#include "base/reflection.h"
#include "game/UnkReflValueArg.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;
using base::global::StrIdBase;

struct UnkReflPath_ovb0106;
struct UnkTypedPair_A6_b72;

void ConstructValueArrayFromSeparatedText(ErasedValueVector* self, const CRntString* text);
s32 fn_7100fbde70(void* state, UnkTypedPair_A6_b72* value, s32 arg0, s32 arg1);

namespace {

// The array the text of a path is split into; the constructing function fills every member.
struct UnkPathValues : ErasedValueVector {
    UnkReflPath_ovb0106* AsPath() { return reinterpret_cast<UnkReflPath_ovb0106*>(this); }

    ~UnkPathValues() {
        if (data) {
            for (u64 i = 0; i < count; ++i) {
                ErasedValue& v = data[i];
                if (v.type) {
                    v.type->m_destroy(&v);
                    v.type = nullptr;
                }
            }
            count = 0;
            allocator->Free(data);
            capacity = 0;
        }
    }
};

}  // namespace

static inline UnkPathValues SplitPath(const CStrId& name) {
    UnkPathValues path;
    ++name.data->reads;
    ConstructValueArrayFromSeparatedText(&path, &name.data->string);
    return path;
}

s32 fn_7101095fb0(lua_State* L) {
    CStrId name;
    if (!lua_isstring(L, -1))
        return 0;
    {
        // Built as the base id, which releases nothing: `name` takes over its reference.
        StrIdBase text(luaL_checklstring(L, -1, nullptr), true);
        name.Reset();
        name.data = text.data;
    }
    UnkResolvedValue resolved = fn_7100ad7cc0(SplitPath(name).AsPath());
    if (!resolved.value.type)
        return 0;
    UnkReflValueArg arg;
    fn_71000a1710(&arg, &resolved.value);
    return fn_7100fbde70(L, reinterpret_cast<UnkTypedPair_A6_b72*>(&arg), resolved.value.by_reference, 0);
}
