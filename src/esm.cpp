#include <cstddef>

#include "obj.h"

Instruction Instructions[] = {
    {"HLT", 0},
    {"BRK", 0},
    {"REV", 0},
    {"BRKLAB", 1},
    {"IRET", 0},
    {"LIDT &", 2},
    {"CLI", 0},
    {"STI", 0},
    {"|", 0},
    {"|", 0},
    {"|", 0},
    {"|", 0},
    {"|", 0},
    {"|", 0},
    {"IRQ2", 0},
    {"IRQ1", 0},
    {"PSHW [FP]", 0},
    {"PSHB [FP]", 0},
    {"PSHSW &", 2},
    {"PSHW &", 2},
    {"PSHB &", 2},
    {"PSHSW #", 2},
    {"PSHW #", 2},
    {"PSHB #", 1},
    {"PSH B", 0},
    {"PSH A", 0},
    {"ROR A[&FP]", 0},
    {"ROR A[FP]", 0},
    {"ROR [FP]", 0},
    {"ROR A&", 2},
    {"ROR &", 2},
    {"ROR", 0},
    {"|", 0},
    {"|", 0},
    {"|", 0},
    {"POPW [FP]", 0},
    {"POPB [FP]", 0},
    {"POPW &", 2},
    {"POPB &", 2},
    {"POPW AB", 0},
    {"POP B", 0},
    {"POP A", 0},
    {"SHR4 A{FP}", 0},
    {"SHR4 A[FP]", 0},
    {"SHR4 [FP]", 0},
    {"SHR4 A&", 2},
    {"SHR4 &", 2},
    {"SHR4", 0},
    {"|", 0},
    {"|", 0},
    {"|", 0},
    {"|", 0},
    {"|", 0},
    {"|", 0},
    {"|", 0},
    {"|", 0},
    {"|", 0},
    {"|", 0},
    {"BCC #", 2},
    {"BCS #", 2},
    {"BNE #", 2},
    {"BEQ #", 2},
    {"JSR #", 2},
    {"RTS", 0},
    {"MOV SP,A", 0},
    {"MOV A,SPH", 0},
    {"MOV FP,A", 0},
    {"MOV SPH,A", 0},
    {"MOV A,FP", 0},
    {"MOV A,SP", 0},
    {"MOV FP,SP", 0},
    {"MOV SP,FP", 0},
    {"MOV B,A", 0},
    {"MOV A,B", 0},
    {"ROL A{FP}", 0},
    {"ROL A[FP]", 0},
    {"ROL [FP]", 0},
    {"ROL A&", 2},
    {"ROL &", 2},
    {"ROL", 0},
    {"|", 0},
    {"|", 0},
    {"ST B[&FP]", 0},
    {"ST A[&FP]", 0},
    {"ST B%", 2},
    {"ST A%", 2},
    {"ST B[FP]", 0},
    {"ST A[FP]", 0},
    {"ST B&", 2},
    {"ST A&", 2},
    {"SHL4 A{FP}", 0},
    {"SHL4 A[FP]", 0},
    {"SHL4 [FP]", 0},
    {"SHL4 A&", 2},
    {"SHL4 &", 2},
    {"SHL4", 0},
    {"LD B[&FP]", 0},
    {"LD A[&FP]", 0},
    {"LD B%", 2},
    {"LD A%", 2},
    {"LD B[FP]", 0},
    {"LD A[FP]", 0},
    {"LD B&", 2},
    {"LD A&", 2},
    {"LD B#", 1},
    {"LD A#", 1},
    {"SHL A{FP}", 0},
    {"SHL A[FP]", 0},
    {"SHL [FP]", 0},
    {"SHL A&", 2},
    {"SHL &", 2},
    {"SHL", 0},
    {"SHR A[&FP]", 0},
    {"SHR A[FP]", 0},
    {"SHR [FP]", 0},
    {"SHR A&", 2},
    {"SHR &", 2},
    {"SHR", 0},
    {"|", 0},
    {"CMP B[&FP]", 0},
    {"CMP A[&FP]", 0},
    {"CMP B[FP]", 0},
    {"CMP A[FP]", 0},
    {"CMP B&", 2},
    {"CMP A&", 2},
    {"CMP B#", 1},
    {"CMP A#", 1},
    {"CMP", 0},
    {"|", 0},
    {"|", 0},
    {"|", 0},
    {"|", 0},
    {"XOR B{FP}", 0},
    {"XOR A{FP}", 0},
    {"XOR B[FP]", 0},
    {"XOR A[FP]", 0},
    {"XOR [FP]", 0},
    {"XOR B&", 2},
    {"XOR A&", 2},
    {"XOR &", 2},
    {"XOR B#", 1},
    {"XOR A#", 1},
    {"XOR B", 0},
    {"XOR A", 0},
    {"|", 0},
    {"|", 0},
    {"|", 0},
    {"|", 0},
    {"OR B{FP}", 0},
    {"OR A{FP}", 0},
    {"OR B[FP]", 0},
    {"OR A[FP]", 0},
    {"OR [FP]", 0},
    {"OR B&", 2},
    {"OR A&", 2},
    {"OR &", 2},
    {"OR B#", 1},
    {"OR A#", 1},
    {"OR B", 0},
    {"OR A", 0},
    {"INT", 0},
    {"|", 0},
    {"|", 0},
    {"|", 0},
    {"AND B{FP}", 0},
    {"AND A{FP}", 0},
    {"AND B[FP]", 0},
    {"AND A[FP]", 0},
    {"AND [FP]", 0},
    {"AND B&", 2},
    {"AND A&", 2},
    {"AND &", 2},
    {"AND B#", 1},
    {"AND A#", 1},
    {"AND B", 0},
    {"AND A", 0},
    {"|", 0},
    {"|", 0},
    {"|", 0},
    {"|", 0},
    {"SBC B{FP}", 0},
    {"SBC A{FP}", 0},
    {"SBC B[FP]", 0},
    {"SBC A[FP]", 0},
    {"SBC [FP]", 0},
    {"SBC B&", 2},
    {"SBC A&", 2},
    {"SBC &", 2},
    {"SBC B#", 1},
    {"SBC A#", 1},
    {"SBC B", 0},
    {"SBC A", 0},
    {"|", 0},
    {"|", 0},
    {"|", 0},
    {"|", 0},
    {"ADC B{FP}", 0},
    {"ADC A{FP}", 0},
    {"ADC B[FP]", 0},
    {"ADC A[FP]", 0},
    {"ADC [FP]", 0},
    {"ADC B&", 2},
    {"ADC A&", 2},
    {"ADC &", 2},
    {"ADC B#", 1},
    {"ADC A#", 1},
    {"ADC B", 0},
    {"ADC A", 0},
    {"SUB FP,SP[FP]", 0},
    {"SUB B{FP}", 0},
    {"SUB A{FP}", 0},
    {"SUB B[FP]", 0},
    {"SUB A[FP]", 0},
    {"SUB [FP]", 0},
    {"SUB B&", 2},
    {"SUB A&", 2},
    {"SUB &", 2},
    {"SUB FP,SP#", 1},
    {"SUB FP#", 1},
    {"SUB SP#", 1},
    {"SUB B#", 1},
    {"SUB A#", 1},
    {"SUB B", 0},
    {"SUB A", 0},
    {"ADD FP,SP[FP]", 0},
    {"ADD B{FP}", 0},
    {"ADD A{FP}", 0},
    {"ADD B[FP]", 0},
    {"ADD A[FP]", 0},
    {"ADD [FP]", 0},
    {"ADD B&", 2},
    {"ADD A&", 2},
    {"ADD &", 2},
    {"ADD FP,SP#", 1},
    {"ADD FP#", 1},
    {"ADD SP#", 1},
    {"ADD B#", 1},
    {"ADD A#", 1},
    {"ADD B", 0},
    {"ADD A", 0},
    {"JNZ %", 2},
    {"JNZ &", 2},
    {"JNZ #", 2},
    {"JNC %", 2},
    {"JNC &", 2},
    {"JNC #", 2},
    {"JPZ %", 2},
    {"JPZ &", 2},
    {"JPZ #", 2},
    {"JPC %", 2},
    {"JPC &", 2},
    {"JPC #", 2},
    {"JMP %", 2},
    {"JMP &", 2},
    {"JMP #", 2},
    {"NOP", 0},
};

