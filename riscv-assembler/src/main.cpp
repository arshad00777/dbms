#include <bits/stdc++.h>
#include "assembler.hpp"

using namespace std;

static void print_usage(const char* argv0) {
	cerr << "Usage: " << argv0 << " <input.s> [-o output.hex]" << '\n';
	cerr << "Options:" << '\n';
	cerr << "  -o <file>   Output hex file (one 32-bit word per line)" << '\n';
	cerr << "  --bin <f>   Output raw binary (little-endian)" << '\n';
	cerr << "  --sym <f>   Dump symbol table to file" << '\n';
}

int main(int argc, char** argv) {
	ios::sync_with_stdio(false);
	cin.tie(nullptr);

	if (argc < 2) {
		print_usage(argv[0]);
		return 1;
	}

	string inputPath;
	string outHexPath;
	string outBinPath;
	string symPath;

	for (int i = 1; i < argc; ++i) {
		string arg = argv[i];
		if (arg == "-o" && i + 1 < argc) {
			outHexPath = argv[++i];
		} else if (arg == "--bin" && i + 1 < argc) {
			outBinPath = argv[++i];
		} else if (arg == "--sym" && i + 1 < argc) {
			symPath = argv[++i];
		} else if (arg == "-h" || arg == "--help") {
			print_usage(argv[0]);
			return 0;
		} else if (arg.size() && arg[0] != '-') {
			inputPath = arg;
		} else {
			cerr << "Unknown argument: " << arg << "\n";
			print_usage(argv[0]);
			return 1;
		}
	}

	if (inputPath.empty()) {
		cerr << "No input file provided" << '\n';
		return 1;
	}

	try {
		Assembler assembler;
		AssembleResult result = assembler.assemble_file(inputPath);

		if (!symPath.empty()) {
			ofstream so(symPath);
			for (auto &kv : result.symbols) {
				so << kv.first << ": 0x" << hex << setw(8) << setfill('0') << kv.second << dec << "\n";
			}
		}

		if (!outHexPath.empty()) {
			ofstream ho(outHexPath);
			for (uint32_t word : result.machine_words) {
				ho << hex << setw(8) << setfill('0') << word << dec << "\n";
			}
		}

		if (!outBinPath.empty()) {
			ofstream bo(outBinPath, ios::binary);
			for (uint32_t word : result.machine_words) {
				unsigned char b0 = word & 0xFF;
				unsigned char b1 = (word >> 8) & 0xFF;
				unsigned char b2 = (word >> 16) & 0xFF;
				unsigned char b3 = (word >> 24) & 0xFF;
				bo.write(reinterpret_cast<char*>(&b0), 1);
				bo.write(reinterpret_cast<char*>(&b1), 1);
				bo.write(reinterpret_cast<char*>(&b2), 1);
				bo.write(reinterpret_cast<char*>(&b3), 1);
			}
		}

		// Default to stdout hex if no outputs specified
		if (outHexPath.empty() && outBinPath.empty()) {
			for (uint32_t word : result.machine_words) {
				cout << hex << setw(8) << setfill('0') << word << dec << "\n";
			}
		}

	} catch (const exception &ex) {
		cerr << "Assembly failed: " << ex.what() << "\n";
		return 2;
	}

	return 0;
}

