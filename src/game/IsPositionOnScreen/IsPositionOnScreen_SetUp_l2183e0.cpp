// The render manager's unit (tools/tu_map.py unit 315): sets the manager up. It starts the graphics system, creates
// the pool and the pass list, reads the display sizes, sets the pass parameters of mode 1, and hands the graphics
// system the "mp_" files of rom:system/shd.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include "base/UnkLinkedList.h"
#include "base/UnkRegistry.h"
#include "base/UnkStrIdPathPair.h"
#include "base/animation/CAnimationResource.h"
#include "base/file/CThreadSafeDevice.h"
#include "base/file/UnkPathId_ovb0109.h"
#include "base/global/CFilePathStrId.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector4D.h"
#include "game/UnkGlobal_710b372a98.h"
#include "game/UnkRenderManager.h"
#include "game/UnkTU258.h"
#include "game/UnkTU280.h"
#include "game/UnkTU315.h"
#include "types.h"

using base::global::CFilePathStrId;
using base::global::CStrId;
using base::math::CVector4D;

struct UnkPooledChainedMap_b0252;
struct UnkRenderSetup;

// The display settings the caller passes (all optional).
struct UnkGfxSettings {
    u32 width;
    u32 height;
    f32 scale;  // copied to g_unk_7101a1e758
    bool field_0xc;
    u8 height_shift;
    bool field_0xe;
};

struct UnkDisplaySize_l2183e0 {
    u32 width;
    u32 height;
};

// The part of the manager that this sets.
struct UnkRenderManager_l2183e0 {
    void* vtable;
    UnkDisplaySize_l2183e0 sizes[0x40];  // 0x8
    u32 size_count;                      // 0x208
    s32 size_index;                      // 0x20c
    u8 pad_0x210[0x8];
    UnkPooledChainedMap_b0252* pool;  // 0x218
    UnkSceneManager* passes;          // 0x220
    u8 pad_0x228[0x30];
    UnkGlobal_710b372a98* graphics;  // 0x258
    s32 mode;                        // 0x260
    u8 pad_0x264[0x4];
    bool field_0x268;
    bool field_0x269;
    bool field_0x26a;
};
static_assert(__builtin_offsetof(UnkRenderManager_l2183e0, mode) == 0x260, "UnkRenderManager_l2183e0");

void fn_7100150b70(UnkGfxSettings* settings, void* unused);
void fn_71001420d8(UnkPooledChainedMap_b0252* self);
void fn_71001fbeec(UnkSceneManager* self, bool flag);
void fn_71001421dc(UnkPooledChainedMap_b0252* self);
void fn_71001fc6d4(UnkSceneManager* self);
u32 fn_7100150ee0(u32* sizes);
s32 fn_7100150f00();
void fn_7100218ce0();

// The path's directory, name and extension.
bool fn_710008de50(const CFilePathStrId* path, CFilePathStrId* dir, CStrId* name, CStrId* ext);
// Whether the string starts with `str`.
bool fn_710007fbf8(const base::global::CRntString* self, const char* str);

extern const base::math::CVector4D g_unk_7101647c0c __attribute__((visibility("hidden")));

// An id and path pair in a list.
struct UnkFileNode_l2183e0 {
    void* id;
    void* path;
    UnkFileNode_l2183e0* next;

    ~UnkFileNode_l2183e0() { fn_710008d8e8(reinterpret_cast<UnkStrIdPathPair*>(this)); }
};

struct UnkFileListBase_l2183e0 {
    void** vtable;
};

struct UnkFileList_l2183e0 : UnkFileListBase_l2183e0, base::UnkLinkedList<UnkFileNode_l2183e0> {
    typedef UnkFileNode_l2183e0 Node;

    UnkFileList_l2183e0() {
        vtable = &g_unk_7101a202e0[2];
        count = 0;
        head = nullptr;
        tail = nullptr;
        allocator = GetDefaultAllocator();
        flags = 0x13;
    }
    ~UnkFileList_l2183e0() {
        vtable = &g_unk_7101a202e0[2];
        for (Node* node = head; node;) {
            Node* next = node->next;
            node->~Node();
            allocator->Free(node);
            node = next;
        }
    }

    // Unlinks `node`, destroys and frees it. Returns the node after it; null if it is not in the list.
    Node* Erase(Node* node) {
        Node* next = head;
        Node* it = nullptr;
        while (next) {
            Node* prev = it;
            it = next;
            next = it->next;
            if (it == node) {
                if (prev) {
                    prev->next = next;
                    if (tail == node)
                        tail = prev;
                } else {
                    head = next;
                }
                if (--count == 0) {
                    head = nullptr;
                    tail = nullptr;
                }
                node->~Node();
                allocator->Free(node);
                return next;
            }
        }
        return nullptr;
    }
};
struct UnkGfx_l1d2148;
struct UnkFileList_l1d2148;
void fn_71001d2148(UnkGfx_l1d2148* self, const UnkFileList_l1d2148* files);

