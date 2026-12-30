// CModelUpdaterComponent unit: advances the timed node fades, moving each named node toward its
// target position by a fade weight and dropping the nodes whose time has run out.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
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

    UnkFadeIterator_l1732a8(UnkFadeNode_l1732a8* n) : node(n) {}
    UnkFadeIterator_l1732a8(const UnkFadeIterator_l1732a8& other) : node(other.node) {}
    UnkFadeIterator_l1732a8& operator=(const UnkFadeIterator_l1732a8& other) {
        node = other.node;
        return *this;
    }
    UnkFadeNode_l1732a8* operator->() const { return node; }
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

static inline base::math::Vector3 GetBonePosition(UnkModelUpdater_l1732a8* self, const u64& id, base::math::Matrix44& bone) {
    base::math::Vector3 pos;
    if (!self->model) {
        pos = base::math::Vector3(0.0f, 0.0f, 0.0f);
    } else {
        fn_71001c1694(self->model->bones, &id, bone.m);
        pos.x = bone.m[3];
        pos.y = bone.m[7];
        pos.z = bone.m[11];
    }
    return pos;
}

static inline void SetBoneTransform(UnkModelUpdater_l1732a8* self, const u64& id, const base::math::Matrix44& m) {
    if (self->model)
        fn_71001c1514(reinterpret_cast<UnkBoneOwner*>(self->model->bones), &id, &m);
}

// NON_MATCHING(minor): the three register copies of zero for a bone that is not there are in the opposite order (z, y, x in the original).
void fn_71011732a8(UnkModelUpdater_l1732a8* self, f32 dt) {
    UnkFadeNode_l1732a8* node = self->fades.head;
    while (node) {
        UnkFadeIterator_l1732a8 it = {node};
        f32 old_time = it->time;
        it->time = old_time + dt;
        f32 fade_end = it->fade_in + it->hold;
        if (it->time > fade_end + it->fade_out) {
            node = self->fades.Erase(it).node;
        } else {
            // Up to one while it fades in, one while it holds, back to zero while it fades out.
            f32 weight = 1.0f;
            if (it->time > fade_end) {
                if (!(old_time <= it->fade_in))
                    weight = 1.0f - (it->time - it->fade_in - it->hold) / it->fade_out;
            } else if (!(it->time > it->fade_in)) {
                weight = it->time / it->fade_in;
            }

            base::math::Matrix44 bone;
            SetIdentity(bone);
            const base::math::Vector3 current = GetBonePosition(self, it->name.data->string.key, bone);
            const base::math::Vector3 from = current;
            const base::math::Vector3 start = from;
            base::math::Vector3 pos = start;
            pos = base::math::Vector3(from.x + (it->target.x - from.x) * weight, from.y + (it->target.y - from.y) * weight,
                                      from.z + (it->target.z - from.z) * weight);

            base::math::Vector3 angle = fn_7100076acc(reinterpret_cast<const Transform*>(&bone));
            base::math::Matrix44 m = fn_71000791a8(pos, angle, base::math::Vector3(1.0f, 1.0f, 1.0f));
            SetBoneTransform(self, it->name.data->string.key, m);
            node = node->next;
        }
    }
}
