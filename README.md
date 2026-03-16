# RISC-V Assembler Lab 8-4

A modular two-pass assembler for the RV32I base integer instruction set, built for CS219223 Computer System Laboratory.

## Supported Instructions

**R-type:** `add sub and or xor sll srl sra slt sltu`  
**I-type:** `addi andi ori xori slti sltiu slli srli srai`  
**Loads:** `lb lbu lh lhu lw`  
**Stores:** `sb sh sw`  
**Branches:** `beq bne blt bge bltu bgeu`  
**Jump:** `jal jalr`  
**Upper-immediate:** `lui auipc`

## Building

```bash
make assembler      # build the assembler binary
make tests          # build and run all unit tests
make test_registers # test individual module
make clean          # remove build artifacts
```

## Usage

```bash
./assembler input.s              # print hex to stdout
./assembler input.s output.hex   # write hex to file
```

## Syntax

```asm
# Comment
start:          addi x1, x0, 10    # label + instruction
                lw   x2, 4(x3)     # load with offset(base)
                beq  x1, x2, done  # branch to label
done:           add  x0, x0, x0    # NOP
```

## Project Structure

| File | Purpose |
|------|---------|
| `src/main.c` | Program entry, CLI argument handling |
| `src/assembler.c` | Two-pass pipeline coordinator |
| `src/parser.c` | Tokenise a line: label / mnemonic / operands |
| `src/registers.c` | Convert register names to numbers |
| `src/instr_table.c` | Opcode / funct3 / funct7 lookup table |
| `src/symbols.c` | Label → address symbol table |
| `src/encode.c` | Pack bits into 32-bit instructions |
| `tests/` | Unit tests per module |
| `examples/` | Sample assembly programs and test report |
