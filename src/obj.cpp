#include "obj.h"

#include <cstddef>
#include <cstdint>
#include <vector>

static std::string cleanOperand(std::string s);

int Synthesis::searchIndex(const std::string& str) {
    for (size_t i = 0; i < this->StrTabs.size(); i++) {
        if (this->StrTabs[i] == str) return static_cast<int>(i);
    }
    return -1;
}

int Synthesis::searchSymbol(const std::string& str) {
    for (size_t i = 0; i < this->StrTabs.size(); i++) {
        if (this->StrTabs[this->Symbols[i].name] == str) return static_cast<int>(i);
    }
    return -1;
}

int Synthesis::detectLabel(const std::string& operand) {
    std::string name = cleanOperand(operand);

    if (name.empty()) return -1;

    for (size_t i = 0; i < this->Labels.size(); i++)  // solo las definidas
    {
        const Label& l = this->Labels[i];  // sin copiar
        if (l.name == name && (l.global || l.scopeindex == this->scopeInstruction)) {
            return l.index;
        }
    }
    return -1;
}

int Synthesis::detectLabelBind(const std::string& operand) {
    std::string name = cleanOperand(operand);

    if (name.empty()) return -1;

    for (size_t i = 0; i < this->Labels.size(); i++)  // solo las definidas
    {
        const Label& l = this->Labels[i];  // sin copiar
        if (l.name == name && (l.global || l.scopeindex == this->scopeInstruction)) {
            return l.global;
        }
    }
    return -1;
}
#define STROFF 32
#define SECSIZE 10
#define SYMSIZE 8
#define RELSIZE 10

void Synthesis::FillLCFHeader(int secnum, int symnum, int relnum, int strsize) {
    int offset = strsize + STROFF;
    this->Header.magic[0] = '#';
    this->Header.magic[1] = 'L';
    this->Header.magic[2] = 'C';
    this->Header.magic[3] = 'F';

    this->Header.flag = 0;

    this->Header.secoff = offset;
    this->Header.secnum = secnum;
    this->Header.secsize = SECSIZE;

    offset += secnum * SECSIZE;

    this->Header.symoff = offset;
    this->Header.symnum = symnum;
    this->Header.symsize = SYMSIZE;

    offset += symnum * SYMSIZE;

    this->Header.reloff = offset;
    this->Header.relnum = relnum;
    this->Header.relsize = RELSIZE;

    offset += symnum * SYMSIZE;
    this->Header.stroff = STROFF;
    this->Header.strsize = strsize;
}

