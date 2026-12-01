Valgrind Analysis
I used the same memory examples from the first task. This time I focused on what Valgrind is supposed to catch and which parts of the code actually cause the errors. I checked heap_example.c and aliasing_example.c because those are the two programs required for the memory tracer.

The notes below are based on the starter C code and my memory maps. The exact Valgrind messages need to be checked against my own run. I haven't pasted made-up addresses or log lines because those can change between runs.
1. heap_example.c - memory leak
This program creates Alice and Bob using person_new(). Each person needs two heap allocations: one for the Person structure and another for the copied name.
STACK (main)                    HEAP
alice -----------------------> Person { age = 30, name --+--> "Alice" }
bob -------------------------> Person { age = 41, name --+--> "Bob"   }
In person_new(), line 14 allocates the structure and line 21 allocates the name. These are separate blocks of memory. Freeing one does not free the other.

Bob is cleaned up correctly on lines 64-65:
free(bob->name);
free(bob);
Alice is different. Line 67 calls person_free_partial(alice), but that function only does free(p) on line 40. It never frees alice->name.
Before cleanup:  Alice structure --> Alice name (6 bytes)
After cleanup:   Alice structure FREED
                 Alice name STILL ALLOCATED, but its owner is gone
Error type: Memory leak, specifically an allocation that becomes definitely lost after the program exits. The leaked object is the six-byte copy of "Alice" (five letters and \0), not the Person structure itself. On the normal path, there are four allocations and three frees, leaving one allocation unfreed.

Cause: The cleanup function frees the outer structure but forgets the memory owned by its name pointer. The same partial-cleanup problem can affect a failure path after one person has already been created.

Valgrind lines to confirm in my run: definitely lost, the allocation stack leading to person_new() at line 21, and the leak summary. I should copy the short matching section from my actual heap_valgrind.log here before submission, rather than invent an address or PID.
2. aliasing_example.c - use-after-free
make_numbers(5) allocates an array of five integers and fills it with 0, 11, 22, 33, 44.

In main(), line 33 is:
b = a;
This does not create another array. It only copies the pointer value.
STACK (main)                         HEAP
 a ----+                             H: [0, 11, 22, 33, 44]
 b ----+---------------------------> same allocation H
At line 37, free(a) releases the one heap array. Both variables still exist in main(), but neither pointer can be used to access that freed allocation.
After free(a):
 a = H (dangling)     b = H (dangling)
                         |
                         X  H was freed
The program then accesses the freed array three times:
- Line 41: b[2] is an invalid read of an int from freed memory.
- Line 43: b[3] = 1234 is an invalid write of an int into freed memory.
- Line 44: b[3] is read again for printf, after the allocation has been freed.
Error type: Use-after-free. Valgrind's relevant categories are invalid read and invalid write. On the usual lab platform with a four-byte int, these are four-byte accesses. The exact number of reported messages can depend on the compiled executable and must be taken from the actual log.

The indexes 2 and 3 are inside the original five-element array. So the problem is not an out-of-bounds index. The problem is that the entire allocation has already been freed.

This is also not a double-free because the code only calls free(a) once. A crash is possible, but the program can also keep running and print a random-looking value. Neither outcome makes the access valid.

Valgrind lines to confirm in my run: Invalid read, Invalid write, the main() line numbers, and the notes showing the accessed block was already freed by line 37. I should copy only the relevant sections from aliasing_valgrind.log here before submission.
3. Uninitialized values and other warnings
I didn't find a source-level use of an uninitialized value in these two normal execution paths. In aliasing_example.c, every array element is assigned a number before the array is freed. The later invalid accesses are use-after-free, not proof of an uninitialized read.

The stack example from the first task only initializes the first two bytes of its 16-byte local buffer, but it doesn't read the unused bytes. Having unused uninitialized bytes is not the same thing as actually using an uninitialized value. The real Valgrind logs still need checking for any extra warnings.
4. Checking an AI explanation
One AI explanation from the earlier memory-map work said that after free(a), b should still be safe because it is a different pointer variable.

That is incorrect. The line b = a proves that a and b hold the same allocation address. free(a) releases the allocation, not just the pointer variable named a. So reading or writing through b afterward is still use-after-free.

Another distinction I checked was the heap leak. It would be misleading to say that Alice's whole structure leaked. The structure was freed; the separately allocated name was not. The code shows exactly which memory block was lost.

I didn't take the AI explanation as proof. I checked the assignments, the malloc() and free() calls, and the pointer assignments against the source code and the Task 0 memory maps.
5. What I learned
Valgrind messages make more sense when I follow the allocation itself. For the heap example, I can trace which malloc() is missing a matching free(). For the aliasing example, I can follow the same heap address through two pointer variables and see why both become dangling after one free().

The main thing is that an error message and its root cause are not always the same description. Invalid read tells me what the program tried to do; use-after-free explains why that read was invalid. Definitely lost tells me heap memory was left behind; missing cleanup of alice->name explains why.
Commands for capturing the final Valgrind evidence
Run from the starter repository's programs/ directory:
valgrind --tool=memcheck --leak-check=full --show-leak-kinds=all --track-origins=yes --log-file=heap_valgrind.log ./heap_example
valgrind --tool=memcheck --leak-check=full --show-leak-kinds=all --track-origins=yes --log-file=aliasing_valgrind.log ./aliasing_example
Keep the full logs locally. Only paste the short, relevant excerpts above and submit this Markdown file under analysis/.
