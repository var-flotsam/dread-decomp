// Unit 281 (base::reflection): creates a layer's scene and, for a layer of kind 1, fills it from the level's
// binary scene file (maps/levels/<area>/<level>/<level>.bmssd): the static models, the placed objects, the
// lights and the groups that switch them.
// Names, layouts and comments are guesses unless the game or a library gives them, or (checked #N) marks them.
#include <math.h>

#include "base/UnkHashStream.h"
#include "base/UnkRegistry.h"
#include "base/UnkResKey.h"
#include "base/UnkStrIdPathPair.h"
#include "base/UnkStrPair.h"
#include "base/animation/CAnimationResource.h"
#include "base/core/CAsset.h"
#include "base/file/CThreadSafeDevice.h"
#include "base/file/UnkPathId_ovb0109.h"
#include "base/global/CRntString.h"
#include "base/global/CRntVector.h"
#include "base/global/CStrId.h"
#include "base/math/CVector4D.h"
#include "base/math/Matrix44.h"
#include "base/math/Vector3.h"
#include "game/UnkConditionList_b0235.h"
#include "game/UnkCondition_b0235.h"
#include "game/UnkTU251.h"
#include "game/UnkTU253.h"
#include "game/UnkTU54.h"
#include "game/UnkTU56.h"
#include "game/UnkTU57.h"
#include "types.h"

using base::global::CRntString;
using base::global::CRntVector;
using base::global::CStrId;
using base::math::CVector4D;
using base::math::Matrix44;
using base::math::Vector3;

struct UnkItem;
struct UnkScene;
struct UnkUnit271Object;
struct UnkMapOwnerC_A1b71;
struct UnkMapEntry_A1b71;
struct UnkWidget_710020d0dc;
struct UnkWidget_710020c38c;
struct UnkWidgetArg;

char* fn_71001edcc8(char* scene, u32 kind, u32 index);  // the scene's constructor
char* fn_71001ee578(char* scene);
void fn_71001ffea8(char* item, char* scene);
u32 fn_71001f0384(UnkScene* scene);  // how many nodes a scene holds
u32 fn_71001ee924(char* scene, char* node);  // adds a node
// Adds an instance of a model at `transform` and gives its id.
bool fn_71001eef90(UnkScene* scene, UnkModelData* model, const Matrix44* transform, bool flag, u32 arg, u64* id);
void fn_71001ef038(UnkMapOwnerC_A1b71* scene, UnkMapEntry_A1b71* group);  // adds a group
bool fn_71001ef280(UnkScene* scene, bool flag, const u64* id, bool arg);  // passes a flag to a group
void fn_71001ef9a4(UnkUnit271Object* scene, bool flag);
void fn_71001f9bc0(void* group, const CStrId* id);  // a group's constructor
void fn_71001f9d74(UnkConditionList_b0235* group, const UnkCondition_b0235* member);  // removes a member
void fn_710020d0dc(UnkWidget_710020d0dc* self, UnkWidgetArg* id);  // a model node's constructor
void fn_710020c38c(UnkWidget_710020c38c* self, UnkWidgetArg* id);  // a light node's constructor
void fn_710020c46c(void* light, u32 type);

extern const u64 g_unk_7101648bd0 __attribute__((visibility("hidden")));  // the id of the group switched on first

// A cone's angle in degrees, kept within 0 and 180.
static inline f32 ConeAngle(f32 angle) {
    return angle <= 0.0f ? 0.0f : (angle > 180.0f ? 180.0f : angle);
}
static inline f32 HalfAngleCos(f32 angle) {
    return cosf((f32)((angle * 0.5f) * 3.141592653589793 / 180.0));
}
static inline f32 NotNegative(f32 v) { return v <= 0.0f ? 0.0f : v; }

// What a scene node draws with: a light's values.
struct UnkLightValues_l2004f4 {
    u8 pad_0x0[0x30];
    Vector3 direction;  // 0x30
    CVector4D ambient;  // 0x3c
    u8 pad_0x4c[0x30];
    f32 far_range;       // 0x7c
    f32 near_range;      // 0x80
    f32 inner_angle;     // 0x84
    f32 outer_angle;     // 0x88
    f32 inner_cos;       // 0x8c
    f32 outer_cos;       // 0x90
    u8 pad_0x94[0x50];
    f32 intensity;       // 0xe4
    f32 specular;        // 0xe8
    u8 pad_0xec[0xcc];
    bool dirty;          // 0x1b8
    u8 pad_0x1b9[0x3];
    bool field_0x1bc;
    bool field_0x1bd;
    u8 field_0x1be;