void Synthesis::GenerateBinary() {
    std::ofstream fileOut;
    fileOut.open("RAM.lcf", std::ios::binary);
    int LabelAddr = this->BreakLabels.size() + 2;
    std::cout << LabelAddr << ": LABELADDR\n";
    for (size_t i = 0; i < this->BreakLabels.size(); i++) {
        LabelAddr += this->BreakLabels[i].length() + 1;
    }
    // fileOut.write(reinterpret_cast<char*>(&LabelAddr), 2);
    LabelAddr = this->BreakLabels.size() + 2;
    for (size_t i = 0; i < this->BreakLabels.size(); i++) {
        // fileOut.write(reinterpret_cast<char*>(&LabelAddr), 1);
        LabelAddr += this->BreakLabels[i].length() + 1;
    }
    LabelAddr = 0;
    for (size_t i = 0; i < this->BreakLabels.size(); i++) {
        // fileOut.write(this->BreakLabels[i].c_str(), this->BreakLabels[i].length());
        // fileOut.write(reinterpret_cast<char*>(&LabelAddr), 1);
    }

    int indexByte = 0, indexStr = 0;
    int actualSection = 0;
    unsigned int newwrite, lastwrite;
    size_t strsize = 0;
    for (auto s : this->TokenSections) {
        this->StrTabs.push_back(s.name);
        strsize += s.name.length() + 1;
        // this->Sections.push_back({static_cast<uint16_t>(indexStr),0,1,});
        indexStr++;
    }
    this->setindexLabel = 0;
    for (size_t i = 0; i < this->MemInsts.size(); i++) {
        this->scopeInstruction = setScope(i);
        int operand = this->detectLabel(this->MemInsts[i].operand);
        int bind = this->detectLabelBind(this->MemInsts[i].operand);
        if (operand != -1) {
            if (this->searchIndex(this->MemInsts[i].operand) == -1) {
                this->StrTabs.push_back(this->MemInsts[i].operand);
                strsize += this->MemInsts[i].operand.length() + 1;
                this->Symbols.push_back(
                    {static_cast<uint16_t>(indexStr), static_cast<uint16_t>(actualSection),
                     static_cast<uint16_t>(operand), static_cast<uint8_t>(bind), 1});
                printf("Symbol %02x %02x %02x %02x %02x : %s\n", indexStr, actualSection, operand,
                       bind, 1, this->MemInsts[i].operand.c_str());
                indexStr++;
            }
        }
        if (this->MemInsts[i].opcode != -2) indexByte++;

        if (Instructions[this->MemInsts[i].opcode].operands >= 1 || this->MemInsts[i].opcode == -2)
            indexByte++;

        if (((Instructions[this->MemInsts[i].opcode].operands == 2 &&
              this->MemInsts[i].opcode != -2)) ||
            (this->MemInsts[i].opcode == -2 && this->MemInsts[i].isWord))
            indexByte++;
    }
    this->setindexLabel = 0;
    indexByte = 0;
    for (size_t i = 0; i < this->MemInsts.size(); i++) {
        this->scopeInstruction = setScope(i);
        int operand = detectLabel(this->MemInsts[i].operand);

        if (operand != -1) {
            this->Relocs.push_back(
                {static_cast<uint16_t>(actualSection), static_cast<uint16_t>(indexByte + 1),
                 static_cast<uint16_t>(this->searchSymbol(this->MemInsts[i].operand)),
                 static_cast<int16_t>(this->MemInsts[i].add), 0});

            printf("Reloc %02x %02x %02x %d %02x : %s change to %02x\n", actualSection,
                   indexByte + 1, this->searchSymbol(this->MemInsts[i].operand),
                   static_cast<int16_t>(this->MemInsts[i].add), 1,
                   this->MemInsts[i].operand.c_str(),
                   this->Symbols[this->searchSymbol(this->MemInsts[i].operand)].value +
                       (this->MemInsts[i].add == noReturn ? 0 : this->MemInsts[i].add));
        }

        if (this->MemInsts[i].opcode != -2) {
            indexByte++;
        }

        if (Instructions[this->MemInsts[i].opcode].operands >= 1 ||
            this->MemInsts[i].opcode == -2) {
            indexByte++;
        }
        if (((Instructions[this->MemInsts[i].opcode].operands == 2 &&
              this->MemInsts[i].opcode != -2)) ||
            (this->MemInsts[i].opcode == -2 && this->MemInsts[i].isWord)) {
            indexByte++;
        }
    }

    size_t lastoffset = strsize + STROFF + this->TokenSections.size() * SECSIZE +
                        this->Symbols.size() * SYMSIZE + this->Relocs.size() * RELSIZE;
    this->FillLCFHeader(this->TokenSections.size(), this->Symbols.size(), this->Relocs.size(),
                        strsize);

    this->Sections.push_back(
        {0, 0, 1, static_cast<uint16_t>(indexByte), static_cast<uint32_t>(lastoffset)});

    fileOut.write(reinterpret_cast<char*>(&this->Header), sizeof(this->Header));

    for (const auto& s : this->StrTabs) {
        fileOut.write(s.c_str(), s.length() + 1);
    }

    for (auto s : this->Sections) {
        fileOut.write(reinterpret_cast<char*>(&s), sizeof(s));
    }

    for (auto s : this->Symbols) {
        fileOut.write(reinterpret_cast<char*>(&s), sizeof(s));
    }

    for (auto r : this->Relocs) {
        fileOut.write(reinterpret_cast<char*>(&r), sizeof(r));
    }

    indexByte = 0;
    this->setindexLabel = 0;

    for (size_t i = 0; i < this->MemInsts.size(); i++) {
        this->scopeInstruction = setScope(i);
        int operand = detectLabel(this->MemInsts[i].operand);
        if (operand == -1 &&
            (Instructions[MemInsts[i].opcode].operands != 0 || MemInsts[i].opcode == -2)) {
            // printf(" / %d %d / ",Instructions[MemInsts[i].opcode].operands,MemInsts[i].opcode);
            operand = getValue(MemInsts[i].operand);

            if (operand == noReturn) {
                printf("<Syntax Error>Label not defined on line %d -%d-\"%s\"\n",
                       MemInsts[i].lineDefined + 1, MemInsts[i].opcode,
                       MemInsts[i].operand.c_str());
                return;
            }
        } else {
            MemInsts[i].isWord = true;
        }
        if (this->MemInsts[i].add != noReturn) operand += this->MemInsts[i].add;

        // printf(" %s - %02x\n", Instructions[MemInsts[i].opcode].mnem.c_str(),
        unsigned int newwrite;
        newwrite = this->MemInsts[i].opcode;
        if (this->MemInsts[i].isInst) newwrite = (255 - this->MemInsts[i].opcode) & 255;
        if (newwrite != 0) printf(" %04x :", indexByte);

        if (this->MemInsts[i].opcode != -2) {
            indexByte++;

            if (newwrite != 0)
                printf(" %s - %02x", Instructions[this->MemInsts[i].opcode].mnem.c_str(), newwrite);

            // if (onFile)
            fileOut.write(reinterpret_cast<char*>(&newwrite), 1);
        }

        if (Instructions[this->MemInsts[i].opcode].operands >= 1 ||
            this->MemInsts[i].opcode == -2) {
            newwrite = operand & 255;
            if (this->MemInsts[i].msb) newwrite = (operand >> 8) & 255;

            printf(" %02X", newwrite);
            // if (onFile)
            fileOut.write(reinterpret_cast<char*>(&newwrite), 1);
            indexByte++;
        }
        if (((Instructions[this->MemInsts[i].opcode].operands == 2 &&
              this->MemInsts[i].opcode != -2)) ||
            (this->MemInsts[i].opcode == -2 && this->MemInsts[i].isWord)) {
            newwrite = (operand >> 8) & 255;

            printf(" %02X", newwrite);
            // if (onFile)
            fileOut.write(reinterpret_cast<char*>(&newwrite), 1);
            indexByte++;
            printf("\n");
            continue;
        }

        if (this->MemInsts[i].isInst) newwrite = (255 - this->MemInsts[i].opcode) & 255;

        if (newwrite != 0 && lastwrite != 0) printf("\n");
        lastwrite = newwrite;
    }

    // printf("offset:%d\n", lastoffset);
}

int Synthesis::setScope(int index) {
    int scope = 0;
    for (size_t i = this->setindexLabel; i < this->Labels.size(); i++) {
        if (index >= this->Labels[i].instructionindex) {
            scope = this->Labels[i].scopeindex;
            this->setindexLabel = i;
        }
    }
    return scope;
}

void Synthesis::GetVectors(std::vector<MemInst> M, std::vector<Label> L,
                           std::vector<std::string> BL, std::vector<TokenSection> TS) {
    this->MemInsts = M;
    this->Labels = L;
    this->BreakLabels = BL;
    this->TokenSections = TS;
}

static std::string cleanOperand(std::string s) {
    s.erase(std::remove_if(s.begin(), s.end(), [](unsigned char c) { return std::isspace(c); }),
            s.end());
    while (!s.empty() && (s[0] == '<' || s[0] == '>')) s.erase(0, 1);
    return s;
}
