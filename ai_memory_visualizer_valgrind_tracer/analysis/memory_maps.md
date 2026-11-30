# Memory Maps Analysis

## 1. stack_example.c

### Stack vs Heap
- `x`, `n` and `result` all live on the **stack**.
- This program makes no heap allocation.

### Memory map at the deepest call: factorial(1)

| Frame (newest first) | Variable | Value | Region |
|----------------------|----------|-------|--------|
| factorial(1) | n | 1 | stack |
| factorial(1) | result | uninitialized | stack |
| factorial(2) | n | 2 | stack |
| factorial(2) | result | uninitialized, waiting for factorial(1) | stack |
| factorial(3) | n | 3 | stack |
| factorial(3) | result | uninitialized, waiting for factorial(2) | stack |
| main | x | uninitialized | stack |

### Variable lifetimes
- `n` and `result` are created on function entry and destroyed on return.
- Each recursive call has its own separate `n` and `result`.
- `x` lives from the start of `main` until `main` returns.

### Unwinding
- factorial(1) returns 1 and its frame is destroyed.
- factorial(2): result = 2 * 1 = 2, then returns.
- factorial(3): result = 3 * 2 = 6, then returns.
- main stores 6 in `x`.

## 2. aliasing_example.c

### Stack vs Heap
- `a` and `b` are pointer variables on the **stack** (main's frame).
- The `int` they point to is on the **heap** (from malloc).

### Step-by-step

| Step | Code | a (stack) | b (stack) | Heap block |
|------|------|-----------|-----------|------------|
| 1 | a = malloc(...) | 0xH1 | uninitialized | allocated, garbage |
| 2 | *a = 10 | 0xH1 | uninitialized | 10 |
| 3 | b = a | 0xH1 | 0xH1 | 10 |
| 4 | *b = 20 | 0xH1 | 0xH1 | 20 |
| 5 | free(a) | 0xH1 (dangling) | 0xH1 (dangling) | freed |

### Aliasing
- After step 3, `a` and `b` hold the same address, so they are aliases.
- `*b = 20` changes what `*a` reads.
- `free(a)` does not set `a` to NULL, so both `a` and `b` dangle afterwards.

### Lifetimes
- `a`, `b`: from the start of main until main returns.
- Heap block: from malloc until free(a).

## 3. heap_example.c

- `arr` is a pointer on the stack; the 3 ints are one heap block of 12 bytes.
- `i` is a stack variable.
- The heap block lives from malloc until free(arr).

## 4. AI explanation that was wrong

**AI claim:** After `free(a)`, the pointer `a` is set to NULL, so `b` is
protected and still points to valid data.

**Why it is wrong:**
1. `free(a)` releases the heap block but does not modify the pointer
   variable `a`. It still holds the same address as before.
2. `b` holds the same address as `a` (they are aliases), so it points to
   freed memory too. Both `a` and `b` are dangling.

**Correction:** After `free(a)`, both `a` and `b` are dangling pointers.
The heap block no longer belongs to the program. To be safe, set both to
NULL after freeing: `a = NULL; b = NULL;`.

**Verification:** I added `printf("%d\n", *b);` after `free(a);` and ran
`valgrind ./test_dangling`. Valgrind reported:

    Invalid read of size 4
       at 0x109202: main (test_dangling.c:17)
     Address 0x4a8c040 is 0 bytes inside a block of size 4 free'd
       at free (vgpreload_memcheck-amd64-linux.so)
       by main (test_dangling.c:16)
     Block was alloc'd at
       at malloc (vgpreload_memcheck-amd64-linux.so)
       by main (test_dangling.c:9)


The program printed `20` anyway because the freed memory had not been
overwritten yet. This shows the bug is silent without a tool like Valgrind.