// The id and path pair of a path, for a call.
struct UnkPathPair_l2183e0 {
    void* id;
    void* path;

    explicit UnkPathPair_l2183e0(const char* text) { fn_710008d680(reinterpret_cast<UnkStrPair_0x10*>(this), text); }
    ~UnkPathPair_l2183e0() { fn_710008d8e8(reinterpret_cast<UnkStrIdPathPair*>(this)); }
};

struct UnkFileRegistry_l2183e0 {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48();
    virtual void vf_0x50();
    virtual void vf_0x58();
    // Lists the files under a directory.
    virtual void vf_0x60(const UnkPathPair_l2183e0* directory, s32 limit, u32 arg3, u32 arg4, UnkFileList_l2183e0* files);
};

static inline UnkRegistry_0x70* Registry() {
    UnkRegistry_0x70* registry = g_unk_7101d4b5a0;
    if (!registry) {
        registry = static_cast<UnkRegistry_0x70*>(AllocateObject(0x70, 0x3f));
        fn_7100087388(registry);
        g_unk_7101d4b5a0 = registry;
    }
    return registry;
}

// Switches the mode and sets the two pass parameters it implies, each for the two kinds of use (0 and 3), as
// fn_7100218b68 does.
static inline void SetMode(UnkRenderManager_l2183e0* self, s32 mode, const CVector4D& common, const CVector4D& own) {
    if (self->mode == mode)
        return;
    self->mode = mode;
    CVector4D first = common;
    fn_71001fc7bc(self->passes, 0x44930a8a500dff97, &first.x, 0);
    fn_71001fc7bc(self->passes, 0x44930a8a500dff97, &first.x, 3);
    CVector4D second = own;
    fn_71001fc7bc(self->passes, 0x4561259075b4cc71, &second.x, 0);
    fn_71001fc7bc(self->passes, 0x4561259075b4cc71, &second.x, 3);
}

static inline void ReadDisplaySizes(UnkRenderManager_l2183e0* self) {
    u32 sizes[0x100];
    u32 count = fn_7100150ee0(sizes);
    for (u32 i = 0; i < count; ++i) {
        self->sizes[i].width = sizes[i * 2];
        self->sizes[i].height = sizes[i * 2 + 1];
    }
    self->size_count = count;
    self->size_index = fn_7100150f00();
}

static inline void SplitPath(const UnkPathId_ovb0109& path, CFilePathStrId* dir, CStrId* name, CStrId* ext) {
    fn_710008de50(&path.id, dir, name, ext);
}

// NON_MATCHING(minor): the same instructions in another order or with other registers; proved equivalent by tools/equiv_test.py.
void fn_71002183e0(UnkRenderManager* manager, const UnkRenderSetup* setup, const CFilePathStrId* root) {
    UnkRenderManager_l2183e0* self = reinterpret_cast<UnkRenderManager_l2183e0*>(manager);
    UnkGfxSettings* settings = reinterpret_cast<UnkGfxSettings*>(const_cast<UnkRenderSetup*>(setup));
    fn_7100150b70(settings, const_cast<CFilePathStrId*>(root));
    self->graphics = g_unk_710b372a98;

    UnkPooledChainedMap_b0252* pool = static_cast<UnkPooledChainedMap_b0252*>(AllocateObject(0xb0, 0x38));
    fn_71001420d8(pool);
    self->pool = pool;
    UnkSceneManager* passes = static_cast<UnkSceneManager*>(AllocateObject(0xff0, 0x38));
    fn_71001fbeec(passes, settings ? settings->height_shift != 0 : false);
    self->passes = passes;
    fn_71001421dc(self->pool);
    fn_71001fc6d4(self->passes);

    ReadDisplaySizes(self);
    SetMode(self, 1, g_unk_7101647b1c, g_unk_7101647c0c);
    self->field_0x268 = true;
    self->field_0x26a = true;
    fn_7100218ce0();

    UnkFileList_l2183e0 files;
    {
        UnkFileRegistry_l2183e0* registry = reinterpret_cast<UnkFileRegistry_l2183e0*>(Registry());
        UnkPathPair_l2183e0 directory("rom:system/shd");
        registry->vf_0x60(&directory, 0x7fffffff, 0, 1, &files);
    }
    for (UnkFileNode_l2183e0* file = files.head; file;) {
        CStrId name;
        CFilePathStrId dir;
        CStrId ext;
        SplitPath(fn_710008dd5c(reinterpret_cast<const UnkDevicePath_ovb0109*>(file)), &dir, &name, &ext);
        ++name.data->reads;
        if (fn_710007fbf8(&name.data->String(), "mp_"))
            file = file->next;
        else
            file = files.Erase(file);
    }
    fn_71001d2148(reinterpret_cast<UnkGfx_l1d2148*>(self->graphics),
                  reinterpret_cast<const UnkFileList_l1d2148*>(&files));
}