int setScope(int index);
int getValue(std::string op);
static std::string trim(const std::string& s);

enum TokenizeState {
    NORMAL = 0,
    OPERAND,
    COMMENT,
    ORG,
    DB,
    DW,
    STRING,
    RES,
    PLUS,
    MINUS,
    DEF,
    BRKLABEL,
    SECTION,
};

enum TokenType { INST, LABEL, VALUE, MSB, LSB, ADD, SUB };

struct TokenStruct {
    std::string value;
    TokenType type;
    int data;
};

int ADDR[65536];
size_t addrIndex = 0;

class Analizer {
   private:
    size_t InstIndex = 0;
    size_t LabelIndex = 0;
    size_t LabelScopeIndex = 0;
    size_t TokenSectionsIndex = 0;

    int scopeInstruction = 0;
    int setindexLabel = 0;
    int BreakLabelIndex = 0;
    int lineIndex = 0;

   public:
    std::vector<MemInst> MemInsts;
    std::vector<Label> Labels;
    std::vector<std::string> BreakLabels;
    std::vector<TokenSection> TokenSections;

    int detectInstructions(std::string aux, char c) {
        size_t pos = aux.find_first_not_of(' ');
        if (pos != std::string::npos) aux = aux.substr(pos, aux.length());

        pos = aux.find_first_not_of(9);
        if (pos != std::string::npos) aux = aux.substr(pos, aux.length());

        std::transform(aux.begin(), aux.end(), aux.begin(),
                       [](unsigned char ch) { return std::toupper(ch); });
        int index = -1;
        for (const auto s : Instructions) {
            index++;
            if (s.mnem == "|") continue;
            if (aux.rfind(s.mnem, 0) == 0) {
                if (c != '\n') {
                    for (const auto ns : Instructions) {
                        if (ns.mnem != s.mnem && ns.mnem.rfind(s.mnem, 0) == 0) {
                            return -1;
                        }
                    }
                }
                return index;
            }
        }
        return -1;
    }

