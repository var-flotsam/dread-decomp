// Unit 211 of tools/tu_map.py (no name hint): fn_71001922b0 builds the node for one description of a
// track, by the description's kind: values, a range, two wrappers, an emitter over three value lists,
// an eleven-value node, and the smaller emitters.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/global/CRntVector.h"
#include "game/UnkKeyRequest_b0197.h"
#include "game/UnkParticleEmitter.h"
#include "game/UnkTU208.h"
#include "game/UnkTU211.h"
#include "types.h"

struct UnkKeyPlayer_b0197;
struct UnkEmitter3_ovb0167;
struct UnkOwner_ovb0167;
struct UnkEmitter_ovb0167;
struct UnkEmitter2_ovb0167;
struct UnkSceneMatrixNode;
struct UnkSceneEntryOwner;
struct UnkValueNode3;
struct UnkNodeOwner_d854;

void fn_710016c3e8(UnkEmitter3_ovb0167* self, UnkOwner_ovb0167* owner, bool flag, f32 value);
void fn_710016c760(UnkSceneMatrixNode* self, UnkSceneEntryOwner* owner, const void* value, f32 angle);
void fn_710016bdec(UnkEmitter_ovb0167* self, UnkOwner_ovb0167* owner);
void fn_710016c9a8(UnkEmitter_ovb0167* self, UnkOwner_ovb0167* owner, void* arg);
void fn_710016c038(UnkEmitter2_ovb0167* self, UnkOwner_ovb0167* owner, void* arg);
void fn_710016d854(UnkValueNode3* self, UnkNodeOwner_d854* owner, void* arg, u32 countA, const u32* valuesA, u32 countB,
                   const u32* valuesB, u32 countC, const u32* valuesC, f32 scale);

extern char g_unk_7101a1def8[];
extern char g_unk_7101a1df28[];
extern char g_unk_7101a1df58[];
extern char g_unk_7101a1df88[];
extern char g_unk_7101a1dfb8[];
extern char g_unk_7101a1d938[];

struct UnkEntry_l1922b0 {
    u32 words[3] = {};
};

struct UnkTrack_l1922b0 {
    void* vtable;
    UnkParticleEmitter* scene;  // 0x8
    u8 pad_0x10[0x10];
    UnkEntry_l1922b0* entries;  // 0x20
};

// A parent that gets a pointer table sized by its scene on first use.
struct UnkParent_l1922b0 {
    u8 pad_0x0[0x10];
    void* scene;  // 0x10
    u8 pad_0x18[0x8];
    void* table;  // 0x20
};

struct UnkDescValues3_l1922b0 {
    UnkKeyRequest_b0197 header;
    u32 values[3];  // 0x8
};
struct UnkDescRange_l1922b0 {
    UnkKeyRequest_b0197 header;
    u32 values[6];  // 0x8
    u8 flag;  // 0x20
};
struct UnkDescWrap_l1922b0 {
    UnkKeyRequest_b0197 header;
    UnkKeyRequest_b0197 inner;  // 0x8
};
struct UnkDescEleven_l1922b0 {
    UnkKeyRequest_b0197 header;
    u32 values[11];  // 0x8
};
struct UnkDescLabel_l1922b0 {
    UnkKeyRequest_b0197 header;
    u32 label;  // 0x8
    UnkKeyRequest_b0197 inner;  // 0xc
};
struct UnkDescFlag_l1922b0 {
    UnkKeyRequest_b0197 header;
    f32 value;  // 0x8
    bool flag;  // 0xc
};
struct UnkDescAngle_l1922b0 {
    UnkKeyRequest_b0197 header;
    u32 value[3];  // 0x8
    f32 angle;  // 0x14
};
struct UnkDescSlot_l1922b0 {
    UnkKeyRequest_b0197 header;
    u32 slot;  // 0x8
};
struct UnkArgValue_l1922b0 {
    u32 value;
    u8 flag;
};
struct UnkValueList_l1922b0 {
    u32 count;
    u32 values[1];
};
struct UnkListLink_l1922b0 {
    const UnkValueList_l1922b0* list;
    const UnkListLink_l1922b0* next;
};
struct UnkDescEmitter_l1922b0 {
    UnkKeyRequest_b0197 header;
    u32 argKind;  // 0x8
    f32 scale;  // 0xc
    const UnkArgValue_l1922b0* arg;  // 0x10
    const UnkListLink_l1922b0* lists;  // 0x18
};

