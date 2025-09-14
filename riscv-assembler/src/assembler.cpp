#include "assembler.hpp"

using namespace std;

static unordered_map<string, int> build_reg_map() {
	unordered_map<string, int> m;
	vector<string> abi = {
		"zero","ra","sp","gp","tp","t0","t1","t2","s0","s1",
		"a0","a1","a2","a3","a4","a5","a6","a7","s2","s3",
		"s4","s5","s6","s7","s8","s9","s10","s11","t3","t4",
		"t5","t6"
	};
	for (int i = 0; i < 32; ++i) {
		m["x" + to_string(i)] = i;
		m[abi[i]] = i;
	}
	return m;
}

static const unordered_map<string,int> REG_MAP = build_reg_map();

string Assembler::trim(const string &s) {
	size_t a = s.find_first_not_of(" \t\r\n");
	if (a == string::npos) return "";
	size_t b = s.find_last_not_of(" \t\r\n");
	return s.substr(a, b - a + 1);
}

string Assembler::lower(const string &s) {
	string t = s;
	for (char &c : t) c = tolower(c);
	return t;
}

vector<string> Assembler::split_operands(const string &s) {
	vector<string> out;
	string cur;
	int paren = 0;
	for (char c : s) {
		if (c == '(') paren++;
		if (c == ')') paren--;
		if (c == ',' && paren == 0) {
			out.push_back(trim(cur));
			cur.clear();
		} else {
			cur.push_back(c);
		}
	}
	if (!cur.empty()) out.push_back(trim(cur));
	return out;
}

bool Assembler::is_number(const string &s) {
	if (s.empty()) return false;
	int start = 0;
	if (s[0] == '-' || s[0] == '+') start = 1;
	if (s.size() >= start + 2 && s[start] == '0' && (s[start+1] == 'x' || s[start+1] == 'X')) {
		for (size_t i = start + 2; i < s.size(); ++i) {
			if (!isxdigit((unsigned char)s[i])) return false;
		}
		return true;
	}
	for (size_t i = start; i < s.size(); ++i) {
		if (!isdigit((unsigned char)s[i])) return false;
	}
	return true;
}

int32_t Assembler::parse_number(const string &s) {
	int base = 10;
	size_t idx = 0;
	return (int32_t)stol(s, &idx, 0);
}

int Assembler::reg_index(const string &name) {
	string n = lower(name);
	auto it = REG_MAP.find(n);
	if (it == REG_MAP.end()) throw runtime_error("Unknown register: " + name);
	return it->second;
}

uint32_t Assembler::encode_r(uint8_t funct7, uint8_t rs2, uint8_t rs1, uint8_t funct3, uint8_t rd, uint8_t opcode) {
	uint32_t w = 0;
	w |= ((uint32_t)funct7 & 0x7F) << 25;
	w |= ((uint32_t)rs2 & 0x1F) << 20;
	w |= ((uint32_t)rs1 & 0x1F) << 15;
	w |= ((uint32_t)funct3 & 0x07) << 12;
	w |= ((uint32_t)rd & 0x1F) << 7;
	w |= ((uint32_t)opcode & 0x7F);
	return w;
}

uint32_t Assembler::encode_i(int32_t imm, uint8_t rs1, uint8_t funct3, uint8_t rd, uint8_t opcode) {
	uint32_t w = 0;
	w |= ((uint32_t)(imm & 0xFFF)) << 20;
	w |= ((uint32_t)rs1 & 0x1F) << 15;
	w |= ((uint32_t)funct3 & 0x07) << 12;
	w |= ((uint32_t)rd & 0x1F) << 7;
	w |= ((uint32_t)opcode & 0x7F);
	return w;
}

uint32_t Assembler::encode_s(int32_t imm, uint8_t rs2, uint8_t rs1, uint8_t funct3, uint8_t opcode) {
	uint32_t imm_u = (uint32_t)imm;
	uint32_t w = 0;
	w |= ((imm_u >> 5) & 0x7F) << 25;
	w |= ((uint32_t)rs2 & 0x1F) << 20;
	w |= ((uint32_t)rs1 & 0x1F) << 15;
	w |= ((uint32_t)funct3 & 0x07) << 12;
	w |= (imm_u & 0x1F) << 7;
	w |= ((uint32_t)opcode & 0x7F);
	return w;
}

