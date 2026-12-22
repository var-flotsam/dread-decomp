// CSpawnPointComponent's unit (2704): copies a reflected value in at an index of an array of values,
// moving the later ones up one place. Names and layouts are placeholders.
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

// Releases the payload a value owns and destroys the value.
static inline void DestroyValue(UnkReflValue* v) {
    if (v->type) {
        bool released = fn_7100deabe4(g_unk_7101d47310);
        void* payload = nullptr;
        if (v->type) {
            payload = v;
            if (v->by_reference == 1 || v->type->m_size > 8)
                payload = v->data;
        }
        if (released) {
            fn_7100232124(static_cast<UnkBoundObj*>(payload));
        } else if (payload) {
            fn_710007c0e4(static_cast<UnkHashStream_0x38*>(payload));
            fn_7100083c00(payload);
        }
    }
    fn_71000a1c60(v);
}

void fn_710112fe78(base::global::CRntVector<UnkReflValue>* self, const UnkReflValue* value, u32 index) {
    u32 n = self->count;
    u32 cap = self->capacity;
    if (n == index) {
        if (cap <= n && self->step != 0)
            cap = (index / self->step + 1) * self->step;
        // A capacity that does not grow past the index hangs, as in the original.
        if ((s32)cap <= (s32)index)
            for (;;) {
            }
        fn_7101130010(self, cap);
        index = self->count;
    } else {
        if (cap <= n && self->step != 0)
            cap = (n / self->step + 1) * self->step;
        fn_7101130010(self, cap);
        for (u32 i = self->count - 1; i >= index; --i) {
            UnkReflValue* q = &self->data[i];
            fn_71000a179c(q + 1, q);
            DestroyValue(&self->data[i]);
            if (i == 0)
                break;
        }
    }
    fn_71000a179c(&self->data[index], value);
    ++self->count;
}