    void SetDirection(const Vector3& d) {
        direction = d;
        dirty = true;
    }
    void SetAmbient(const Vector3& c) {
        base::math::UnkVector4D v(NotNegative(c.x), NotNegative(c.y), NotNegative(c.z), 1.0f);
        fn_710007b518(&ambient, &v);
    }
    void SetNearRange(f32 v) {
        near_range = v;
        dirty = true;
    }
    void SetOuterAngle(f32 v) {
        f32 angle = ConeAngle(v);
        outer_angle = angle;
        outer_cos = HalfAngleCos(angle);
        dirty = true;
    }
    void SetInnerAngle(f32 v) {
        f32 angle = ConeAngle(v);
        inner_angle = angle;
        inner_cos = HalfAngleCos(angle);
    }
};
static_assert(__builtin_offsetof(UnkLightValues_l2004f4, dirty) == 0x1b8, "layout");
static_assert(__builtin_offsetof(UnkLightValues_l2004f4, field_0x1be) == 0x1be, "layout");

struct UnkLightData_l2004f4 {
    u8 pad_0x0[0x78];
    UnkLightValues_l2004f4* values;  // 0x78
    u8 pad_0x80[0x10];
    f32 intensity;            // 0x90
    f32 specular;             // 0x94
    CVector4D colour;         // 0x98
    f32 animation;            // 0xa8
    CVector4D shown_colour;   // 0xac

    void SetIntensity(f32 v) {
        intensity = v;
        values->intensity = v;
    }
    void SetSpecular(f32 v) {
        specular = v;
        values->specular = v;
    }
    void Show(const CVector4D& c) { fn_710007b518(&shown_colour, &c); }
    // Shows the light at its own colour and strength.
    void Restore() {
        Show(colour);
        values->specular = specular;
        values->intensity = intensity;
    }
    void SetAnimation(f32 v) {
        animation = v;
        Restore();
    }
    void SetColour(const CVector4D& c) {
        fn_710007b518(&colour, &c);
        Show(c);
        Restore();
    }
    void SetAmbient(const Vector3& c) {
        values->SetAmbient(c);
    }
    void SetDirection(const Vector3& d) {
        values->SetDirection(d);
        fn_71001bdc3c(this);
    }
    void SetNearRange(f32 v) {
        values->SetNearRange(v);
        fn_71001bdc3c(this);
    }
    void SetFarRange(f32 v) { values->far_range = v; }
    void SetOuterAngle(f32 v) { values->SetOuterAngle(v); }
    void SetInnerAngle(f32 v) { values->SetInnerAngle(v); }
};

struct UnkModelFlags_l2004f4 {
    u8 pad_0x0[0x35b];
    bool field_0x35b;
    bool field_0x35c;
    bool field_0x35d;
    u8 pad_0x35e[0x3];
    bool field_0x361;
};

// A scene's node: a model or a light.
struct UnkSceneNode_l2004f4 {
    virtual void vf_0x0();
    virtual void vf_0x8();  // the deleting destructor
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20(f32 v);
    virtual void vf_0x28(UnkScene* scene);
    virtual void vf_0x30(const Vector3* position);
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48(const Matrix44* transform);
    virtual void vf_0x50(bool flag);
    virtual void vf_0x58(bool flag);
    virtual void vf_0x60();
    virtual void vf_0x68();
    virtual void vf_0x70(bool flag);
    virtual void vf_0x78();
    virtual void vf_0x80();
    virtual void vf_0x88();
    virtual void vf_0x90();  // told that the resource changed
    virtual void vf_0x98(bool flag);
    virtual void vf_0xa0();
    virtual void vf_0xa8(bool flag);

    void* field_0x8;
    CStrId name;  // 0x10
    u8 pad_0x18[0x60];
    UnkResRef resource;  // 0x78
    u8 pad_0x80[0x88];

    void SetName(const CStrId& id) { name = id; }
    u64 Id() const { return name.data->Key(); }
};

