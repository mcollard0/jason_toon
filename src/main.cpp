#include <iostream>
#include <fstream>
#include <string>
#include <nlohmann/json.hpp>
#include "ToonConverter.hpp"

using json = nlohmann::json;

void print_usage(const char* prog_name) {
    std::cerr << "Usage: " << prog_name << " [-i <input_file>] [-o <output_file>] [-m|--message-bubble]\n";
    std::cerr << "If no input file is provided, reads from STDIN.\n";
    std::cerr << "If no output file is provided, writes to STDOUT.\n";
    std::cerr << "Use -m or --message-bubble to wrap the output in an ASCII speech bubble.\n";
}

int main(int argc, char** argv) {
    std::string input_file = "";
    std::string output_file = "";
    bool use_message_bubble = false;

    // Basic argument parsing
    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "-i" && i + 1 < argc) {
            input_file = argv[++i];
        } else if (arg == "-o" && i + 1 < argc) {
            output_file = argv[++i];
        } else if (arg == "-m" || arg == "--message-bubble") {
            use_message_bubble = true;
        } else if (arg == "-h" || arg == "--help") {
            print_usage(argv[0]);
            return 0;
        } else {
            std::cerr << "Unknown argument: " << arg << "\n";
            print_usage(argv[0]);
            return 1;
        }
    }

    std::istream* input_stream = &std::cin;
    std::ifstream ifs;
    if (!input_file.empty()) {
        ifs.open(input_file);
        if (!ifs.is_open()) {
            std::cerr << "Error: Could not open input file " << input_file << "\n";
            return 1;
        }
        input_stream = &ifs;
    }

    std::ostream* output_stream = &std::cout;
    std::ofstream ofs;
    if (!output_file.empty()) {
        ofs.open(output_file);
        if (!ofs.is_open()) {
            std::cerr << "Error: Could not open output file " << output_file << "\n";
            return 1;
        }
        output_stream = &ofs;
    }

    try {
        json j;
        *input_stream >> j;

        // Encode the JSON to TOON format
        std::string result = ToonConverter::encode(j);
        
        // Remove trailing newline if wrapping in bubble for clean formatting
        if (!result.empty() && result.back() == '\n') {
            result.pop_back();
        }

        if (use_message_bubble) {
            result = ToonConverter::buildSpeechBubble(result);
        } else {
            result += "\n";
        }
        
        *output_stream << result;
    } catch (const json::parse_error& e) {
        std::cerr << "JSON Parse Error: " << e.what() << "\n";
        return 1;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }

    return 0;
}
