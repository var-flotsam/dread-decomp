// msapi::res::CRenderRes's unit: after the base load, makes the data object for the four-character tag at the
// start of the buffer, stores its kind and answers whether data exists. Names and layouts are placeholders.
#include "base/global/CRntVector.h"
#include "game/msapi/res/CRenderRes.h"
#include "types.h"

extern char g_unk_716e454378[] __attribute__((visibility("hidden")));

struct UnkRes_l0e8fa8;
struct UnkResLoadRequest_l0e8fa8;
bool fn_71000e8fa8(UnkRes_l0e8fa8* self, UnkResLoadRequest_l0e8fa8* request);

struct UnkRenderBuffer_l1b27ac {
    virtual ~UnkRenderBuffer_l1b27ac();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual const u32* Contents();  // 0x28
    virtual void vf_0x30();
    virtual void* MutableContents();  // 0x38
};

struct UnkRenderResPart_l1b27ac {
    u8 pad_0x0[0x48];
};

struct UnkRenderRes_l1b27ac;

struct UnkResAt0_l1b27ac {
    UnkRenderRes_l1b27ac* owner;
};
struct UnkResAt8_l1b27ac {
    u8 pad_0x0[0x8];
    UnkRenderRes_l1b27ac* owner;
};
struct UnkResAt10_l1b27ac {
    u8 pad_0x0[0x10];
    UnkRenderRes_l1b27ac* owner;
    u8 pad_0x18[0x10];
    u64 begin;  // 0x28
    u64 end;  // 0x30
};
struct UnkResAt20_l1b27ac {
    u8 pad_0x0[0x20];
    UnkRenderRes_l1b27ac* owner;
};
struct UnkTexture_l1b27ac {
    u8 pad_0x0[0x8];
    UnkRenderRes_l1b27ac* owner;
    u64 field_0x10;
};

struct UnkHolder_l1b27ac {
    virtual void vf_0x0();
    virtual void vf_0x8();
    virtual void vf_0x10();
    virtual void vf_0x18();
    virtual void vf_0x20();
    virtual void vf_0x28();
    virtual void vf_0x30();
    virtual void vf_0x38();
    virtual void vf_0x40();
    virtual void vf_0x48(void* x1);
};

struct UnkRenderRes_l1b27ac {
    u8 pad_0x0[0x10];
    UnkRenderResPart_l1b27ac field_0x10;
    UnkRenderBuffer_l1b27ac* buffer;  // 0x58
    u8 pad_0x60[0x8];
    u64 size;  // 0x68
    void* data;  // 0x70
    s32 kind;  // 0x78
    u8 pad_0x7c[0x4];
    void* field_0x80;
    u64 field_0x88;
};
static_assert(__builtin_offsetof(UnkRenderRes_l1b27ac, buffer) == 0x58, "layout");
static_assert(__builtin_offsetof(UnkRenderRes_l1b27ac, kind) == 0x78, "layout");
static_assert(__builtin_offsetof(UnkRenderRes_l1b27ac, field_0x80) == 0x80, "layout");

void fn_71001accc8(void* self, void* source);
void fn_71001acd88(void* self, UnkRenderResPart_l1b27ac* x1);
struct UnkResTable_b0253;
void fn_71001afcc4(UnkResTable_b0253* self, void* source);
struct UnkProgramResource_l1b0050;
void fn_71001b0050(UnkProgramResource_l1b0050* self, void*);
void fn_71001b3694(void* self, void* source);
struct UnkTrackedTarget_71001b387c;
void fn_71001b387c(UnkTrackedTarget_71001b387c* self, void*);
struct UnkShiftOwner_l1b39c4;
bool fn_71001b39c4(UnkShiftOwner_l1b39c4* self, u64 from, u64 to);
void fn_71001aa3c0(void* self, void* source);
void fn_71001aa410(void* self, UnkRenderResPart_l1b27ac* x1);
void fn_71001aae68(void* self, void* source);
struct UnkLinkOwner_l1aaf80;
void fn_71001aaf80(UnkLinkOwner_l1aaf80* self, void*);
void fn_71001aed18(void* self, void* source);
void fn_71001aed84(void* self, UnkRenderResPart_l1b27ac* x1);
void fn_71001ab928(void* self, void* source);
struct UnkGlyphIndex_l1ab9e4;
void fn_71001ab9e4(UnkGlyphIndex_l1ab9e4* self, void*);
void fn_71001ac1e8(void* self, void* source);
void fn_71001ac238(void* self, UnkRenderResPart_l1b27ac* x1);
void fn_71001b2c18(UnkRenderRes_l1b27ac* self);
UnkHolder_l1b27ac* fn_7100224c54(UnkPlayer* player, u32 index);

