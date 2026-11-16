#pragma once

#include <fstream>
#include <cstdint>


enum Coff_HeaderFlags : uint16_t {
    RELOC_STRIPPED  = 0x0001,
    EXECUTABLE      = 0x0002,
    LINES_STRIPPED  = 0x0004,
    SYM_STRIPPED    = 0x0008,
    LITTLE_16BIT    = 0x0080,
    LITTLE_32BIT    = 0x0100
};
enum Coff_SectionFlags : uint32_t {
    NORMAL  = 0x00000000,
    DUMMY   = 0x00000001,
    NOLOAD  = 0x00000002,
    GROUPED = 0x00000004,
    PADDING = 0x00000008,
    COPY    = 0x00000010,
    TEXT    = 0x00000020,
    DATA    = 0x00000040,
    BSS     = 0x00000080,
    COMMENT = 0x00000200,
    OVERLAY = 0x00000400,
    LIB     = 0x00000800
};
enum Coff_UnixSignature : uint16_t {
    CONTIGUOUS          = 0x0107,
    CONTIGUOUS_READONLY = 0x0108,
    PAGEABLE            = 0x010B,
    SHARED_OBJECT       = 0x0123
};
enum Coff_RelocationType : uint16_t {
    ABSOLUTE        = 0x0000,
    DIRECT_16BIT    = 0x0001,
    RELATIVE_16BIT  = 0x0002,
    DIRECT_32BIT    = 0x0006,
    SEGMENT_32BIT   = 0x0009,
    EIP_32BIT       = 0x0014
};
constexpr uint16_t SECTION_NUM_DEBUG    = -2;
constexpr uint16_t SECTION_NUM_ABSOLUTE = -1;
constexpr uint16_t SECTION_NUM_EXTERNAL = 0;
enum Coff_SymbolBaseType : uint8_t {    // 4-bit field
    UNASSIGNED      = 0x0,
    ARG             = 0x1,
    CHAR            = 0x2,
    SHORT           = 0x3,
    INT             = 0x4,
    LONG            = 0x5,
    FLOAT           = 0x6,
    DOUBLE          = 0x7,
    STRUCT          = 0x8,
    UNION           = 0x9,
    ENUM            = 0xa,
    ENUM_MEM        = 0xb,
    UNSIGNED_CHAR   = 0xc,
    UNSIGNED_SHORT  = 0xd,
    UNSIGNED_INT    = 0xe,
    UNSIGNED_LONG   = 0xf,
};
enum Coff_SymbolDerivedType : uint8_t { // 2-bit field
    BASE_ONLY   = 0b00,
    POINTER     = 0b01,
    FUNCTION    = 0b10,
    ARRAY       = 0b11,
};
enum Coff_SymbolClass : uint8_t {
    FUNCTION_END        = 0xFF,
    NONE                = 0x00,
    AUTO                = 0x01,
    EXTERN              = 0x02,
    STATIC              = 0x03,
    REGISTER            = 0x04,
    EXTERN_DEF          = 0x05,
    LABEL               = 0x06,
    UNKNOWN_LABEL       = 0x07,
    STRUCT_MEMBER       = 0x08,
    ARGUMENT            = 0x09,
    STRUCT_TAG          = 0x0a,
    UNION_MEMBER        = 0x0b,
    UNION_TAG           = 0x0c,
    TYPEDEF             = 0x0d,
    UNKNOWN_STATIC      = 0x0e,
    ENUM_TAG            = 0x0f,
    ENUM_MEMBER         = 0x10,
    REGISTER_ARGUMENT   = 0x11,
    BITFIELD            = 0x12,
    BLOCK               = 0x64,
    FUNCTION_START      = 0x65,
    STRUCTURE_END       = 0x66,
    FILENAME            = 0x67,
    LINE                = 0x68,
    DUPLICATE           = 0x69,
    HIDDEN              = 0x6a,
};

typedef struct {
    uint16_t sig;
    uint16_t sectionCount;
    uint32_t timestamp;
    uint32_t symAddr;
    uint32_t symCount;
    uint16_t sysDataSize;
    uint16_t flags;
} Coff_Header;
typedef struct {
    Coff_UnixSignature sig;
    uint16_t version;
    uint32_t textSize;
    uint32_t dataSize;
    uint32_t bssSize;
    uint32_t entryPtr;
    uint32_t textPtr;
    uint32_t dataPtr;
} Coff_UnixData;
typedef struct {
    char name[8];
    uint32_t realPtr;
    uint32_t virtPtr;
    uint32_t size;
    uint32_t addr;
    uint32_t relocAddr;
    uint32_t linesAddr;
    uint16_t relocCount;
    uint16_t linesCount;
    uint32_t flags;
} Coff_SectionEntry;
typedef struct {
    uint32_t virtPtr;
    uint32_t sym;
    Coff_RelocationType type;
} Coff_Relocation;
typedef struct {
    uint32_t ptr;
    uint16_t num;
} Coff_Line;
typedef struct {
    unsigned char* data;
    Coff_Relocation* relocs;
    Coff_Line* lines;
} Coff_Section;
typedef struct {
    char name[8];
    uint32_t value;
    uint16_t sectionNum;
    uint16_t type;
    Coff_SymbolClass cls;
    uint8_t auxCount;
} Coff_Symbol;
typedef struct {
    char str[14];
} Coff_AuxSymbolFilename;
typedef struct {
    uint32_t size;
    uint16_t relocCount;
    uint16_t linesCount;
} Coff_AuxSymbolSection;
typedef struct {
    unsigned char pad0[6];
    uint16_t size;
    unsigned char pad1[4];
    uint32_t nextSym;
} Coff_AuxSymbolTag;
typedef struct {
    uint32_t tag;
    unsigned char pad[2];
    uint16_t size;
} Coff_AuxSymbolStructure;
typedef struct {
    uint32_t tag;
    uint32_t size;
    uint32_t addr;
    uint32_t nextSym;
    uint16_t vector;
} Coff_AuxSymbolFunction;
typedef struct {
    uint32_t tag;
    uint16_t line;
    uint16_t size;
    uint16_t dim0;
    uint16_t dim1;
    uint16_t dim2;
    uint16_t dim3;
} Coff_AuxSymbolArray;
typedef struct {
    unsigned char pad[4];
    uint16_t line;
} Coff_AuxSymbolScopeStart;
typedef struct {
    unsigned char pad0[4];
    uint16_t line;
    unsigned char pad1[6];
    uint32_t nextSym;
} Coff_AuxSymbolScopeEnd;
typedef struct {
    uint32_t tag;
    unsigned char pad[2];
    uint16_t size;
} Coff_AuxSymbolAggregate;
typedef struct {
    Coff_Header header;
    unsigned char* sysData;
    Coff_SectionEntry* sectionTable;
    Coff_Section* sections;
    Coff_Symbol* syms;
    uint32_t strTableSize;
    char* strTable;
} Coff;