    void Tokenize(std::string buffer) {
        std::string aux = "";
        TokenizeState state = NORMAL;
        int op = -1, byteIndex = 0;
        bool noSection = true;

        for (auto c : buffer) {
            if (c == '\n') {
                this->lineIndex++;
                if (aux == "" && c == ' ') continue;
            }

            switch (state) {
                case NORMAL:

                    op = this->detectInstructions(aux, c);

                    if (op > -1) {
                        this->MemInsts.resize(this->InstIndex + 1);
                        this->MemInsts[this->InstIndex].opcode = op;
                        this->MemInsts[this->InstIndex].lineDefined = this->lineIndex;
                        this->MemInsts[this->InstIndex].isInst = true;
                        state = OPERAND;
                        if (Instructions[op].operands == 0) {
                            this->InstIndex++;
                            state = NORMAL;
                        }

                        byteIndex += Instructions[op].operands + 1;

                        aux = "";
                    }

                    if (c == ':') {
                        this->Labels.resize(this->LabelIndex + 1);
                        this->Labels[this->LabelIndex].name = trim(aux);
                        this->Labels[this->LabelIndex].index = byteIndex;
                        this->Labels[this->LabelIndex].instructionindex = this->InstIndex;
                        this->Labels[this->LabelIndex].global = true;
                        this->Labels[this->LabelIndex++].scopeindex = this->LabelScopeIndex;
                        if (this->Labels[this->LabelIndex - 1].name.find(".") !=
                            std::string::npos) {
                            this->Labels[this->LabelIndex - 1].scopeindex = --this->LabelScopeIndex;
                            this->Labels[this->LabelIndex - 1].global = false;
                        }
                        this->LabelScopeIndex++;
                        aux = "";
                        break;
                    }
                    if (c == ';') {
                        state = COMMENT;
                        break;
                    }
                    if (aux.find(".org ") != std::string::npos) {
                        state = ORG;
                        aux = "";
                    }
                    if (aux.find(".db ") != std::string::npos) {
                        state = DB;
                        aux = "";
                    }
                    if (aux.find(".dw ") != std::string::npos) {
                        state = DW;
                        aux = "";
                    }

                    if (aux.find(".string ") != std::string::npos) {
                        state = STRING;
                        aux = "";
                    }
                    if (aux.find(".res ") != std::string::npos) {
                        state = RES;
                        aux = "";
                    }
                    if (aux.find(".addr ") != std::string::npos) {
                        ADDR[addrIndex++] = byteIndex;
                        aux = "";
                        break;
                    }
                    if (aux.find(".def ") != std::string::npos) {
                        state = DEF;
                        aux = "";
                        break;
                    }
                    if (aux.find(".brk") != std::string::npos) {
                        state = BRKLABEL;
                        aux = "";
                        break;
                    }
                    if (aux.find("section") != std::string::npos) {
                        state = SECTION;
                        aux = "";
                        break;
                    }

                    if (c == '\n') {
                        aux = "";
                        break;
                    }

                    aux += c;

                    break;
                case OPERAND:

                    if (c == '\n' || c == '+' || c == '-' || c == ';') {
                        this->MemInsts.resize(this->InstIndex + 1);
                        this->MemInsts[this->InstIndex].msb = false;
                        if (aux.find(">") != std::string::npos)
                            this->MemInsts[this->InstIndex].msb = true;

                        this->MemInsts[this->InstIndex].add = noReturn;
                        aux.erase(remove_if(aux.begin(), aux.end(), isspace), aux.end());

                        this->MemInsts[this->InstIndex++].operand = aux;

                        state = NORMAL;
                        if (c == '+')
                            state = PLUS;
                        else if (c == '-')
                            state = MINUS;
                        aux = "";
                        break;
                    }
                    aux += c;

                    break;
                case PLUS:
                    if (c == '\n' || c == ';') {
                        aux.erase(remove_if(aux.begin(), aux.end(), isspace), aux.end());
                        this->MemInsts[this->InstIndex - 1].add = std::stoi(aux);
                        state = NORMAL;
                        aux = "";
                        break;
                    }
                    aux += c;

                    break;
                case MINUS:
                    if (c == '\n' || c == ';') {
                        aux.erase(remove_if(aux.begin(), aux.end(), isspace), aux.end());
                        this->MemInsts[this->InstIndex - 1].add = -std::stoi(aux);
                        state = NORMAL;
                        aux = "";
                        break;
                    }
                    aux += c;

                    break;
                case COMMENT:
                    if (c == '\n') {
                        state = NORMAL;
                    }
                    break;
                case ORG:
                    if (c == '\n') {
                        this->InstIndex = getValue(aux) - byteIndex + this->InstIndex;
                        byteIndex = getValue(aux);
                        // printf("ORG VALUE |%04x|\n", this->InstIndex);
                        state = NORMAL;
                        aux = "";
                        break;
                    }
                    aux += c;
                    break;
                case DB:
                    if (c == '\"') {
                        state = STRING;
                        aux = "";
                        break;
                    } else if (c == '\n' || c == ',') {
                        this->MemInsts.resize(this->InstIndex + 1);
                        this->MemInsts[this->InstIndex].opcode = -2;
                        this->MemInsts[this->InstIndex].operand = aux;
                        this->MemInsts[this->InstIndex].isWord = false;
                        // printf("|%s|", aux.c_s|tr());
                        state = NORMAL;
                        aux = "";
                        byteIndex++;
                        this->InstIndex += 1;
                        if (c == ',') {
                            state = DB;
                        }

                        break;
                    }
                    aux += c;
                    break;
                case DW:
                    if (c == '\"') {
                        state = STRING;
                        aux = "";
                        break;
                    } else if (c == '\n' || c == ',') {
                        this->MemInsts.resize(this->InstIndex + 1);
                        this->MemInsts[this->InstIndex].opcode = -2;
                        this->MemInsts[this->InstIndex].operand = aux;
                        this->MemInsts[this->InstIndex].isWord = true;
                        // printf("|%s|", aux.c_s|tr());
                        state = NORMAL;
                        aux = "";
                        byteIndex += 2;
                        this->InstIndex += 1;
                        if (c == ',') {
                            state = DW;
                        }

                        break;
                    }
                    aux += c;
                    break;

                case STRING:

                    if (c == '\"') {
                        break;
                    } else if (c == ',') {
                        state = DB;
                        aux = "";
                        break;
                    }
                    if (c == '\n') {
                        state = NORMAL;
                        aux = "";
                        break;
                    }
                    this->MemInsts.resize(this->InstIndex + 1);
                    this->MemInsts[this->InstIndex].opcode = -2;
                    this->MemInsts[this->InstIndex].lineDefined = this->lineIndex;
                    this->MemInsts[this->InstIndex++].operand = std::to_string(c);
                    byteIndex++;

                    break;
                case RES:
                    if (c == '\n') {
                        this->InstIndex += getValue(aux);
                        byteIndex += getValue(aux);
                        state = NORMAL;
                        aux = "";
                        break;
                    }
                    aux += c;
                    break;
                case DEF:
                    if (c == ' ') {
                        this->Labels.resize(this->LabelIndex + 1);
                        this->Labels[this->LabelIndex].name = aux.substr(0, aux.length());
                        this->Labels[this->LabelIndex].global = true;
                        this->Labels[this->LabelIndex].scopeindex = this->LabelScopeIndex;
                        aux = "";
                        break;
                    }
                    if (c == '\n') {
                        this->Labels.resize(this->LabelIndex + 1);
                        this->Labels[this->LabelIndex++].index = getValue(aux);
                        state = NORMAL;
                        aux = "";
                        break;
                    }
                    aux += c;
                    break;
                case BRKLABEL:
                    if (c == '\n') {
                        this->MemInsts.resize(this->InstIndex + 1);
                        this->BreakLabels.resize(this->BreakLabelIndex + 1);
                        this->BreakLabels[this->BreakLabelIndex] = aux;
                        this->MemInsts[this->InstIndex].opcode = 0x03;
                        this->MemInsts[this->InstIndex].operand =
                            std::to_string(this->BreakLabelIndex++);
                        this->MemInsts[this->InstIndex++].isInst = true;
                        byteIndex += 2;
                        state = NORMAL;
                        aux = "";
                        break;
                    }
                    aux += c;
                    break;
                case SECTION:
                    if (c == '\n') {
                        this->TokenSections.resize(this->TokenSectionsIndex + 1);
                        this->TokenSections[this->TokenSectionsIndex].name = trim(aux);
                        this->TokenSections[this->TokenSectionsIndex].index = byteIndex;
                        this->TokenSections[this->TokenSectionsIndex].instructionindex =
                            this->InstIndex;

                        if (trim(aux) == ".text") {
                            noSection = false;
                        }

                        state = NORMAL;
                        aux = "";
                    }
                    aux += c;
                    break;
            }
        }
        if (noSection) {
            printf("ERROR: No section .text defined");
        }
    }
    int setScope(int index) {
        int scope = 0;
        for (size_t i = this->setindexLabel; i < this->Labels.size(); i++) {
            if (index >= this->Labels[i].index) {
                scope = this->Labels[i].scopeindex;
                this->setindexLabel = i;
            }
        }
        return scope;
    }
};

