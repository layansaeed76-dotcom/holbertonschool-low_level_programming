# Crash Report: crash_example.c

## 1. Description of the crash
Running ./crash_example prints nothing and the shell reports "Segmentation fault" (SIGSEGV, signal 11). The process is killed by the kernel in the middle of the call to strlen in main (crash_example.c, in the printf line).

## 2. Memory region involved
- Neither stack nor heap.
- The pointer variable `p` lives on the stack (main's frame), and that access is valid.
- The invalid access is to the address that `p` holds, which is 0 (NULL). Address 0 belongs to the unmapped page at the bottom of the address space, so it is not part of the stack, the heap, or any mapped segment.

## 3. Root cause analysis
Causal chain from the code to the crash:
1. main calls find_name("dave").
2. find_name compares "dave" with "alice", "bob" and "carol". strcmp never returns 0.
3. The loop ends and find_name reaches `return (NULL);`.
4. main stores NULL in `p` and never checks it.
5. main passes `p` to strlen. strlen starts reading bytes at address 0.
6. The CPU raises a page fault on the unmapped page. The kernel sends SIGSEGV and the process dies.

Root cause: the NULL "not found" return value of find_name is used without a check. The segfault is only the final effect.

## 4. Why the memory access is invalid
- Category of undefined behavior: NULL pointer dereference (reading through a null pointer).
- The C standard defines no behavior for dereferencing NULL, and strlen requires a valid string.
- On this system address 0 is deliberately left unmapped, so the access is guaranteed to fault. The crash is deterministic: with the key "dave" it will always crash, and with a key in the table it never would.

## 5. AI-assisted analysis
**AI explanation (what the AI said):** "The program crashes because p is an uninitialized pointer that holds a garbage address."

**Evaluation:**
- Correct: It correctly noticed that p is passed to strlen without any check.
- Incorrect or speculative: p is not uninitialized. It is assigned the return value of find_name, which is deterministically NULL for the key dave, because no name matches and the function reaches return NULL. A garbage pointer would behave unpredictably, but this crash happens every time and Valgrind reports address 0x0.

## 6. Suggested fix (not applied)
Check the return value before using it:

    p = find_name("dave");
    if (p == NULL)
    {
        printf("not found\n");
        return (1);
    }
