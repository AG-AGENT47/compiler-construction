# Compiler Frontend — Lexer and LL(1) Parser

A compiler frontend written in C for a custom grammar, built as a group project (CS F363 Compiler Construction, BITS Pilani, 2024) by a 6-person team. Implements a complete DFA-based lexical analyser and an LL(1) predictive parser with automated FIRST/FOLLOW set computation and parse table construction.

---

## Implementation Status

### Done
- [x] **Twin-buffer lexer** — DFA-based maximal munch tokenizer with two 256-char buffers, moving and start pointers, and a selector to handle tokens spanning buffer boundaries
- [x] **Comment removal** — strips `%`-style comments before tokenization
- [x] **Keyword lookup table** — populated from `lexeme.txt`; distinguishes keywords from identifiers
- [x] **`tokenInfo` struct** — carries token type (string), lexeme (string), and line number per token
- [x] **Symbol table** — maps entry number → token index, lexeme index, line number
- [x] **Grammar file reader** — parses `grammar.txt` into a `grammar` struct of `parseRule` objects
- [x] **FIRST set computation** — `findFirst()` with memoization via `firstVisited[]`
- [x] **FOLLOW set computation** — `findFollow()` with memoization via `followVisited[]`; outputs to `firstAndFollow.txt`
- [x] **LL(1) parse table construction** — `createParseTable()` builds a 52 non-terminal × 57 terminal table
- [x] **SET ADT** — used for FIRST/FOLLOW sets; supports union, add, remove, find
- [x] **Stack ADT** — implemented for use by the parser
- [x] **File Reader** — handles grammar and token file I/O
- [x] **Makefile** — builds `stage1exe` from all modules
- [x] **6 test programs** (`t1.txt`–`t6.txt`) — `t1`–`t4` tokenize successfully with output files

### Needs Implementation
- [ ] **`parseInputSourceCode()`** — currently an empty stub; should drive the LL(1) parsing loop using the parse table and a stack, consuming tokens from the lexer
- [ ] **`printParseTree()`** — currently an empty stub; should traverse and print the completed parse tree to an output file
- [ ] **Parse Tree ADT** (`treeADT.c`) — `add_child()`, `delete_child()`, `get_nth_child()` are empty stubs; `tree_node` struct and `parseTree` struct need fields defined
- [ ] **Synch-based error recovery** — token-not-in-FIRST and FOLLOW-set synchronization for graceful parse error handling
- [ ] **Segfault on `t5.txt`** — partial tokenization; root cause needs investigation (likely a DFA edge case or buffer boundary issue)

---

## Project Structure

```
├── driver.c            # Main entry point — menu-driven CLI (comment removal, tokenize, parse, time analysis)
├── lexer.c / lexer.h   # Lexical analyser — twin buffer, getNextToken, comment removal
├── lexerDef.h          # Type definitions: twinBuffer, tokenInfo, symbolTable
├── parser.c / parser.h # Grammar reader, FIRST/FOLLOW, parse table construction
├── parserDef.h         # Type definitions: grammar, rule, pattern, TABLE, FirstAndFollow
├── treeADT.c / .h      # Parse tree ADT (partially stubbed — see above)
├── setADT.c / .h       # SET ADT for FIRST/FOLLOW sets
├── stackADT.c / .h     # Stack ADT for LL(1) parsing
├── fileReader.c / .h   # File reader utilities
├── filerelatedcode.c   # Additional file handling
├── grammar.txt         # Full grammar specification
├── lexeme.txt          # Keyword lookup table
├── terminal.txt        # List of all terminal symbols (57)
├── non_terminal.txt    # List of all non-terminal symbols (52)
├── firstAndFollow.txt  # Auto-generated FIRST/FOLLOW output
├── t1.txt – t6.txt     # Test programs
├── t1_tokenized.txt – t4_tokenized.txt  # Tokenizer output for t1–t4
└── makefile
```

---

## Build and Run

### Prerequisites
- GCC (any recent version)
- macOS / Linux

### Build
```bash
make
```

### Run
```bash
./stage1exe <test_file> <output_file>
# Example:
./stage1exe t1.txt output.txt
```

The CLI offers 4 options:
1. **Comment Removal** — strips comments and saves to `comments_removed.txt`
2. **Print Tokens and Lexemes** — runs the lexer and writes output to `lexerOutput.txt`
3. **Parsing** — LL(1) parse (stub — not yet functional)
4. **Time Analysis** — prints CPU time for lexer and parser stages

### Clean
```bash
make clean
```

---

## Team

Group 34 — CS F363 Compiler Construction, BITS Pilani (2024)

Aryaman Chauhan, Devansh, Arnav Gujarathi, Akshaj Dixit, Tanushi Garg, Avyakt Garg
