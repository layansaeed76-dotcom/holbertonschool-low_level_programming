# Valgrind Analysis

Program: programs/valgrind_bugs.c

Command: valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./valgrind_bugs

Result: ERROR SUMMARY: 4 errors from 4 contexts.

## Issue 1: Invalid write (heap buffer overflow)
- **Valgrind message:** Invalid write of size 4, 0 bytes after a block of size 12 alloc'd
- **Where:** the write is at line 25 (arr[3] = 99); the block was malloc'd at line 22
- **Type of error:** heap buffer overflow (out-of-bounds write)
- **Memory object:** the 12-byte heap block from malloc(3 * sizeof(int)), pointed to by `arr`
- **Cause:** a block of 3 ints has valid indexes 0 to 2. Index 3 is the first byte after the block, so the write lands outside it.
- **Lifetime/misuse:** the block is still alive, but the access is outside its bounds.
- **Fix:** write to arr[2] at most, or allocate 4 ints.

## Issue 2: Use of uninitialized memory
- **Valgrind message:** Conditional jump or move depends on uninitialised value(s)
- **Where:** read at line 30 (if (*uninit > 0)); the block was malloc'd at line 27
- **Type of error:** use of uninitialized memory
- **Memory object:** the 4-byte heap block pointed to by `uninit`
- **Cause:** malloc does not set memory to 0, so *uninit holds garbage and the if statement depends on that garbage value.
- **Lifetime/misuse:** the block is alive, but it was read before any value was written to it.
- **Fix:** write *uninit = 0 right after malloc, or use calloc.

## Issue 3: Use-after-free
- **Valgrind message:** Invalid read of size 4, inside a block of size 4 free'd
- **Where:** read at line 38 (printf of *freed); freed at line 37; malloc'd at line 33
- **Type of error:** use-after-free (dangling pointer read)
- **Memory object:** the 4-byte heap block pointed to by `freed`
- **Cause:** free(freed) ended the lifetime of the block, but the pointer still holds the old address and line 38 reads through it. free does not change the pointer variable.
- **Lifetime/misuse:** the block's lifetime ended at line 37, and the read at line 38 is outside that lifetime.
- **Fix:** do not read after free, and set freed = NULL after free.

## Issue 4: Memory leak (lost ownership)
- **Valgrind message:** 40 bytes in 1 blocks are definitely lost
- **Where:** malloc at line 16; the only pointer to the block is overwritten at line 20 (leak = NULL)
- **Type of error:** leak due to lost ownership
- **Memory object:** the 40-byte block from malloc(10 * sizeof(int)), first pointed to by `leak`
- **Cause:** line 20 overwrites the only pointer to the block, so the program can never call free on it.
- **Lifetime/misuse:** the block lives until the process exits, because nothing can free it.
- **Fix:** call free(leak) before leak = NULL.

## AI explanation that was wrong
**AI claim:** "The 40 bytes are still reachable because the program exits normally."

**Why it is incorrect:** Valgrind reports definitely lost, not still reachable. At exit no pointer to the block exists, because line 20 sets leak to NULL and that was the only pointer to the 40-byte block from line 16. Still reachable would mean some pointer still holds the block address at exit, and the code shows none does.

**Verification:** The LEAK SUMMARY shows definitely lost 40 bytes in 1 blocks and still reachable 0 bytes in 0 blocks, which matches my reading of the code.