struct UnkModelNode_l2004f4 : UnkSceneNode_l2004f4 {
    UnkModelFlags_l2004f4* model;  // 0x108
    u8 pad_0x110[0x8];

    void SetResource(const UnkResRef& r) {
        resource = r;
        vf_0x90();
    }
    UnkModelData* Data() const { return reinterpret_cast<UnkModelData*>(model); }
};
static_assert(sizeof(UnkModelNode_l2004f4) == 0x118, "layout");

struct UnkLightNode_l2004f4 : UnkSceneNode_l2004f4 {
    UnkLightData_l2004f4* data;  // 0x108
    u8 pad_0x110[0x8];
};
static_assert(sizeof(UnkLightNode_l2004f4) == 0x118, "layout");

// A group's member is a UnkCondition_b0235: `key` is the id of a scene node or of an instance of one,
// `field_0x8` the id as the file gives it. Its empty destructor makes the arrays move their elements one by one.

// Adds an empty member at the end.
static inline UnkCondition_b0235& AddMember(CRntVector<UnkCondition_b0235>& members) {
    u32 n = members.count + 1;
    members.Reserve(n);
    for (u32 i = members.count; i < n; ++i) {
        UnkCondition_b0235& member = members.data[i];
        member.key = -1;
        member.field_0x8 = -1;
        member.kind = 4;
    }
    members.count = n;
    UnkCondition_b0235* end = &members.data[n];
    return n ? end[-1] : *end;
}

// Reports a node no group of the file lists: nothing in this build.
static inline void ReportUngrouped(const UnkCondition_b0235&) {}

struct UnkGroup_l2004f4 {
    void* vtable;
    CStrId name;                             // 0x8
    CRntVector<UnkCondition_b0235> members;  // 0x10
};
static_assert(sizeof(UnkGroup_l2004f4) == 0x38, "layout");

// The bytes of a member, as the local array holds them.
struct UnkMemberSlot_l2004f4 {
    alignas(UnkCondition_b0235) u8 raw[sizeof(UnkCondition_b0235)];

    UnkCondition_b0235& Get() { return *reinterpret_cast<UnkCondition_b0235*>(raw); }
};

// A local array of members, freed when it goes out of scope.
struct UnkLocalMembers_l2004f4 : CRntVector<UnkMemberSlot_l2004f4> {
    explicit UnkLocalMembers_l2004f4(u32 n) {
        flags = 0x39;
        Reserve(n);
    }
    ~UnkLocalMembers_l2004f4() { Free(); }
    UnkCondition_b0235& At(u32 i) { return data[i].Get(); }
    // CRntVector's Reserve, with the elements moved as members.
    void Reserve(u32 n) {
        if (capacity < n) {
            UnkMemberSlot_l2004f4* p =
                static_cast<UnkMemberSlot_l2004f4*>(allocator->Allocate((u64)n * sizeof(UnkMemberSlot_l2004f4), 8, flags));
            if (data) {
                UnkCondition_b0235* src = &data->Get();
                UnkCondition_b0235* dst = &p->Get();
                for (u32 i = 0; i < count; ++i, ++dst, ++src) {
                    new (dst) UnkCondition_b0235(static_cast<UnkCondition_b0235&&>(*src));
                    src->~UnkCondition_b0235();
                }
                allocator->Free(data);
            }
            data = p;
            capacity = n;
        }
    }
    // Adds a member, growing as CRntVector's PushBackCopy does.
    void Add(u64 key, u64 file_id, u32 kind) {
        u32 n = count;
        u32 new_capacity = capacity;
        if (new_capacity <= n && step != 0)
            new_capacity = (n / step + 1) * step;
        if ((s32)n >= (s32)new_capacity)
            for (;;) {
            }
        Reserve(new_capacity);
        UnkCondition_b0235& member = At(count);
        member.key = key;
        member.field_0x8 = file_id;
        member.kind = kind;
        ++count;
    }
    // Removes the first member equal to `member`, shifting the later ones down.
    void RemoveFirst(const UnkCondition_b0235& member) {
        u32 n = count;
        for (u32 i = 0; i < n; ++i) {
            if (At(i).kind == member.kind && At(i).key == member.key) {
                u32 last = n - 1;
                for (u32 j = i; j < last; ++j)
                    At(j) = At(j + 1);
                count = last;
                return;
            }
        }
    }
};
struct UnkLocalIds_l2004f4 : CRntVector<u64> {
    UnkLocalIds_l2004f4() : CRntVector<u64>(0x39) {}
    ~UnkLocalIds_l2004f4() { Free(); }
};

