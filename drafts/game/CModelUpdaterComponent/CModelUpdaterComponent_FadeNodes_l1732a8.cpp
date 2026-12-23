// CModelUpdaterComponent unit: advances the timed node fades, moving each named node toward its
// target position by a fade weight and dropping the nodes whose time has run out.
// Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/UnkTU253.h"
#include "game/UnkTU54.h"
#include "types.h"

struct UnkBoneOwner;
bool fn_71001c1514(UnkBoneOwner* self, const u64* id, const base::math::Matrix44* m);

struct UnkFadeNode_l1732a8 {
    base::math::Vector3 target;  // 0x0
    f32 fade_in;                // 0xc
    f32 hold;                   // 0x10
    f32 fade_out;               // 0x14
    base::global::CStrId name;  // 0x18
    f32 time;                   // 0x20
    UnkFadeNode_l1732a8* next;  // 0x28
};

struct UnkFadeIterator_l1732a8 {
    UnkFadeNode_l1732a8* node;

    UnkFadeNode_l1732a8* operator->() const { return node; }
    UnkFadeIterator_l1732a8& operator++() {
        node = node->next;
        return *this;
    }
};

struct UnkFadeList_l1732a8 {
    using Node = UnkFadeNode_l1732a8;
    using Iterator = UnkFadeIterator_l1732a8;

    u64 field_0x0;
    u32 count;
    Node* head;
    Node* tail;
    base::IAllocator* allocator;

    // Unlinks the node at `at`, destroys and frees it, and returns the one after it (the end when it is not in
    // the list).
    Iterator Erase(Iterator at) {
        Node* last = nullptr;
        Node* it = head;
        while (it) {
            Node* prev = last;
            last = it;
            it = it->next;
            if (last == at.node) {
                if (prev) {
                    prev->next = it;
                    if (tail == at.node)
                        tail = prev;
                } else {
                    head = it;
                }
                if (--count == 0) {
                    head = nullptr;
                    tail = nullptr;
                }
                at->name.Reset();
                allocator->Free(at.node);
                break;
            }
        }
        return Iterator{it};
    }
};

struct UnkModel_l1732a8 {
    u8 pad_0x0[0x138];
    char* bones;  // 0x138
};

struct UnkModelUpdater_l1732a8 {
    u8 pad_0x0[0x50];
    UnkModel_l1732a8* model;  // 0x50
    u8 pad_0x58[0x120 - 0x58];
    UnkFadeList_l1732a8 fades;  // 0x120
};

static inline void SetIdentity(base::math::Matrix44& m) {
    for (int i = 0; i < 16; ++i)
        m.m[i] = 0;
    m.m[0] = m.m[5] = m.m[10] = m.m[15] = 1;
}

static inline base::math::Vector3 GetBonePosition(UnkModelUpdater_l1732a8* self, u64 id, base::math::Matrix44& bone) {
    if (self->model) {
        fn_71001c1694(self->model->bones, &id, bone.m);
        return base::math::Vector3(bone.m[3], bone.m[7], bone.m[11]);
    }
    return base::math::Vector3(0.0f, 0.0f, 0.0f);
}

static inline void SetBoneTransform(UnkModelUpdater_l1732a8* self, u64 id, const base::math::Matrix44& m) {
    if (self->model)
        fn_71001c1514(reinterpret_cast<UnkBoneOwner*>(self->model->bones), &id, &m);
}

// The point `t` of the way from `a` to `b`.
static inline base::math::Vector3 Lerp(const base::math::Vector3& a, const base::math::Vector3& b, f32 t) {
    return base::math::Vector3(a.x + t * (b.x - a.x), a.y + t * (b.y - a.y), a.z + t * (b.z - a.z));
}

void fn_71011732a8(UnkModelUpdater_l1732a8* self, f32 dt) {
    UnkFadeIterator_l1732a8 it = {self->fades.head};
    while (it.node) {
        f32 fade_in = it->fade_in;
        f32 hold = it->hold;
        f32 fade_end = fade_in + hold;
        f32 old_time = it->time;
        f32 fade_out = it->fade_out;
        f32 time = old_time + dt;
        it->time = time;
        if (time > fade_end + fade_out) {
            it = self->fades.Erase(it);
        } else {
            // Up to one while it fades in, one while it holds, back to zero while it fades out.
            f32 weight = 1.0f;
            if (time > fade_end) {
                if (!(old_time <= fade_in))
                    weight = 1.0f - (time - fade_in - hold) / fade_out;
            } else if (!(time > fade_in)) {
                weight = time / fade_in;
            }

            base::math::Matrix44 bone;
            SetIdentity(bone);
            base::math::Vector3 pos = GetBonePosition(self, it->name.data->string.key, bone);
            pos = Lerp(pos, it->target, weight);

            base::math::Vector3 angle = fn_7100076acc(reinterpret_cast<const Transform*>(&bone));
            base::math::Matrix44 m = fn_71000791a8(pos, angle, base::math::Vector3(1.0f, 1.0f, 1.0f));
            SetBoneTransform(self, it->name.data->string.key, m);
            ++it;
        }
    }
}