uint32_t Assembler::encode_b(int32_t imm, uint8_t rs2, uint8_t rs1, uint8_t funct3, uint8_t opcode) {
	uint32_t imm_u = (uint32_t)imm;
	uint32_t w = 0;
	// imm[12|10:5|4:1|11]
	w |= ((imm_u >> 12) & 0x1) << 31;
	w |= ((imm_u >> 5) & 0x3F) << 25;
	w |= ((uint32_t)rs2 & 0x1F) << 20;
	w |= ((uint32_t)rs1 & 0x1F) << 15;
	w |= ((uint32_t)funct3 & 0x07) << 12;
	w |= ((imm_u >> 1) & 0xF) << 8;
	w |= ((imm_u >> 11) & 0x1) << 7;
	w |= ((uint32_t)opcode & 0x7F);
	return w;
}

uint32_t Assembler::encode_j(int32_t imm, uint8_t rd, uint8_t opcode) {
	uint32_t imm_u = (uint32_t)imm;
	uint32_t w = 0;
	// imm[20|10:1|11|19:12]
	w |= ((imm_u >> 20) & 0x1) << 31;
	w |= ((imm_u >> 1) & 0x3FF) << 21;
	w |= ((imm_u >> 11) & 0x1) << 20;
	w |= ((imm_u >> 12) & 0xFF) << 12;
	w |= ((uint32_t)rd & 0x1F) << 7;
	w |= ((uint32_t)opcode & 0x7F);
	return w;
}

uint32_t Assembler::encode_u(int32_t imm, uint8_t rd, uint8_t opcode) {
	uint32_t w = 0;
	w |= ((uint32_t)imm & 0xFFFFF000);
	w |= ((uint32_t)rd & 0x1F) << 7;
	w |= ((uint32_t)opcode & 0x7F);
	return w;
}

vector<Assembler::TokenizedLine> Assembler::first_pass(istream &in, map<string, uint32_t> &symbols) {
	vector<TokenizedLine> toks;
	string line;
	uint32_t pc = 0;
	int line_number = 0;
	while (getline(in, line)) {
		line_number++;
		string noComment = line.substr(0, line.find('#'));
		noComment = trim(noComment);
		if (noComment.empty()) continue;

		TokenizedLine tl;
		tl.line_number = line_number;
		// handle label at start
		size_t colon = noComment.find(':');
		string rest = noComment;
		if (colon != string::npos) {
			string lbl = trim(noComment.substr(0, colon));
			if (!lbl.empty()) {
				string key = lower(lbl);
				if (symbols.count(key)) throw runtime_error("Duplicate label: " + lbl);
				symbols[key] = pc;
				tl.label = lbl;
			}
			rest = trim(noComment.substr(colon + 1));
			if (rest.empty()) {
				// label-only line
				toks.push_back(tl);
				continue;
			}
		}

		// mnemonic and operands
		size_t sp = rest.find_first_of(" \t");
		string mnemonic = (sp == string::npos) ? rest : rest.substr(0, sp);
		string ops = (sp == string::npos) ? string() : trim(rest.substr(sp));
		tl.mnemonic = lower(mnemonic);
		if (!ops.empty()) tl.operands = split_operands(ops);

		toks.push_back(tl);
		// Increment PC only for instruction (not empty after label-only)
		pc += 4;
	}
	return toks;
}

static int32_t sign_extend(int32_t value, int bits) {
	int32_t mask = 1 << (bits - 1);
	value = value & ((1 << bits) - 1);
	return (value ^ mask) - mask;
}

