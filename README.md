# BrainC Programming Language

**BrainC** is a minimalist, high-performance, and Turing-complete esoteric programming language. Its internal architecture is deeply inspired by the pragmatism and clarity of **CPython**, combining a stack-based virtual machine, a unified dynamic typing system powered by a C `union` structure, and strict memory management.

Unlike traditional esoteric languages based on single-character commands (such as Brainfuck), BrainC introduces advanced software engineering concepts such as **named tapes**, isolated **subroutines (subs)**, and lightweight **aliases** acting as dynamic pointers.

[view  article on esolang](https://esolangs.org/wiki/BrainC)

---

## ⚙️ Core Architectural Concepts

The BrainC interpreter unifies all variables under a single fundamental structure (`BC_Value`), which can represent three distinct types:

1. **Tapes (`&tape`)**: The primary storage unit. Each tape consists of a dynamic array of integers and maintains its own independent read/write head.
2. **Subs (`@sub`)**: Global execution routines. Faithful to a state-machine philosophy, subs take no arguments and return no values. All data persistence and communication happen through shared global tapes.
3. **Aliases (`&alias:&target`)**: Secure, dynamic indirections. The interpreter resolves aliases recursively, automatically halting via a maximum depth safety check (`BC_RESOLVE_MAX_DEPTH`) to prevent infinite pointer loops.

---

## 🕹️ Syntax & Operators

BrainC has **zero keywords**. The entire language is driven by symbolic operators applied directly to the slot currently pointed to by the active tape's read head:

| Operator | Action | Description (C Equivalent) |
| :--- | :--- | :--- |
| `++` | Increment | `tape->data[tape->head]++;` |
| `--` | Decrement | `tape->data[tape->head]--;` |
| `~>` | Direct Assignment | `tape->data[tape->head] = value;` |
| `<~` | Value Transfer | `tapeB->data[tapeB->head] = tapeA->data[tapeA->head];` |
| `=>` | Move Read Head | `tapeB->head = tapeA->data[tapeA->head];` |
| `&tape [ ... ];` | Conditional Loop | A `while` loop that runs as long as the current slot of `tape` is not `0`. |
| `@sub;` | Routine Call | Jumps to the bytecode execution of the designated subroutine. |
| `#module;` | Import / Include | Loads a native C module (Builtin) or an external script file. |

---

## 📝 Code Example: Conditional Branching (If/Else)

The following example demonstrates how to simulate standard `if/else` logic within the BrainC architecture. This program prompts the user for a number and checks if it matches the "Magic Number" (42).

```brainc
#std_io;
#"res/if_equal.bc";

&msg_win:["Win !"];
&msg_lose:["Lose..."];

&magic_number:[1];
42 ~> &magic_number;

&if_equal_body: {
    &std_out_txt_tgt:&msg_win;
    @std_out_txt;
};

&else_equal_body: {
    &std_out_txt_tgt:&msg_lose;
    @std_out_txt;
};

&std_out_txt_tgt:["Enter number : "];
@std_out_txt;

@std_in_num;
&std_in_num_res ~> &if_equal_left;

&magic_number ~> &if_equal_right;

@if_equal;