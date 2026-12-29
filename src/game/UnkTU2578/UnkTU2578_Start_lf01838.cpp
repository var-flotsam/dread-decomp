// Unit 2578 (no reflected class): starts the video with an id in the video manager. One waiting in the
// list at +0xb0 is taken out and resumed (false); any other is loaded and played from the start (true).
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <new>

#include "base/UnkDestructors.h"
#include "base/UnkLinkedList.h"
#include "base/global/CStrId.h"
#include "base/math/CVector.h"
#include "engine/scene/UnkToggle.h"
#include "game/UnkGlobal_710b372a98.h"
#include "game/UnkSoundIdInstance.h"
#include "game/UnkTU182.h"
#include "game/UnkTU223.h"
#include "game/UnkTU254.h"
#include "game/UnkTU2578.h"
#include "game/UnkTU287.h"
#include "game/UnkTU324.h"
#include "types.h"

using base::global::CStrId;

class CFilePathStrId;
struct UnkGraphicsSystem;
struct UnkMedia324;
struct UnkMediaObject;
bool fn_7100f00af4(UnkVideoManager* self, u32 channel, const CFilePathStrId* path, bool flag);
u32 fn_710021f2a8(UnkMediaObject* obj, const char* name);
u32 fn_710021f858(UnkMedia324* self);
u32 fn_710021fa20(UnkMedia324* self);
u32 fn_710021fd10(UnkMedia324* self, void* position);
void fn_7100220228(UnkMedia324* media, s64 limit);
void* fn_71001d086c(UnkGraphicsSystem* self, const CStrId* key);

namespace {

// A counted reference: a copy starts out empty and then takes the other's instance.
struct SoundRef {
    UnkSoundIdInstance* ptr;

    static void Retain(UnkSoundIdInstance* p) { __atomic_fetch_add(&p->ref_count, 1, __ATOMIC_SEQ_CST); }
    static void Release(UnkSoundIdInstance* p) {
        __atomic_fetch_sub(&p->ref_count, 1, __ATOMIC_SEQ_CST);
        if (__atomic_load_n(&p->ref_count, __ATOMIC_SEQ_CST) == 0)
            p->vf_0x10();
    }

    SoundRef() : ptr(nullptr) {}
    SoundRef(const SoundRef& other) : ptr(nullptr) { *this = other; }
    ~SoundRef() {
        if (ptr)
            Release(ptr);
    }
    SoundRef& operator=(const SoundRef& other) {
        UnkSoundIdInstance* p = other.ptr;
        if (ptr != p) {
            if (p)
                Retain(p);
            if (ptr)
                Release(ptr);
            ptr = p;
        }
        return *this;
    }
};

struct SoundEntry {
    u32 key;
    SoundRef ref;

    SoundEntry(u32 key, const SoundRef& ref) : key(key), ref(ref) {}
};

struct SoundNode {
    SoundEntry entry;
    SoundNode* next;

    explicit SoundNode(const SoundEntry& entry) : entry(entry), next(nullptr) {}
};

struct SoundIterator {
    SoundNode* node;

    SoundNode* operator->() const { return node; }
    SoundIterator& operator++() {
        node = node->next;
        return *this;
    }
    bool operator!=(const SoundIterator& other) const { return node != other.node; }
};

struct SoundList_lf01838 : base::UnkLinkedList<SoundNode> {
    SoundIterator begin() { return SoundIterator{head}; }
    SoundIterator end() { return SoundIterator{nullptr}; }
    SoundNode* Find(u32 key) {
        for (SoundNode* n = head; n; n = n->next)
            if (n->entry.key == key)
                return n;
        return nullptr;
    }

    SoundRef Get(u32 key) {
        if (SoundNode* n = Find(key))
            return n->entry.ref;
        return SoundRef();
    }

    void Add(SoundEntry entry) {
        void* mem = allocator->Allocate(sizeof(SoundNode), 8, flags);
        if (mem)
            PushBack(new (mem) SoundNode(entry));
    }
};

// What the manager knows of an id: its texture's name and, for one shown full screen, how to show it.
struct SoundInfo {
    u32 key;
    u8 pad_0x4[0xc];
    base::global::CStrId name;  // 0x10
    bool is_video;              // 0x18
    u8 pad_0x19[3];
    u8 mode;  // 0x1c
    u8 pad_0x1d[0x13];
    SoundInfo* next;  // 0x30
};
static_assert(__builtin_offsetof(SoundInfo, mode) == 0x1c, "mode");
static_assert(__builtin_offsetof(SoundInfo, next) == 0x30, "next");

struct VideoImage {
    u8 pad_0x0[0x78];
    void* material;  // 0x78
};

// A scene object that shows the video; its item can be switched on and off.
struct VideoView {
    u8 pad_0x0[0x18];
    u8 item[0x160];     // 0x18
    VideoImage* image;  // 0x178

    void SetName(const base::global::CStrId* name) {
        fn_71001c3504(reinterpret_cast<UnkObject_71001c3504*>(image),
                      reinterpret_cast<const base::UnkStrIdMember*>(name));
    }
    void SetScale(const base::math::CVector2D& scale) {
        fn_710020a5a0(reinterpret_cast<UnkStruct_710020a5a0*>(item), &scale);
    }
    void SetMode(u8 mode) { fn_71001c3770(reinterpret_cast<UnkMinimapView*>(image), mode); }
    void SetColor(f32 r, f32 g, f32 b, f32 a) { fn_710019c564(image->material, r, g, b, a); }
    void Show() { fn_710020ac34(reinterpret_cast<UnkToggle*>(item), true); }
};
static_assert(__builtin_offsetof(VideoView, image) == 0x178, "image");

}  // namespace

