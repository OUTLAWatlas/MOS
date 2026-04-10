# Multiprogramming Operating System (MOS) Simulator

This repository contains Phase 1 of a Multiprogramming Operating System (MOS) simulator in C++.

Phase 1 focuses on the core machine model, loader, basic monitor services, and user program execution cycle.

## Phase Status

- Current status: Phase 1 complete
- Scope: Base MOS architecture and instruction execution
- Out of scope in this phase: paging, advanced interrupts, scheduling policies, and protection mechanisms

## Hardware Model (Phase 1)

- Memory: `char M[100][4]` (100 words, each 4 bytes)
- Instruction Register: `char IR[4]`
- General Purpose Register: `char R[4]`
- Condition Toggle: `bool C`
- Instruction Counter: `int IC`
- Service Interrupt: `int SI`

## File Structure

- `mos.h`: MOS class interface and hardware structure declarations
- `mos.cpp`: Loader, execution loop, monitor mode, and service operations
- `main.cpp`: Program entry point and runtime error handling

## Supported Control Cards

- `$AMJ`: Start of a new job, initializes machine state
- `$DTA`: Start execution for current loaded job
- `$END`: End of current job definition

## Supported Instructions (Phase 1)

- `LRxx`: Load register `R` from memory location `xx`
- `SRxx`: Store register `R` into memory location `xx`
- `CRxx`: Compare register `R` with memory location `xx`, sets `C`
- `BTxx`: Branch to `xx` if `C` is true
- `GDxx`: Read one 10-word data block from input into memory at `xx`
- `PDxx`: Write one 10-word block from memory at `xx` to output
- `H`: Halt program, terminate job output with two blank lines

Address `xx` is interpreted as a two-digit decimal memory address from `00` to `99`.

## Build

### g++ (MinGW or GCC)

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp mos.cpp -o mos.exe
```

### MSVC

```powershell
cl /std:c++17 /EHsc /W4 main.cpp mos.cpp /Fe:mos.exe
```

## Run

```bash
mos.exe input.txt output.txt
```

If arguments are not passed, defaults are used:

- Input: `input.txt`
- Output: `output.txt`

## Input Format Notes

- Program cards are loaded after `$AMJ` and before `$DTA`
- Data lines for `GD` are consumed from lines following `$DTA`
- Each `PD` writes one output line
- Each `H` emits exactly two blank lines to separate jobs

## Example Input (Single Job)

```text
$AMJ
GD10PD10H
$DTA
HELLOWORLD1234567890
$END
```

## Error Handling

- Fails fast on input/output file open errors
- Throws on program memory overflow during load
- Stops execution on invalid opcode or invalid operand address
- Protects memory accesses with bounds checks

## Roadmap

Planned next phases may include:

- Phase 2: Program interrupts and error interrupt handling model
- Phase 3: Paging, memory management enhancements, and richer job control
- Phase 4: Scheduling and extended multiprogramming behavior