# Jason Toon Architecture

## Overview
The `jason_toon` application is a C++ command-line utility designed to parse JSON messages and encode them into the **Token-Oriented Object Notation (TOON)** format. TOON is a token-efficient, human-readable data serialization format that uses YAML-like indentation for objects and CSV-like tabular structures for arrays. The application supports reading JSON from standard input (`STDIN`) or a file, and outputs the resulting TOON format to standard output (`STDOUT`) or a file. It also provides an optional ASCII speech bubble format via the `-m` flag.

## High-Level Architecture

The system is broken down into four primary modules:

1. **Input Provider (`InputManager`)**
   - Responsible for acquiring the raw JSON string.
   - **Sources**: Can stream data from `std::cin` (STDIN) or read from a standard `std::ifstream` (File).
   - **Abstraction**: Provides a common interface (`std::istream` reference) so the parser doesn't need to care where the data came from.

2. **JSON Parser (`JsonParser`)**
   - Parses the raw JSON string into a structured C++ representation.
   - Validates the JSON schema/format to ensure required fields for the TOON conversion are present.
   - **Recommended Library**: `nlohmann/json` or `rapidjson` for robust, standard-compliant parsing.

3. **TOON Encoder (`ToonConverter`)**
   - The core business logic of the application.
   - Recursively traverses the parsed JSON data and maps it to the TOON format specification:
     - Formats uniform arrays of objects into compact tabular syntax (e.g., `key[N]{fields}:`).
     - Formats simple primitive arrays as inline arrays.
     - Formats nested objects using strict, space-based indentation.
   - Also provides a utility to optionally wrap the output in a stylized ASCII speech bubble.

4. **Output Provider (`OutputManager`)**
   - Responsible for writing the final TOON string to the desired destination.
   - **Destinations**: Can output to `std::cout` (STDOUT) or write to a `std::ofstream` (File).

## Data Flow

```mermaid
flowchart LR
    A1[STDIN] --> B(InputManager)
    A2[File In] --> B
    B -- Raw JSON String --> C(JsonParser)
    C -- C++ Struct/Object --> D(ToonConverter)
    D -- TOON String --> E(OutputManager)
    E --> F1[STDOUT]
    E --> F2[File Out]
```

## Component Details

### `AppConfig`
- Parses command-line arguments.
- Determines the input source (`-i <file>` or STDIN).
- Determines the output destination (`-o <file>` or STDOUT).
- Toggles the ASCII speech bubble output (`-m` or `--message-bubble`).

### Execution Flow (`main.cpp`)
Orchestrates the components based on `AppConfig`.
1. Initializes `AppConfig` to parse CLI arguments.
2. Sets up `InputManager` and `OutputManager` streams.
3. Reads JSON using `InputManager`.
4. Passes data to `JsonParser`.
5. Passes parsed structured data to `ToonConverter` for serialization.
6. Wraps output in a speech bubble if `-m` is specified.
7. Passes the final formatted string to `OutputManager`.
8. Handles any exceptions (e.g., invalid JSON, missing files, permission issues) and returns appropriate POSIX exit codes.

## Error Handling
- **Input Errors**: Handle missing files or unreadable streams gracefully.
- **Parsing Errors**: Catch JSON syntax errors and output meaningful error messages indicating the failure point.
- **Encoding Errors**: Handle unsupported types during the JSON-to-TOON traversal.
- **Output Errors**: Handle disk full or permission denied errors when writing to files.