struct UnkNode_l1922b0 {
    char* vtable;
    UnkTrack_l1922b0* track;  // 0x8
};
struct UnkNodeThree_l1922b0 : UnkNode_l1922b0 {
    u32 values[3];  // 0x10
};
struct UnkNodeRange_l1922b0 : UnkNode_l1922b0 {
    u32 values[6];  // 0x10
    u8 flag;  // 0x28
};
struct UnkNodeWrap_l1922b0 : UnkNode_l1922b0 {
    u64 inner;  // 0x10
};
struct UnkNodeEleven_l1922b0 : UnkNode_l1922b0 {
    u32 values[11];  // 0x10
};
struct UnkNodeLabel_l1922b0 : UnkNode_l1922b0 {
    u64 inner;  // 0x10
    u32 label;  // 0x18
};
struct UnkArg_l1922b0 {
    char* vtable;
};
struct UnkArgValueNode_l1922b0 : UnkArg_l1922b0 {
    u32 value;  // 0x8
    u8 flag;  // 0xc
};

template <class T>
static inline T* Alloc() {
    return static_cast<T*>(AllocateObject(sizeof(T), 0x1a));
}

// The base node: the track, whose zeroed entry buffer is made on first use.
static inline void InitNode(UnkNode_l1922b0* node, UnkTrack_l1922b0* track) {
    node->vtable = g_unk_7101a1db18 + 0x10;
    node->track = track;
    if (!track->entries) {
        u32 n = fn_710016bad0(track->scene);
        UnkEntry_l1922b0* p = static_cast<UnkEntry_l1922b0*>(AllocateArray((u64)n * sizeof(UnkEntry_l1922b0), 0x1a));
        if (n != 0) {
            UnkEntry_l1922b0* end = p + n;
            UnkEntry_l1922b0* cur = p;
            do {
                new (cur) UnkEntry_l1922b0;
            } while (++cur != end);
        }
        track->entries = p;
    }
}