// The pair a file is opened by, from its path.
struct UnkFileKey_l2004f4 : UnkStrPair_0x10 {
    explicit UnkFileKey_l2004f4(const char* path) { fn_710008d680(this, path); }
    ~UnkFileKey_l2004f4() { fn_710008d8e8(reinterpret_cast<UnkStrIdPathPair*>(this)); }
};

struct UnkLayer_l2004f4 {
    u8 pad_0x0[0x90];
    UnkSceneNode_l2004f4* fallback_light;  // 0x90
    u8 pad_0x98[0x38];
    u32 kind;   // 0xd0
    u32 index;  // 0xd4
    u8 pad_0xd8[0x10];
    CRntVector<UnkLightNode_l2004f4*> lights;  // 0xe8
    CRntString level;                         // 0x110
};
static_assert(__builtin_offsetof(UnkLayer_l2004f4, level) == 0x110, "layout");

static inline const char* TextOf(const CRntString& s) { return s.data ? s.data : g_empty_text; }
static inline CRntString Cat(const CRntString& a, const char* b) { return CRntString_ConcatCString(&a, b); }
static inline CRntString Cat(const char* a, const CRntString& b) { return CRntString_ConcatCStringFirst(a, &b); }
static inline void Assign(CRntString& s, const CRntString& other) { CRntString_Assign(&s, &other); }

// The registry that knows the game's files, created on first use.
static inline UnkRegistry_0x70* FileRegistry() {
    UnkRegistry_0x70* registry = g_unk_7101d4b5a0;
    if (!registry) {
        registry = static_cast<UnkRegistry_0x70*>(AllocateObject(0x70, 0x3f));
        fn_7100087388(registry);
        g_unk_7101d4b5a0 = registry;
    }
    return registry;
}

static inline bool FileExists(const CRntString& path) {
    return fn_7100087850(FileRegistry(), &static_cast<const UnkFileKey_l2004f4&>(UnkFileKey_l2004f4(TextOf(path))));
}

static inline void OpenFile(base::global::CRntFile* file, const UnkFileKey_l2004f4& key, const CRntString& mode) {
    fn_710007c1ac(reinterpret_cast<UnkFileReader*>(file), &key, &mode);
}

static inline UnkModelNode_l2004f4* CreateModel() {
    UnkModelNode_l2004f4* model = static_cast<UnkModelNode_l2004f4*>(AllocateObject(0x118, 0x32));
    fn_710020d0dc(reinterpret_cast<UnkWidget_710020d0dc*>(model), reinterpret_cast<UnkWidgetArg*>(&g_empty_str_id));
    return model;
}

// A light of the file's kind; none for a kind there is no light for.
static inline UnkLightNode_l2004f4* CreateLight(u32 kind, CStrId& id) {
    UnkLightNode_l2004f4* light = static_cast<UnkLightNode_l2004f4*>(AllocateObject(0x118, 0x33));
    fn_710020c38c(reinterpret_cast<UnkWidget_710020c38c*>(light), reinterpret_cast<UnkWidgetArg*>(&id));
    if (light) {
        switch (kind) {
        case 1:
            fn_710020c46c(light, 4);
            break;
        case 2:
            fn_710020c46c(light, 3);
            break;
        case 3:
            fn_710020c46c(light, 2);
            break;
        case 5:
            fn_710020c46c(light, 1);
            break;
        default:
            light->vf_0x8();
            light = nullptr;
            break;
        }
    }
    return light;
}