uint32_t Assembler::assemble_one(const TokenizedLine &tl, const map<string, uint32_t> &symbols, uint32_t pc) {
	const string &m = tl.mnemonic;
	auto need = [&](size_t n) {
		if (tl.operands.size() != n) {
			throw runtime_error("Line " + to_string(tl.line_number) + ": expected " + to_string(n) + " operands for '" + m + "'");
		}
	};

	auto parse_reg = [&](const string &s){ return (uint8_t)reg_index(s); };
	auto parse_imm = [&](const string &s){ return parse_number(s); };
	auto parse_symbol_or_imm = [&](const string &s) -> int32_t {
		if (is_number(s)) return parse_imm(s);
		string key = lower(s);
		auto it = symbols.find(key);
		if (it == symbols.end()) throw runtime_error("Unknown symbol: " + s);
		return (int32_t)it->second;
	};

	// R-type: add, sub, sll, srl, and, or, xor, slt, mul, div, divu, rem, remu
	if (m == "add" || m == "sub" || m == "sll" || m == "srl" || m == "and" || m == "or" || m == "xor" || m == "slt" || m == "mul" || m == "div" || m == "divu" || m == "rem" || m == "remu") {
		need(3);
		uint8_t rd = parse_reg(tl.operands[0]);
		uint8_t rs1 = parse_reg(tl.operands[1]);
		uint8_t rs2 = parse_reg(tl.operands[2]);
		uint8_t funct3 = 0;
		uint8_t funct7 = 0;
		if (m == "add") { funct3 = 0x0; funct7 = 0x00; }
		else if (m == "sub") { funct3 = 0x0; funct7 = 0x20; }
		else if (m == "sll") { funct3 = 0x1; funct7 = 0x00; }
		else if (m == "srl") { funct3 = 0x5; funct7 = 0x00; }
		else if (m == "and") { funct3 = 0x7; funct7 = 0x00; }
		else if (m == "or") { funct3 = 0x6; funct7 = 0x00; }
		else if (m == "xor") { funct3 = 0x4; funct7 = 0x00; }
		else if (m == "slt") { funct3 = 0x2; funct7 = 0x00; }
		else if (m == "mul") { funct3 = 0x0; funct7 = 0x01; }
		else if (m == "div") { funct3 = 0x4; funct7 = 0x01; }
		else if (m == "divu") { funct3 = 0x5; funct7 = 0x01; }
		else if (m == "rem") { funct3 = 0x6; funct7 = 0x01; }
		else if (m == "remu") { funct3 = 0x7; funct7 = 0x01; }
		return encode_r(funct7, rs2, rs1, funct3, rd, 0x33);
	}

	// I-type ALU: addi, xori, ori, andi, slti, slli, srli
	if (m == "addi" || m == "xori" || m == "ori" || m == "andi" || m == "slti" || m == "slli" || m == "srli") {
		need(3);
		uint8_t rd = parse_reg(tl.operands[0]);
		uint8_t rs1 = parse_reg(tl.operands[1]);
		int32_t imm = parse_symbol_or_imm(tl.operands[2]);
		uint8_t funct3 = 0;
		if (m == "addi") funct3 = 0x0;
		else if (m == "slti") funct3 = 0x2;
		else if (m == "xori") funct3 = 0x4;
		else if (m == "ori") funct3 = 0x6;
		else if (m == "andi") funct3 = 0x7;
		else if (m == "slli") { funct3 = 0x1; imm &= 0x1F; }
		else if (m == "srli") { funct3 = 0x5; imm &= 0x1F; }
		return encode_i(imm, rs1, funct3, rd, 0x13);
	}

	// Loads: lb, lh, lw (I), lbu, lhu
	if (m == "lb" || m == "lh" || m == "lw" || m == "lbu" || m == "lhu") {
		need(2);
		uint8_t rd = parse_reg(tl.operands[0]);
		string offbase = tl.operands[1];
		size_t lp = offbase.find('(');
		size_t rp = offbase.find(')');
		if (lp == string::npos || rp == string::npos) throw runtime_error("Malformed load address");
		string off = trim(offbase.substr(0, lp));
		string base = trim(offbase.substr(lp+1, rp - lp - 1));
		int32_t imm = parse_symbol_or_imm(off);
		uint8_t rs1 = parse_reg(base);
		uint8_t funct3 = 0;
		if (m == "lb") funct3 = 0x0;
		else if (m == "lh") funct3 = 0x1;
		else if (m == "lw") funct3 = 0x2;
		else if (m == "lbu") funct3 = 0x4;
		else if (m == "lhu") funct3 = 0x5;
		return encode_i(imm, rs1, funct3, rd, 0x03);
	}

	// Stores: sb, sh, sw (S)
	if (m == "sb" || m == "sh" || m == "sw") {
		need(2);
		uint8_t rs2 = parse_reg(tl.operands[0]);
		string offbase = tl.operands[1];
		size_t lp = offbase.find('(');
		size_t rp = offbase.find(')');
		if (lp == string::npos || rp == string::npos) throw runtime_error("Malformed store address");
		string off = trim(offbase.substr(0, lp));
		string base = trim(offbase.substr(lp+1, rp - lp - 1));
		int32_t imm = parse_symbol_or_imm(off);
		uint8_t rs1 = parse_reg(base);
		uint8_t funct3 = 0;
		if (m == "sb") funct3 = 0x0;
		else if (m == "sh") funct3 = 0x1;
		else if (m == "sw") funct3 = 0x2;
		return encode_s(imm, rs2, rs1, funct3, 0x23);
	}

	// Branches: beq, bne, blt, bge
	if (m == "beq" || m == "bne" || m == "blt" || m == "bge") {
		need(3);
		uint8_t rs1 = parse_reg(tl.operands[0]);
		uint8_t rs2 = parse_reg(tl.operands[1]);
		int32_t target = parse_symbol_or_imm(tl.operands[2]);
		int32_t rel = (int32_t)target - (int32_t)pc; // PC-relative, already word-aligned
		if (rel % 2 != 0) throw runtime_error("Branch target not 2-byte aligned");
		int32_t imm = rel; // assembler expects full immediate; encode_b packs bits
		uint8_t funct3 = 0;
		if (m == "beq") funct3 = 0x0;
		else if (m == "bne") funct3 = 0x1;
		else if (m == "blt") funct3 = 0x4;
		else if (m == "bge") funct3 = 0x5;
		return encode_b(imm, rs2, rs1, funct3, 0x63);
	}

	// jal (J), jalr (I)
	if (m == "jal") {
		if (tl.operands.size() == 2) {
			uint8_t rd = parse_reg(tl.operands[0]);
			int32_t target = parse_symbol_or_imm(tl.operands[1]);
			int32_t rel = (int32_t)target - (int32_t)pc;
			return encode_j(rel, rd, 0x6F);
		} else if (tl.operands.size() == 1) {
			uint8_t rd = 1; // ra
			int32_t target = parse_symbol_or_imm(tl.operands[0]);
			int32_t rel = (int32_t)target - (int32_t)pc;
			return encode_j(rel, rd, 0x6F);
		} else {
			throw runtime_error("Line " + to_string(tl.line_number) + ": jal expects 1 or 2 operands");
		}
	}
	if (m == "jalr") {
		need(3);
		uint8_t rd = parse_reg(tl.operands[0]);
		uint8_t rs1 = parse_reg(tl.operands[1]);
		int32_t imm = parse_symbol_or_imm(tl.operands[2]);
		return encode_i(imm, rs1, 0x0, rd, 0x67);
	}

	// LUI/AUIPC (U)
	if (m == "lui" || m == "auipc") {
		need(2);
		uint8_t rd = parse_reg(tl.operands[0]);
		int32_t imm = parse_symbol_or_imm(tl.operands[1]);
		uint8_t opcode = (m == "lui") ? 0x37 : 0x17;
		return encode_u(imm, rd, opcode);
	}

	// Simple pseudo-instructions
	if (m == "nop") {
		return encode_i(0, 0, 0, 0, 0x13);
	}
	if (m == "li") {
		need(2);
		uint8_t rd = parse_reg(tl.operands[0]);
		int32_t imm = parse_symbol_or_imm(tl.operands[1]);
		// 32-bit immediate: use lui+addi if needed
		if (imm >= -2048 && imm <= 2047) {
			return encode_i(imm, 0, 0x0, rd, 0x13);
		} else {
			// Return only first word here; caller will not handle multiword. For simplicity, allow only 12-bit li.
			throw runtime_error("li immediate out of 12-bit range; use lui/addi");
		}
	}

	throw runtime_error("Line " + to_string(tl.line_number) + ": unsupported mnemonic '" + m + "'");
}

AssembleResult Assembler::assemble_file(const string& path) {
	ifstream in(path);
	if (!in) throw runtime_error("Failed to open input file: " + path);
	map<string,uint32_t> symbols;
	vector<TokenizedLine> lines = first_pass(in, symbols);

	AssembleResult res;
	res.symbols = symbols;
	uint32_t pc = 0;
	for (const auto &tl : lines) {
		if (tl.mnemonic.empty()) { continue; }
		uint32_t w = assemble_one(tl, symbols, pc);
		res.machine_words.push_back(w);
		pc += 4;
	}
	return res;
}