u64 fn_71001922b0(UnkKeyPlayer_b0197* self, const UnkKeyRequest_b0197* request, void* trackArg, void* parentArg) {
    UnkTrack_l1922b0* track = static_cast<UnkTrack_l1922b0*>(trackArg);
    UnkParent_l1922b0* parent = static_cast<UnkParent_l1922b0*>(parentArg);
    switch (request->mode_0x4) {
    case 0: {
        const UnkDescValues3_l1922b0* desc = reinterpret_cast<const UnkDescValues3_l1922b0*>(request);
        UnkNodeThree_l1922b0* node = Alloc<UnkNodeThree_l1922b0>();
        InitNode(node, track);
        node->vtable = g_unk_7101a1def8 + 0x10;
        node->values[0] = desc->values[0];
        node->values[1] = desc->values[1];
        node->values[2] = desc->values[2];
        return reinterpret_cast<u64>(node);
    }
    case 1: {
        const UnkDescRange_l1922b0* desc = reinterpret_cast<const UnkDescRange_l1922b0*>(request);
        UnkNodeRange_l1922b0* node = Alloc<UnkNodeRange_l1922b0>();
        u8 flag = desc->flag;
        InitNode(node, track);
        node->vtable = g_unk_7101a1df28 + 0x10;
        for (int i = 0; i < 6; i++)
            node->values[i] = desc->values[i];
        node->flag = flag;
        return reinterpret_cast<u64>(node);
    }
    case 2: {
        const UnkDescWrap_l1922b0* desc = reinterpret_cast<const UnkDescWrap_l1922b0*>(request);
        u64 inner = fn_71001922b0(self, &desc->inner, track, nullptr);
        UnkNodeWrap_l1922b0* node = Alloc<UnkNodeWrap_l1922b0>();
        InitNode(node, track);
        node->vtable = g_unk_7101a1df58 + 0x10;
        node->inner = inner;
        return reinterpret_cast<u64>(node);
    }
    case 3: {
        const UnkDescWrap_l1922b0* desc = reinterpret_cast<const UnkDescWrap_l1922b0*>(request);
        u64 inner = fn_71001922b0(self, &desc->inner, track, nullptr);
        UnkNodeWrap_l1922b0* node = Alloc<UnkNodeWrap_l1922b0>();
        InitNode(node, track);
        node->vtable = g_unk_7101a1df88 + 0x10;
        node->inner = inner;
        return reinterpret_cast<u64>(node);
    }
    case 4: {
        const UnkDescEmitter_l1922b0* desc = reinterpret_cast<const UnkDescEmitter_l1922b0*>(request);
        UnkArg_l1922b0* arg;
        switch (desc->argKind) {
        case 0:
            arg = Alloc<UnkArg_l1922b0>();
            arg->vtable = g_unk_7101a1dca0 + 0x10;
            break;
        case 1:
            arg = Alloc<UnkArg_l1922b0>();
            arg->vtable = g_unk_7101a1dcc8 + 0x10;
            break;
        case 2: {
            const UnkArgValue_l1922b0* value = desc->arg;
            UnkArgValueNode_l1922b0* node = Alloc<UnkArgValueNode_l1922b0>();
            u32 v = value->value;
            u8 flag = value->flag;
            node->vtable = g_unk_7101a1dcf0 + 0x10;
            node->value = v;
            node->flag = flag;
            arg = node;
            break;
        }
        default:
            arg = nullptr;
            break;
        }
        const UnkValueList_l1922b0* a = desc->lists->list;
        const UnkListLink_l1922b0* second = desc->lists->next;
        const UnkValueList_l1922b0* b = second->list;
        const UnkValueList_l1922b0* c = second->next->list;
        UnkValueNode3* emitter = static_cast<UnkValueNode3*>(AllocateObject(0x78, 0x1a));
        f32 scale = desc->scale;
        fn_710016d854(emitter, reinterpret_cast<UnkNodeOwner_d854*>(track), arg, a->count, a->values, b->count,
                      b->values, c->count, c->values, scale);
        return reinterpret_cast<u64>(emitter);
    }
    case 5: {
        const UnkDescEleven_l1922b0* desc = reinterpret_cast<const UnkDescEleven_l1922b0*>(request);
        UnkNodeEleven_l1922b0* node = Alloc<UnkNodeEleven_l1922b0>();
        u32 v0 = desc->values[0];
        u32 v1 = desc->values[1];
        InitNode(node, track);
        node->vtable = g_unk_7101a1dfb8 + 0x10;
        node->values[0] = v0;
        node->values[1] = v1;
        for (int i = 2; i < 11; i++)
            node->values[i] = desc->values[i];
        return reinterpret_cast<u64>(node);
    }
    case 8: {
        const UnkDescFlag_l1922b0* desc = reinterpret_cast<const UnkDescFlag_l1922b0*>(request);
        UnkEmitter3_ovb0167* node = static_cast<UnkEmitter3_ovb0167*>(AllocateObject(0x28, 0x1a));
        fn_710016c3e8(node, reinterpret_cast<UnkOwner_ovb0167*>(track), desc->flag, desc->value);
        if (parent && !parent->table) {
            u32 n = fn_710016bad0(parent->scene);
            parent->table = AllocateArray((u64)n * 8, 0x1a);
        }
        return reinterpret_cast<u64>(node);
    }
    case 9: {
        const UnkDescAngle_l1922b0* desc = reinterpret_cast<const UnkDescAngle_l1922b0*>(request);
        UnkSceneMatrixNode* node = static_cast<UnkSceneMatrixNode*>(AllocateObject(0x58, 0x1a));
        fn_710016c760(node, reinterpret_cast<UnkSceneEntryOwner*>(track), desc->value, desc->angle);
        return reinterpret_cast<u64>(node);
    }
    case 10: {
        const UnkDescSlot_l1922b0* desc = reinterpret_cast<const UnkDescSlot_l1922b0*>(request);
        UnkEmitter_ovb0167* node = static_cast<UnkEmitter_ovb0167*>(AllocateObject(0x18, 0x1a));
        void* slot = nullptr;
        {
            UnkParticleEmitter* scene = track->scene;
            switch (desc->slot) {
            case 1:
                slot = &scene->position;
                break;
            case 2:
                slot = &scene->rotation;
                break;
            case 3:
                slot = &scene->sizeA;
                break;
            case 4:
                slot = &scene->sizeB;
                break;
            case 5:
                slot = reinterpret_cast<char*>(scene) + 0x108;
                break;
            case 6:
                slot = &scene->color;
                break;
            case 11:
                slot = reinterpret_cast<char*>(scene) + 0x1d8;
                break;
            }
        }
        fn_710016c9a8(node, reinterpret_cast<UnkOwner_ovb0167*>(track), slot);
        return reinterpret_cast<u64>(node);
    }
    case 11: {
        UnkEmitter_ovb0167* node = static_cast<UnkEmitter_ovb0167*>(AllocateObject(0x20, 0x1a));
        fn_710016bdec(node, reinterpret_cast<UnkOwner_ovb0167*>(track));
        return reinterpret_cast<u64>(node);
    }
    case 12: {
        UnkEmitter2_ovb0167* node = static_cast<UnkEmitter2_ovb0167*>(AllocateObject(0x28, 0x1a));
        fn_710016c038(node, reinterpret_cast<UnkOwner_ovb0167*>(track), self);
        return reinterpret_cast<u64>(node);
    }
    case 13: {
        const UnkDescLabel_l1922b0* desc = reinterpret_cast<const UnkDescLabel_l1922b0*>(request);
        u64 inner = fn_71001922b0(self, &desc->inner, track, nullptr);
        UnkNodeLabel_l1922b0* node = Alloc<UnkNodeLabel_l1922b0>();
        u32 label = desc->label;
        InitNode(node, track);
        node->vtable = g_unk_7101a1d938 + 0x10;
        node->inner = inner;
        node->label = label;
        return reinterpret_cast<u64>(node);
    }
    }
    return 0;
}