// CLEANUP(steering): raw storage for the local array's elements (UnkMemberSlot_l2004f4): the old array's pointer
// stays one value for the null test, the move and the Free, which settles the registers of the whole function
void* fn_71002004f4(UnkItem* item, void* arg1, void* arg2, void* arg3, bool) {
    UnkLayer_l2004f4* self = reinterpret_cast<UnkLayer_l2004f4*>(item);
    char* memory = static_cast<char*>(AllocateObject(0x160, 0x39));
    fn_71001edcc8(memory, self->kind, self->index);
    fn_71001ee578(memory);
    fn_71001ffea8(reinterpret_cast<char*>(self), memory);
    UnkScene* scene = reinterpret_cast<UnkScene*>(memory);
    if (self->kind == 1) {
        const char* root = static_cast<const char*>(arg1);
        const char* area = static_cast<const char*>(arg2);
        const char* level = static_cast<const char*>(arg3);
        if (area && level) {
            CRntString area_name(area);
            CRntString level_name(level);
            if (!CRntString_EqualsCString(&area_name, g_empty_text) && !CRntString_EqualsCString(&level_name, g_empty_text)) {
                Assign(self->level, level_name);

                CRntString path("maps/levels/");
                Assign(path, Cat(Cat(Cat(Cat(Cat(Cat(Cat(root, path), area), "/"), level), "/"), level), ".bmssd"));
                if (FileExists(path)) {
                    UnkScopedRntFile file(0x16, nullptr);
                    OpenFile(&file, UnkFileKey_l2004f4(TextOf(path)), CRntString("rb"));
                    CRntFile_Seek(&file, 8, 0);

                    u32 capacity = fn_71001f0384(scene);
                    UnkLocalMembers_l2004f4 ungrouped(capacity);

                    s32 n = 0;
                    fn_710007c70c(&file, &n, 4);
                    for (s32 i = 0; i < n; ++i) {
                        const char* name;
                        bool flag_a, flag_b, flag_c;
                        u32 field_0x154;
                        bool placed;
                        Vector3 position(0.0f, 0.0f, 0.0f);
                        Vector3 angles(0.0f, 0.0f, 0.0f);
                        Vector3 scale(1.0f, 1.0f, 1.0f);
                        CRntFile_ReadCString(&file, &name);
                        CRntFile_Read(&file, &flag_a, 1, 1);
                        CRntFile_Read(&file, &flag_b, 1, 1);
                        CRntFile_Read(&file, &flag_c, 1, 1);
                        CRntFile_Read(&file, &field_0x154, 4, 1);
                        CRntFile_Read(&file, &placed, 1, 1);
                        CRntFile_Read(&file, &position, 0xc, 1);
                        CRntFile_Read(&file, &angles, 0xc, 1);
                        CRntFile_Read(&file, &scale, 0xc, 1);

                        CRntString model_path("maps/levels/");
                        Assign(model_path, Cat(Cat(Cat(Cat(Cat(Cat(Cat(root, model_path), area), "/"), level), "/models/"), name), ".bcmdl"));
                        UnkModelNode_l2004f4* model = CreateModel();
                        model->vf_0x10();
                        UnkResKey key(g_unk_716e453ff8.name, UnkPathId_ovb0109(model_path).id);
                        UnkResRef resource = fn_71000ead80(g_unk_7101d472f8, &key, 1, nullptr);
                        if (resource.ptr) {
                            model->SetResource(resource);
                            model->SetName(CStrId(name, true));
                            model->model->field_0x35b = true;
                            fn_71001ee924(reinterpret_cast<char*>(scene), reinterpret_cast<char*>(model));
                            model->vf_0x28(scene);
                            model->vf_0x58(flag_a);
                            model->vf_0x50(true);
                            if (placed) {
                                Matrix44 transform = fn_71000791a8(position, angles, scale);
                                model->vf_0x48(&transform);
                            }
                            model->vf_0x20(0.1f);
                            model->vf_0x50(false);
                            model->model->field_0x35c = true;
                            model->model->field_0x35d = true;
                            if (!model->model->field_0x361)
                                model->vf_0x70(false);
                            u64 id = model->Id();
                            ungrouped.Add(id, id, 0);
                        } else {
                            model->vf_0x18();
                            if (model)
                                model->vf_0x8();
                        }
                    }

                    bool missing = false;
                    fn_710007c70c(&file, &n, 4);
                    UnkLocalIds_l2004f4 instances;
                    if (n > 0) {
                        instances.Reserve(capacity);
                        CRntString objects("maps/objects/");
                        for (s32 i = 0; i < n; ++i) {
                            const char* name;
                            s32 count = 0;
                            CRntFile_ReadCString(&file, &name);
                            CRntFile_Read(&file, &count, 4, 1);
                            CRntString model_path = Cat(Cat(Cat(Cat(Cat(root, objects), name), "/"), name), ".bcmdl");
                            UnkModelNode_l2004f4* model = CreateModel();
                            model->vf_0x10();
                            UnkResKey key(g_unk_716e453ff8.name, UnkPathId_ovb0109(model_path).id);
                            UnkResRef resource = fn_71000ead80(g_unk_7101d472f8, &key, 1, nullptr);
                            bool loaded = false;
                            if (resource.ptr) {
                                model->SetResource(resource);
                                model->SetName(CStrId(name, true));
                                model->model->field_0x35b = true;
                                fn_71001ee924(reinterpret_cast<char*>(scene), reinterpret_cast<char*>(model));
                                model->vf_0x28(scene);
                                model->vf_0x58(false);
                                model->vf_0x50(false);
                                fn_71001c0968(model->Data(), true);
                                model->model->field_0x35c = true;
                                model->model->field_0x35d = true;
                                loaded = true;
                            } else {
                                missing = true;
                            }

                            u64 id = 0;
                            Vector3 position(0.0f, 0.0f, 0.0f);
                            Vector3 angles(0.0f, 0.0f, 0.0f);
                            Vector3 scale(0.0f, 0.0f, 0.0f);
                            for (s32 j = 0; j < count; ++j) {
                                CRntFile_Read(&file, &position, 0xc, 1);
                                CRntFile_Read(&file, &angles, 0xc, 1);
                                CRntFile_Read(&file, &scale, 0xc, 1);
                                if (loaded) {
                                    Matrix44 transform = fn_71000791a8(position, angles, scale);
                                    if (fn_71001eef90(scene, model->Data(), &transform, false, 0, &id)) {
                                        instances.PushBack(id);
                                        ungrouped.Add(id, id, 1);
                                    }
                                }
                            }
                        }
                    }

                    // A list of names nothing here uses.
                    fn_710007c70c(&file, &n, 4);
                    for (s32 i = 0; i < n; ++i) {
                        const char* unused;
                        CRntFile_ReadCString(&file, &unused);
                    }

                    fn_710007c70c(&file, &n, 4);
                    for (s32 i = 0; i < n; ++i) {
                        const char* name;
                        bool flag_a = false;
                        bool flag_b = true;
                        u8 flag_c = 0;
                        f32 field_0x148 = 0.0f;
                        f32 intensity = 0.0f;
                        f32 specular = 0.0f;
                        bool flag_d = false;
                        bool flag_e = true;
                        f32 animation = 0.0f;
                        u32 kind;
                        Vector3 ambient(0.0f, 0.0f, 0.0f);
                        Vector3 position(0.0f, 0.0f, 0.0f);
                        Vector3 direction(0.0f, 0.0f, 0.0f);
                        CVector4D colour = {0.0f, 0.0f, 0.0f, 0.0f};
                        f32 near_range, far_range, outer_angle, inner_angle;
                        CRntFile_ReadCString(&file, &name);
                        CRntFile_Read(&file, &flag_a, 1, 1);
                        CRntFile_Read(&file, &flag_b, 1, 1);
                        CRntFile_Read(&file, &flag_c, 1, 1);
                        CRntFile_Read(&file, &field_0x148, 4, 1);
                        CRntFile_Read(&file, &intensity, 4, 1);
                        CRntFile_Read(&file, &specular, 4, 1);
                        CRntFile_Read(&file, &flag_d, 1, 1);
                        CRntFile_Read(&file, &flag_e, 1, 1);
                        CRntFile_Read(&file, &animation, 4, 1);
                        CRntFile_Read(&file, &colour, 0x10, 1);
                        CRntFile_Read(&file, &kind, 4, 1);
                        CRntFile_Read(&file, &ambient, 0xc, 1);
                        CRntFile_Read(&file, &position, 0xc, 1);
                        CRntFile_Read(&file, &direction, 0xc, 1);
                        CRntFile_Read(&file, &near_range, 4, 1);
                        CRntFile_Read(&file, &far_range, 4, 1);
                        CRntFile_Read(&file, &outer_angle, 4, 1);
                        CRntFile_Read(&file, &inner_angle, 4, 1);

                        self->lights.Reserve(n);
                        CStrId id(name, true);
                        const u32 type = kind;
                        UnkLightNode_l2004f4* light = CreateLight(type, id);
                        if (!light)
                            continue;
                        light->vf_0x10();
                        UnkLightData_l2004f4* data = light->data;
                        light->SetName(id);
                        light->vf_0x28(scene);
                        light->vf_0x98(flag_a);
                        light->vf_0xa8(flag_b);
                        fn_71001ee924(reinterpret_cast<char*>(scene), reinterpret_cast<char*>(light));
                        light->vf_0x70(true);
                        data->SetIntensity(intensity);
                        data->SetSpecular(specular);
                        data->values->field_0x1bc = flag_d;
                        data->values->field_0x1bd = flag_e;
                        data->SetAnimation(animation);
                        data->SetColour(colour);
                        data->values->field_0x1be = flag_c & 1;
                        data->SetAmbient(ambient);
                        switch (type) {
                        case 1:
                            light->vf_0x30(&position);
                            data->SetDirection(direction);
                            break;
                        case 2:
                            light->vf_0x30(&position);
                            data->SetDirection(direction);
                            data->SetNearRange(near_range);
                            data->SetFarRange(far_range);
                            data->SetOuterAngle(outer_angle);
                            data->SetInnerAngle(inner_angle);
                            break;
                        case 3:
                            light->vf_0x30(&position);
                            data->SetNearRange(near_range);
                            data->SetFarRange(far_range);
                            break;
                        case 5:
                            light->vf_0x30(&position);
                            data->SetDirection(direction);
                            data->SetNearRange(near_range);
                            data->SetFarRange(far_range);
                            break;
                        default:
                            continue;
                        }
                        light->vf_0x50(true);
                        light->vf_0x20(0.0f);
                        light->vf_0x50(false);
                        u64 light_id = light->Id();
                        ungrouped.Add(light_id, light_id, 2);
                    }
                    if (n == 0 && self->fallback_light)
                        self->fallback_light->vf_0x50(true);

                    fn_710007c70c(&file, &n, 4);
                    for (s32 i = 0; i < n; ++i) {
                        const char* unused;
                        CRntFile_ReadCString(&file, &unused);
                    }

                    s32 group_count = 0;
                    fn_710007c70c(&file, &group_count, 4);
                    if (group_count > 0 && !missing) {
                        for (s32 i = 0; i < group_count; ++i) {
                            const char* name;
                            u32 member_count;
                            s32 kind_count;
                            CRntFile_ReadCString(&file, &name);
                            CRntFile_Read(&file, &member_count, 4, 1);
                            CRntFile_Read(&file, &kind_count, 4, 1);
                            CStrId id(name, true);
                            UnkGroup_l2004f4* group = static_cast<UnkGroup_l2004f4*>(AllocateObject(0x38, 0x39));
                            fn_71001f9bc0(group, &id);
                            fn_71001ef038(reinterpret_cast<UnkMapOwnerC_A1b71*>(scene), reinterpret_cast<UnkMapEntry_A1b71*>(group));
                            group->members.Reserve(member_count);
                            for (s32 j = 0; j < kind_count; ++j) {
                                u32 kind;
                                s32 count = 0;
                                CRntFile_Read(&file, &kind, 4, 1);
                                CRntFile_Read(&file, &count, 4, 1);
                                const u32 member_kind = kind;
                                for (s32 k = 0; k < count; ++k) {
                                    u64 value;
                                    CRntFile_Read(&file, &value, 8, 1);
                                    UnkCondition_b0235& member = AddMember(group->members);
                                    // An instance is listed by its place in the file.
                                    const u64 file_id = value;
                                    u64 member_id = file_id;
                                    if (member_kind == 1)
                                        member_id = (u32)file_id < instances.count ? instances.GrowAt((u32)file_id) : -1;
                                    if (member_id != -1) {
                                        member.kind = member_kind;
                                        member.key = member_id;
                                        member.field_0x8 = file_id;
                                        ungrouped.RemoveFirst(member);
                                    } else {
                                        fn_71001f9d74(reinterpret_cast<UnkConditionList_b0235*>(group), &member);
                                    }
                                }
                            }
                        }
                    }
                    for (UnkMemberSlot_l2004f4& slot : ungrouped)
                        ReportUngrouped(slot.Get());
                    fn_71001ef280(scene, true, &g_unk_7101648bd0, false);
                    fn_71001ef9a4(reinterpret_cast<UnkUnit271Object*>(scene), false);
                }
            }
        }
    }
    return scene;
}