static inline void* NewData(u64 size) { return AllocateFrom(size, 0x3b, 0x80, nullptr); }

bool fn_71001b27ac(UnkRenderRes_l1b27ac* self, UnkResLoadRequest_l0e8fa8* request) {
    if (!fn_71000e8fa8(reinterpret_cast<UnkRes_l0e8fa8*>(self), request))
        return false;
    const u32* header = self->buffer->Contents();
    if (!header) {
        self->kind = -1;
        return self->data != nullptr;
    }
    switch (__builtin_bswap32(*header)) {
    case 'MUCT': {
        self->kind = 7;
        void* source = self->buffer->MutableContents();
        auto* data = static_cast<UnkResAt8_l1b27ac*>(NewData(0x40));
        fn_71001ab928(data, source);
        data->owner = self;
        fn_71001ab9e4(reinterpret_cast<UnkGlyphIndex_l1ab9e4*>(data), &self->field_0x10);
        self->data = data;
        break;
    }
    case 'MFNT': {
        self->kind = 4;
        void* source = self->buffer->MutableContents();
        auto* data = static_cast<UnkResAt8_l1b27ac*>(NewData(0x38));
        fn_71001aae68(data, source);
        data->owner = self;
        fn_71001aaf80(reinterpret_cast<UnkLinkOwner_l1aaf80*>(data), &self->field_0x10);
        self->data = data;
        break;
    }
    case 'MSHD': {
        self->kind = 1;
        void* source = self->buffer->MutableContents();
        auto* data = static_cast<UnkResAt0_l1b27ac*>(NewData(0x1298));
        fn_71001afcc4(reinterpret_cast<UnkResTable_b0253*>(data), source);
        data->owner = self;
        fn_71001b0050(reinterpret_cast<UnkProgramResource_l1b0050*>(data), &self->field_0x10);
        self->data = data;
        break;
    }
    case 'MMDL': {
        self->kind = 0;
        void* source = self->buffer->MutableContents();
        auto* data = static_cast<UnkResAt10_l1b27ac*>(NewData(0x38));
        fn_71001accc8(data, source);
        data->owner = self;
        fn_71001acd88(data, &self->field_0x10);
        self->data = data;
        self->size += data->end - data->begin;
        break;
    }
    default:
        self->kind = -1;
        break;
    case 'MSUR':
        self->kind = 8;
        self->data = self->buffer;
        break;
    case 'MTXT': {
        self->kind = 2;
        fn_71001b2c18(self);
        void* source = self->field_0x80;
        if (!source)
            source = self->buffer->MutableContents();
        auto* data = static_cast<UnkTexture_l1b27ac*>(NewData(0x40));
        fn_71001b3694(data, source);
        data->owner = self;
        fn_71001b387c(reinterpret_cast<UnkTrackedTarget_71001b387c*>(data), &self->field_0x10);
        self->data = data;
        if (self->field_0x88)
            self->size = self->field_0x88;
        fn_71001b39c4(reinterpret_cast<UnkShiftOwner_l1b39c4*>(data), data->field_0x10, 0);
        data->field_0x10 = 0;
        if (self->buffer) {
            delete self->buffer;
            self->buffer = nullptr;
        }
        if (self->field_0x80) {
            if (self->field_0x80 != g_unk_716e454378)
                fn_7100224c54(g_unk_716e554378, 0)->vf_0x48(self->field_0x80);
            self->field_0x80 = nullptr;
            self->field_0x88 = 0;
        }
        break;
    }
    case 'MCAN': {
        self->kind = 3;
        void* source = self->buffer->MutableContents();
        auto* data = static_cast<UnkResAt8_l1b27ac*>(NewData(0x18));
        fn_71001aa3c0(data, source);
        data->owner = self;
        fn_71001aa410(data, &self->field_0x10);
        self->data = data;
        break;
    }
    case 'MPSY': {
        self->kind = 5;
        void* source = self->buffer->MutableContents();
        auto* data = static_cast<UnkResAt20_l1b27ac*>(NewData(0x28));
        fn_71001aed18(data, source);
        data->owner = self;
        fn_71001aed84(data, &self->field_0x10);
        self->data = data;
        break;
    }
    case 'MLTG': {
        self->kind = 6;
        void* source = self->buffer->MutableContents();
        auto* data = static_cast<UnkResAt10_l1b27ac*>(NewData(0x18));
        fn_71001ac1e8(data, source);
        data->owner = self;
        fn_71001ac238(data, &self->field_0x10);
        self->data = data;
        break;
    }
    }
    return self->data != nullptr;
}