struct UnkSoundIds_lf01838 {
    u8 pad_0x0[0x10];
    SoundInfo** buckets;  // 0x10
    u32 entry_count;      // 0x18
    u32 bucket_count;     // 0x1c
    u8 pad_0x20[0x30];
    SoundList_lf01838 loaded;  // 0x50
    u8 pad_0x78[8];
    SoundList_lf01838 playing;  // 0x80
    u8 pad_0xa8[8];
    SoundList_lf01838 pending;  // 0xb0
    u8 pad_0xd8[0x30];
    VideoView* front;  // 0x108
    VideoView* back;   // 0x110
    u8 pad_0x118[0xa];
    bool enabled;  // 0x122

    SoundInfo* FindInfo(u32 id) {
        if (entry_count == 0)
            return nullptr;
        u32 index = id % bucket_count;
        SoundInfo** bucket = &buckets[index];
        if (!bucket)
            return nullptr;
        for (SoundInfo* n = *bucket; n; n = n->next)
            if (n->key == id)
                return n;
        return nullptr;
    }

    // Whether the instance playing under `id` has not finished yet.
    bool IsPlaying(u32 id) {
        if (SoundNode* n = playing.Find(id)) {
            SoundRef ref = n->entry.ref;
            u32 state = ref.ptr->state;
            return state != 0xa && state != 0xc;
        }
        return false;
    }

    void SetVideoName(const base::global::CStrId* name) {
        front->SetName(name);
        back->SetName(name);
    }

    // Gives both views the proportions of the video's texture.
    void FitVideo(SoundInfo* info) {
        u32 width;
        u32 height;
        fn_71001606c0(fn_71001d086c(reinterpret_cast<UnkGraphicsSystem*>(g_unk_710b372a98), &info->name),
                      &width, &height);
        front->SetScale(base::math::CVector2D{1.0f, (f32)height / (f32)width});
        front->SetMode(info->mode);
        back->SetScale(base::math::CVector2D{1.0f, (f32)height / (f32)width});
        back->SetMode(info->mode);
    }

    void SetVideoColor(f32 r, f32 g, f32 b, f32 a) {
        front->SetColor(r, g, b, a);
        back->SetColor(r, g, b, a);
    }

    void ShowVideo(UnkMedia324* media) {
        fn_7100220228(media, 10000);
        front->Show();
        back->Show();
    }
};
static_assert(__builtin_offsetof(UnkSoundIds_lf01838, loaded) == 0x50, "loaded");
static_assert(__builtin_offsetof(UnkSoundIds_lf01838, pending) == 0xb0, "pending");
static_assert(__builtin_offsetof(UnkSoundIds_lf01838, front) == 0x108, "front");
static_assert(__builtin_offsetof(UnkSoundIds_lf01838, enabled) == 0x122, "enabled");

bool fn_7100f01838(UnkVideoManager* manager, u32 channel) {
    UnkSoundIds_lf01838* self = reinterpret_cast<UnkSoundIds_lf01838*>(manager);
    if (!self->enabled)
        return false;
    if (self->IsPlaying(channel))
        return true;

    if (self->pending.Find(channel)) {
        bool is_removed = false;
        for (SoundIterator it = self->pending.begin(); it != self->pending.end() && !is_removed; ++it) {
            if (it->entry.key == channel) {
                self->pending.Remove(it.node);
                is_removed = true;
            }
        }
        SoundInfo* info = self->FindInfo(channel);
        if (!info)
            return false;
        if (info->is_video) {
            self->SetVideoName(&info->name);
            self->FitVideo(info);
            self->SetVideoColor(0.0f, 0.0f, 0.0f, 1.0f);
        }
        SoundRef ref = self->loaded.Get(channel);
        if (ref.ptr) {
            fn_710021fd10(reinterpret_cast<UnkMedia324*>(ref.ptr), nullptr);
            fn_710021fa20(reinterpret_cast<UnkMedia324*>(ref.ptr));
            if (info->is_video)
                self->ShowVideo(reinterpret_cast<UnkMedia324*>(ref.ptr));
            SoundEntry entry(channel, ref);
            self->playing.Add(entry);
        }
        return false;
    }

    SoundInfo* info = self->FindInfo(channel);
    if (!info)
        return false;
    if (!self->loaded.Find(channel) && !fn_7100f00af4(manager, channel, nullptr, false))
        return false;

    SoundRef ref = self->loaded.Get(channel);
    fn_710021f2a8(reinterpret_cast<UnkMediaObject*>(ref.ptr), "int");
    if (info->is_video) {
        self->SetVideoName(&info->name);
        self->FitVideo(info);
        self->SetVideoColor(0.0f, 0.0f, 0.0f, 1.0f);
    }
    fn_710021f858(reinterpret_cast<UnkMedia324*>(ref.ptr));
    if (info->is_video)
        self->ShowVideo(reinterpret_cast<UnkMedia324*>(ref.ptr));
    SoundEntry entry(channel, ref);
    self->playing.Add(entry);
    return true;
}
