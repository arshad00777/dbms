#pragma once

#include <bits/stdc++.h>

struct AssembleResult {
	std::vector<uint32_t> machine_words;
	std::map<std::string, uint32_t> symbols;
};

class Assembler {
public:
	AssembleResult assemble_file(const std::string& path);

private:
	struct TokenizedLine {
		std::string label;
		std::string mnemonic;
		std::vector<std::string> operands;
		int line_number = 0;
	};

	static std::string trim(const std::string &s);
	static std::vector<std::string> split_operands(const std::string &s);
	static std::string lower(const std::string &s);
	static bool is_number(const std::string &s);
	static int32_t parse_number(const std::string &s);
	static int reg_index(const std::string &name);
	static uint32_t encode_r(uint8_t funct7, uint8_t rs2, uint8_t rs1, uint8_t funct3, uint8_t rd, uint8_t opcode);
	static uint32_t encode_i(int32_t imm, uint8_t rs1, uint8_t funct3, uint8_t rd, uint8_t opcode);
	static uint32_t encode_s(int32_t imm, uint8_t rs2, uint8_t rs1, uint8_t funct3, uint8_t opcode);
	static uint32_t encode_b(int32_t imm, uint8_t rs2, uint8_t rs1, uint8_t funct3, uint8_t opcode);
	static uint32_t encode_j(int32_t imm, uint8_t rd, uint8_t opcode);
	static uint32_t encode_u(int32_t imm, uint8_t rd, uint8_t opcode);

	std::vector<TokenizedLine> first_pass(std::istream &in, std::map<std::string, uint32_t> &symbols);
	uint32_t assemble_one(const TokenizedLine &tl, const std::map<std::string, uint32_t> &symbols, uint32_t pc);
};

