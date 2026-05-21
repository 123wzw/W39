#include "elf_parser.h"
#include <iostream>
#include <cstring>

bool ElfParser::load(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);
    if (!file) {
        std::cerr << "Error: Cannot open file " << filename << std::endl;
        return false;
    }

    Elf32_Ehdr header;
    if (!readElfHeader(file, header)) {
        return false;
    }

    entry_point = header.e_entry;
    return readProgramHeaders(file, header);
}

bool ElfParser::readElfHeader(std::ifstream& file, Elf32_Ehdr& header) {
    file.read(reinterpret_cast<char*>(&header), sizeof(Elf32_Ehdr));
    if (!file) {
        std::cerr << "Error: Cannot read ELF header" << std::endl;
        return false;
    }

    if (memcmp(header.e_ident, "\x7F""ELF", 4) != 0) {
        std::cerr << "Error: Not a valid ELF file" << std::endl;
        return false;
    }

    if (header.e_ident[4] != 1) {
        std::cerr << "Error: Not a 32-bit ELF file" << std::endl;
        return false;
    }

    if (header.e_machine != 0xF3) {
        std::cerr << "Error: Not a RISC-V ELF file (machine=" << header.e_machine << ")" << std::endl;
        return false;
    }

    return true;
}

bool ElfParser::readProgramHeaders(std::ifstream& file, const Elf32_Ehdr& header) {
    file.seekg(header.e_phoff);
    for (uint16_t i = 0; i < header.e_phnum; ++i) {
        Elf32_Phdr phdr;
        file.read(reinterpret_cast<char*>(&phdr), sizeof(Elf32_Phdr));
        if (!file) {
            std::cerr << "Error: Cannot read program header " << i << std::endl;
            return false;
        }

        if (phdr.p_type == 1 && phdr.p_filesz > 0) {
            if (!loadSegments(file, phdr)) {
                return false;
            }
        }
    }
    return true;
}

bool ElfParser::loadSegments(std::ifstream& file, const Elf32_Phdr& phdr) {
    MemorySegment seg;
    seg.vaddr = phdr.p_vaddr;
    seg.data.resize(phdr.p_memsz, 0);

    file.seekg(phdr.p_offset);
    file.read(reinterpret_cast<char*>(seg.data.data()), phdr.p_filesz);
    if (!file) {
        std::cerr << "Error: Cannot read segment data" << std::endl;
        return false;
    }

    segments.push_back(seg);
    return true;
}
