// CSpawnPointComponent's unit (unit 2704): reserve of an array of reflected values. A larger block is
// allocated, each value copied across and destroyed (its payload released through the game manager
// or deleted), and the old block freed.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkHashStream.h"
#include "base/global/CRntVector.h"
#include "base/reflection.h"
#include "base/reflection/UnkReflCast.h"
#include "base/reflection/UnkReflValue.h"
#include "game/UnkGameManager.h"
#include "game/UnkTU2704.h"
#include "game/UnkTU341.h"
#include "types.h"

using base::reflection::UnkReflValue;

struct UnkBoundObj;

void fn_7101130010(base::global::CRntVector<UnkReflValue>* self, u32 capacity) {
    if (self->capacity >= capacity)
        return;
    UnkReflValue* values =
        static_cast<UnkReflValue*>(self->allocator->Allocate((u64)capacity * sizeof(UnkReflValue), 8, self->flags));
    UnkReflValue* src = self->data;
    if (src) {
        if (self->count) {
            UnkReflValue* dst = values;
            for (u32 i = 0; i < self->count; ++i, ++dst, ++src) {
                fn_71000a179c(dst, src);
                if (src->type) {
                    bool released = fn_7100deabe4(g_unk_7101d47310);
                    void* payload = nullptr;
                    if (src->type) {
                        payload = src;
                        if (src->by_reference == 1 || src->type->m_size > 8)
                            payload = src->data;
                    }
                    if (released) {
                        fn_7100232124(static_cast<UnkBoundObj*>(payload));
                    } else if (payload) {
                        fn_710007c0e4(static_cast<base::global::CRntFile*>(payload));
                        fn_7100083c00(payload);
                    }
                }
                fn_71000a1c60(src);
            }
            src = self->data;
        }
        self->allocator->Free(src);
    }
    self->data = values;
    self->capacity = capacity;
}