Coff* coff_parse(std::ifstream& f);
Coff_UnixData coff_get_unix_data(const Coff& c);
char* coff_get_str(const Coff& c, char* s);
void coff_destroy(Coff* s);


// Enum helpers
inline std::string headerFlags_to_str(uint16_t x)
{
    std::string s;

    if (x & RELOC_STRIPPED) s += "RELOC_STRIPPED\n";
    if (x & EXECUTABLE)     s += "EXECUTABLE\n";
    if (x & LINES_STRIPPED) s += "LINES_STRIPPED\n";
    if (x & SYM_STRIPPED)   s += "SYM_STRIPPED\n";
    if (x & LITTLE_16BIT)   s += "LITTLE_16BIT\n";
    if (x & LITTLE_32BIT)   s += "LITTLE_32BIT\n";

    if (!s.empty())
        s.pop_back();
    return s;
}

inline std::string sectionFlags_to_str(uint16_t x)
{
    std::string s;

    if (x & NORMAL)     s += "NORMAL\n";
    if (x & DUMMY)      s += "DUMMY\n";
    if (x & NOLOAD)     s += "NOLOAD\n";
    if (x & GROUPED)    s += "GROUPED\n";
    if (x & PADDING)    s += "PADDING\n";
    if (x & COPY)       s += "COPY\n";
    if (x & TEXT)       s += "TEXT\n";
    if (x & DATA)       s += "DATA\n";
    if (x & BSS)        s += "BSS\n";
    if (x & COMMENT)    s += "COMMENT\n";
    if (x & OVERLAY)    s += "OVERLAY\n";
    if (x & LIB)        s += "LIB\n";

    if (!s.empty())
        s.pop_back();
    return s;
}

inline std::string relocType_to_str(uint16_t x)
{
    if (x == ABSOLUTE)          return "ABSOLUTE";
    if (x == DIRECT_16BIT)      return "DIRECT_16BIT";
    if (x == RELATIVE_16BIT)    return "RELATIVE_16BIT";
    if (x == DIRECT_32BIT)      return "DIRECT_32BIT";
    if (x == SEGMENT_32BIT)     return "SEGMENT_32BIT";
    if (x == EIP_32BIT)         return "EIP_32BIT";
    return "UNKNOWN";
}

inline std::string symbolClass_to_str(uint16_t x)
{
    switch (x)
    {
        case FUNCTION_END:      return "FUNCTION_END";
        case NONE:              return "NONE";
        case AUTO:              return "AUTO";
        case EXTERN:            return "EXTERN";
        case STATIC:            return "STATIC";
        case REGISTER:          return "REGISTER";
        case EXTERN_DEF:        return "EXTERN_DEF";
        case LABEL:             return "LABEL";
        case UNKNOWN_LABEL:     return "UNKNOWN_LABEL";
        case STRUCT_MEMBER:     return "STRUCT_MEMBER";
        case ARGUMENT:          return "ARGUMENT";
        case STRUCT_TAG:        return "STRUCT_TAG";
        case UNION_MEMBER:      return "UNION_MEMBER";
        case UNION_TAG:         return "UNION_TAG";
        case TYPEDEF:           return "TYPEDEF";
        case UNKNOWN_STATIC:    return "UNKNOWN_STATIC";
        case ENUM_TAG:          return "ENUM_TAG";
        case ENUM_MEMBER:       return "ENUM_MEMBER";
        case REGISTER_ARGUMENT: return "REGISTER_ARGUMENT";
        case BITFIELD:          return "BITFIELD";
        case BLOCK:             return "BLOCK";
        case FUNCTION_START:    return "FUNCTION_START";
        case STRUCTURE_END:     return "STRUCTURE_END";
        case FILENAME:          return "FILENAME";
        case LINE:              return "LINE";
        case DUPLICATE:         return "DUPLICATE";
        case HIDDEN:            return "HIDDEN";
        default:                return "UNKNOWN";
    }
}
