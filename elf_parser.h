#pragma once
#include <cstdint>
#include <string>
#include <vector>
#include <fstream>

struct Elf32_Ehdr {
    unsigned char e_ident[16];
    uint16_t e_type;
    uint16_t e_machine;
    uint32_t e_version;
    uint32_t e_entry;
    uint32_t e_phoff;
    uint32_t e_shoff;
    uint32_t e_flags;
    uint16_t e_ehsize;
    uint16_t e_phentsize;
    uint16_t e_phnum;
    uint16_t e_shentsize;
    uint16_t e_shnum;
    uint16_t e_shstrndx;
};

struct Elf32_Phdr {
    uint32_t p_type;
    uint32_t p_offset;
    uint32_t p_vaddr;
    uint32_t p_paddr;
    uint32_t p_filesz;
    uint32_t p_memsz;
    uint32_t p_flags;
    uint32_t p_align;
};

struct MemorySegment {
    uint32_t vaddr;
    std::vector<uint8_t> data;
};

class ElfParser {
public:
    bool load(const std::string& filename);
    uint32_t getEntryPoint() const { return entry_point; }
    const std::vector<MemorySegment>& getSegments() const { return segments; }

private:
    uint32_t entry_point;
    std::vector<MemorySegment> segments;

    bool readElfHeader(std::ifstream& file, Elf32_Ehdr& header);
    bool readProgramHeaders(std::ifstream& file, const Elf32_Ehdr& header);
    bool loadSegments(std::ifstream& file, const Elf32_Phdr& phdr);
};