static std::string trim(const std::string& s) {
    size_t a = s.find_first_not_of(" \t\r");
    if (a == std::string::npos) return "";
    size_t b = s.find_last_not_of(" \t\r");
    return s.substr(a, b - a + 1);
}

int getValue(std::string op) {
    char *pd, *ph;
    strtol(op.c_str(), &pd, 10);
    strtol(op.c_str(), &ph, 0);
    // printf("P:%d|%d|%s|\n", *pd,*ph, op.c_str());
    if (op.c_str()[0] == '\'') {
        if (op.c_str()[1] == '\'') {
            return 32;
        }
        return op.c_str()[1];
    } else if ((ph == op.c_str() || *ph != 0) && (pd == op.c_str() || *pd != 0)) {
        return noReturn;
    } else if (op.find("0x") != std::string::npos) {
        return std::stoi(op.substr(2, op.length()), 0, 16);
    } else {
        return std::stoi(op);
    }
}

int main(int argc, char** argv) {
    if (argc == 1) {
        std::cout << "esm <filenames> ";
        return 1;
    }
    std::string filebuffer = "", line;
    std::ifstream file(argv[1]);

    while (std::getline(file, line)) {
        filebuffer += line;
        filebuffer += "\n";
    }
    /*if (argc == 3)
    {
            onFile = false;
    }*/

    Analizer AnalizerObj;
    AnalizerObj.Tokenize(filebuffer);

    std::cout << AnalizerObj.MemInsts[0].opcode << "\n";
    Synthesis SynthesisObj;
    SynthesisObj.GetVectors(AnalizerObj.MemInsts, AnalizerObj.Labels, AnalizerObj.BreakLabels,
                            AnalizerObj.TokenSections);
    SynthesisObj.GenerateBinary();
    // GenerateBinary();
}
