# Jason Toon Converter ("jason_toon")

```text
❯ build/jason_toon -i demo_data/hl7_adt_a01_1.json -m
 __________________________________
/ messageType: ADT^A01             \
| segments:                        |
|   MSH:                           |
|     dateTime: 202604251000       |
|     field_1: |                   |
|     field_2: "^~\\&"             |
|     sendingApplication: Hospital |
|   OBX[2]{unit,value}:            |
|     10^9/l,14.80                 |
|     normal,5.00-10.00            |
|   PID:                           |
|     familyName: Doe              |
|     givenName: John              |
\     patientID: 12345             /
 ----------------------------------
        \   ^__^
         \  (oo)\_______
            (__)\       )\/\
                ||----w |
                ||     ||
```


`jason_toon` is a lightweight, fast C++ command-line utility for converting standard JSON data into the **[Token-Oriented Object Notation (TOON)](https://toonformat.dev/)** format. 

TOON is a compact, schema-aware data serialization format designed to be highly token-efficient for LLM prompts. By leveraging YAML-like indentation for nested objects and CSV-like tabular structures for arrays, `jason_toon` compresses redundant JSON structures while maintaining human readability.

As a bonus feature, the tool can also wrap your encoded TOON output inside an ASCII-art cow speech bubble! 🐮

## Features

- **JSON to TOON Encoding**: Converts any valid JSON file or stream into the strict TOON format.
- **Tabular Optimization**: Automatically detects uniform arrays of objects and encodes them using TOON's highly compact tabular syntax (e.g., `key[N]{fields}:`).
- **Stream Support**: Read from standard input (`STDIN`) and write to standard output (`STDOUT`), enabling easy pipeline integration.
- **Message Bubble Mode**: Wraps the output in a stylized ASCII speech bubble using the `-m` flag.

## Dependencies

- **C++17 Compiler** (e.g., GCC, Clang)
- **CMake** (3.14 or higher)
- **nlohmann/json**: Automatically fetched and linked during the CMake build process.

## Building the Project

The project uses CMake for managing the build. Follow these steps to compile the application:

```bash
mkdir build
cd build
cmake -DCMAKE_BUILD_TYPE=Release ..
make
```

The executable will be located in the `build/` directory.

## Usage

You can view the full help menu by running:
```bash
./build/jason_toon --help
```

### Basic File Conversion

To convert a JSON file and print the output to the console:
```bash
./build/jason_toon -i input.json
```

To convert a JSON file and save the output to a new file:
```bash
./build/jason_toon -i input.json -o output.toon
```

### Using Standard Input/Output (Pipes)

If you don't specify an input or output file, the tool gracefully uses `STDIN` and `STDOUT` by default:
```bash
echo '{"hello": "world"}' | ./build/jason_toon
```

### The Message Bubble Option

To print the encoded TOON text inside an ASCII art cow speech bubble, simply append the `-m` or `--message-bubble` flag:
```bash
./build/jason_toon -i demo_data/hl7_adt_a01_1.json -m
```

## Example

**Input JSON**:
```json
{
  "messageType": "ADT^A01",
  "segments": {
    "MSH": {
      "field_1": "|",
      "field_2": "^~\\&",
      "sendingApplication": "Hospital"
    },
    "OBX": [
      {
        "value": "14.80",
        "unit": "10^9/l"
      },
      {
        "value": "5.00-10.00",
        "unit": "normal"
      }
    ]
  }
}
```

**Output TOON Format (`./build/jason_toon -i input.json`)**:
```text
messageType: ADT^A01
segments:
  MSH:
    field_1: |
    field_2: "^~\\&"
    sendingApplication: Hospital
  OBX[2]{unit,value}:
    10^9/l,14.80
    normal,5.00-10.00
```

<img width="668" height="535" alt="image" src="https://github.com/user-attachments/assets/fc846208-7907-4a78-a695-8e91b0594a4c" />

