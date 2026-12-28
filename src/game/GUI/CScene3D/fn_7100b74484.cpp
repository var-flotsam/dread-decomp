// Getters that return a typed value (a string id, reflected by fn_7100009658): built from a
// string member of the holder's object (four string members), or empty.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/global/CRntString.h"
#include "base/global/CStrId.h"
#include "base/reflection/ReflectedAttributes.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkBuiltId.h"
#include "types.h"

using base::global::CRntString;
using base::global::CStrId;
using base::reflection::CType;
using base::reflection::UnkReflValue;

struct UnkHolder_b74484 {
    u8 unk_0x0[0x8];
    char* object;
};

template <u32 Offset>
static inline UnkReflValue GetId(const UnkHolder_b74484* holder) {
    UnkBuiltId id(*reinterpret_cast<const CRntString*>(holder->object + Offset));
    const CType* type = base::reflection::ValueType<CStrId>();  // refl_GetType<base::global::CStrId>
    UnkReflValue result;
    result.data = nullptr;
    result.type = nullptr;
    result.alloc_flags = 2;
    fn_71000a18d4(&result, type, &id.id, false);
    return result;
}

UnkReflValue CScene3D_InvokeGetter_CameraPathAnimation(void* self, const UnkHolder_b74484* holder) { return GetId<0xe18>(holder); }
UnkReflValue CScene3D_InvokeGetter_CameraTargetNode(void* self, const UnkHolder_b74484* holder) { return GetId<0x2e0>(holder); }
UnkReflValue CScene3D_InvokeGetter_GUIScene(void* self, const UnkHolder_b74484* holder) { return GetId<0x288>(holder); }
UnkReflValue CText_InvokeGetter_TextAlignment(void* self, const UnkHolder_b74484* holder) { return GetId<0x1c0>(holder); }
// The same getter in other GUI units, at their own offsets.
UnkReflValue CDisplayObject_InvokeGetter_ClickableAreaShapeID(void* self, const UnkHolder_b74484* holder) { return GetId<0x150>(holder); }
UnkReflValue CLabel_InvokeGetter_EmbeddedSpritesSuffix(void* self, const UnkHolder_b74484* holder) { return GetId<0x268>(holder); }
UnkReflValue CModel3D_InvokeGetter_InlineDefModelPath(void* self, const UnkHolder_b74484* holder) { return GetId<0x1b0>(holder); }
UnkReflValue CModel3D_InvokeGetter_InlineDefAnimPath(void* self, const UnkHolder_b74484* holder) { return GetId<0x1e0>(holder); }

// An empty id (the pool is created first if there is none yet), released like CStrId.
struct UnkReleasedEmptyStrId {
    union {
        CStrId id;
    };

    UnkReleasedEmptyStrId() {
        id.data = nullptr;
        if (!g_string_pool)
            base::global::EnsureStringPool();
        id.data = &g_string_pool->empty;
    }
    ~UnkReleasedEmptyStrId() { id.~CStrId(); }
};

// Two getters that return an empty string id as a typed value.
__attribute__((always_inline)) static inline UnkReflValue GetEmptyId() {
    UnkReleasedEmptyStrId id;
    const CType* type = base::reflection::ValueType<CStrId>();  // refl_GetType<base::global::CStrId>
    UnkReflValue result;
    result.data = nullptr;
    result.type = nullptr;
    result.alloc_flags = 2;
    fn_71000a18d4(&result, type, &id.id, false);
    return result;
}

UnkReflValue CPowerDescriptionButton_InvokeGetter_m_sLabelName(void* self, const UnkHolder_b74484* holder) { return GetEmptyId(); }
UnkReflValue CText_InvokeGetter_TextString(void* self, const UnkHolder_b74484* holder) { return GetEmptyId(); }
