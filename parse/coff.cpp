#include "coff.hpp"
#include <string>


Coff* coff_parse(std::ifstream& f)
{
    auto s = new Coff;
    f.read(reinterpret_cast<char*>(&s->header), 2*sizeof(uint16_t));
    f.read(reinterpret_cast<char*>(&s->header.timestamp), 3*sizeof(uint32_t));
    f.read(reinterpret_cast<char*>(&s->header.sysDataSize), 2*sizeof(uint16_t));
    s->sysData = nullptr;
    if (s->header.sysDataSize != 0)
    {
        s->sysData = new unsigned char[s->header.sysDataSize];
        f.read(reinterpret_cast<char*>(s->sysData), s->header.sysDataSize);
    }
    s->sectionTable = new Coff_SectionEntry[s->header.sectionCount];
    for (uint16_t i=0; i < s->header.sectionCount; i++)
    {
        f.read(reinterpret_cast<char*>(&s->sectionTable[i]), 8);
        f.read(reinterpret_cast<char*>(&s->sectionTable[i].realPtr), 6*sizeof(uint32_t));
        f.read(reinterpret_cast<char*>(&s->sectionTable[i].relocCount), 2*sizeof(uint16_t));
        f.read(reinterpret_cast<char*>(&s->sectionTable[i].flags), 1*sizeof(uint32_t));
    }
    s->sections = new Coff_Section[s->header.sectionCount];
    for (uint16_t i=0; i < s->header.sectionCount; i++)
    {
        s->sections[i].data = nullptr;
        s->sections[i].relocs = nullptr;
        s->sections[i].lines = nullptr;
        if (s->sectionTable[i].addr != 0)
        {
            f.seekg(s->sectionTable[i].addr, std::ios::beg);
            s->sections[i].data = new unsigned char[s->sectionTable[i].size];
            f.read(reinterpret_cast<char*>(s->sections[i].data), s->sectionTable[i].size);
        }
        if (s->sectionTable[i].relocAddr != 0)
        {
            f.seekg(s->sectionTable[i].relocAddr, std::ios::beg);
            s->sections[i].relocs = new Coff_Relocation[s->sectionTable[i].relocCount];
            for (uint16_t j=0; j < s->sectionTable[i].relocCount; j++)
            {
                f.read(reinterpret_cast<char*>(&s->sections[i].relocs[j]), 2*sizeof(uint32_t));
                f.read(reinterpret_cast<char*>(&s->sections[i].relocs[j].type), sizeof(uint16_t));
            }
        }
        if (s->sectionTable[i].linesAddr != 0)
        {
            f.seekg(s->sectionTable[i].linesAddr, std::ios::beg);
            s->sections[i].lines = new Coff_Line[s->sectionTable[i].linesCount];
            for (uint16_t j=0; j < s->sectionTable[i].linesCount; j++)
            {
                f.read(reinterpret_cast<char*>(&s->sections[i].lines[j]), sizeof(uint32_t));
                f.read(reinterpret_cast<char*>(&s->sections[i].lines[j].num), sizeof(uint16_t));
            }
        }
    }
    s->syms = new Coff_Symbol[s->header.symCount];
    for (uint32_t i=0; i < s->header.symCount; i++)
    {
        f.read(reinterpret_cast<char*>(&s->syms[i]), 8);
        f.read(reinterpret_cast<char*>(&s->syms[i].value), sizeof(uint32_t));
        f.read(reinterpret_cast<char*>(&s->syms[i].sectionNum), 2*sizeof(uint16_t));
        f.read(reinterpret_cast<char*>(&s->syms[i].cls), 2*sizeof(uint8_t));
    }
    f.read(reinterpret_cast<char*>(&s->strTableSize), sizeof(uint32_t));
    s->strTableSize -= sizeof(uint32_t);
    s->strTable = new char[s->strTableSize];
    f.read(s->strTable, s->strTableSize);
    return s;
}
Coff_UnixData coff_get_unix_data(const Coff& c)
{
    if (c.header.sysDataSize < 28)
        throw;
    Coff_UnixData s;
    memcpy(&s, c.sysData, 2*sizeof(uint16_t));
    memcpy(&s, &c.sysData[4], 6*sizeof(uint32_t));
    return s;
}
char* coff_get_str(const Coff& c, char* s)
{
    if (!s[0] && !s[1] && !s[2] && !s[3])
    {
        uint32_t strOffset;
        memcpy(&strOffset, s+4, sizeof(uint32_t));
        return c.strTable + strOffset;
    }
    return s;
}

void coff_destroy(Coff* s)
{
    delete[] s->strTable;
    delete[] s->syms;
    for (uint16_t i=0; i < s->header.sectionCount; i++)
    {
        delete[] s->sections[i].data;
        delete[] s->sections[i].relocs;
        delete[] s->sections[i].lines;
    }
    delete[] s->sections;
    delete[] s->sectionTable;
    delete[] s->sysData;
    delete s;
}
