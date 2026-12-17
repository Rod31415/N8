#ifndef OBJ_H
#define OBJ_H

#include <stdio.h>

#include <algorithm>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#define noToken 32
#define noReturn 0x10000

#define endLabel ':'
#define lineBreak '\n'

struct Instruction {
    std::string mnem;
    int operands;
};

struct MemInst {
    int opcode;
    std::string operand;
    bool msb;
    int add;
    int lineDefined;
    bool isInst = false;
    bool isWord = false;
};

struct Label {
    std::string name;
    int index;
    int instructionindex;
    int scopeindex;
    bool global;
};

struct TokenSection {
    std::string name;
    int index;
    int instructionindex;
};

typedef struct __attribute__((__packed__, gcc_struct)) {
    char magic[4];

    uint8_t flag;

    uint32_t secoff;
    uint16_t secnum;
    uint8_t secsize;

    uint32_t symoff;
    uint16_t symnum;
    uint8_t symsize;

    uint32_t reloff;
    uint16_t relnum;
    uint8_t relsize;

    uint32_t stroff;
    uint16_t strsize;

} LCFHeader;

typedef struct __attribute__((__packed__, gcc_struct)) {
    uint16_t name;
    uint8_t flag;
    uint8_t align;
    uint16_t size;
    uint32_t offset;

} Section;

typedef struct __attribute__((__packed__, gcc_struct)) {
    uint16_t name;
    uint16_t section;
    uint16_t value;
    uint8_t bind;
    uint8_t type;

} Symbol;

typedef struct __attribute__((__packed__, gcc_struct)) {
    uint16_t section;
    uint16_t offset;
    uint16_t symbol;
    int16_t addend;
    uint16_t type;

} Reloc;

extern Instruction Instructions[];

class Synthesis {
   private:
    size_t InstIndex;
    size_t LabelIndex = 0;
    size_t LabelScopeIndex = 0;
    int scopeInstruction = 0;
    int setindexLabel = 0;
    int BreakLabelIndex = 0;
    int lineIndex = 0;
    int byteIndex = 0;

   public:
    std::vector<MemInst> MemInsts;
    std::vector<Label> Labels;
    std::vector<std::string> BreakLabels;
    std::vector<TokenSection> TokenSections;
    std::vector<std::string> StrTabs;

    LCFHeader Header;
    std::vector<Section> Sections;
    std::vector<Symbol> Symbols;
    std::vector<Reloc> Relocs;

    int detectLabel(const std::string& operand);
    int detectLabelBind(const std::string& operand);
    int setScope(int index);
    int searchIndex(const std::string& str);
    int searchSymbol(const std::string& str);

    void FillLCFHeader(int secnum, int symnum, int relnum, int strsize);
    void GenerateBinary();
    void GetVectors(std::vector<MemInst> M, std::vector<Label> L, std::vector<std::string> BL,
                    std::vector<TokenSection> TS);
};

int getValue(std::string op);

#endif
