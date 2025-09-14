## RISC-V Mini Assembler (RV32I + M subset)

Build:

```bash
make -C /workspace/riscv-assembler
```

Usage:

```bash
/workspace/riscv-assembler/build/rivasm program.s -o program.hex
```

- Outputs one 32-bit instruction per line in hex.
- Use `--bin out.bin` to emit raw little-endian binary.
- Use `--sym sym.txt` to dump label addresses.

Supported encodings:
- R-type: add, sub, sll, srl, and, or, xor, slt, mul, div, divu, rem, remu
- I-type: addi, xori, ori, andi, slti, slli, srli, lb, lh, lw, lbu, lhu, jalr
- S-type: sb, sh, sw
- B-type: beq, bne, blt, bge
- J-type: jal
- U-type: lui, auipc
- Pseudo: nop, li (12-bit immediates only)

Examples:

```bash
make -C /workspace/riscv-assembler examples
```

This assembles:
- `examples/sum_n.s`
- `examples/factorial.s`
- `examples/prime_check.s` (uses remu)
- `examples/max_n.s`

Limitations:
- Simple two-pass assembler; expressions and relocations are minimal.
- Branch/jump immediates are computed as PC to label address.
- `li` only supports 12-bit immediates; use `lui`/`addi` otherwise.

