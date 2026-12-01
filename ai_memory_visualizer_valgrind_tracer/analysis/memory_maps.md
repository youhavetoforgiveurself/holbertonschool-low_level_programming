Memory Maps
I went through stack_example.c and aliasing_example.c, then also checked heap_example.c to understand the heap part better. I used AI to help lay out the memory maps, but I checked what it said against the C code because a pointer can still have an address even when the memory is no longer valid.

These diagrams are just showing which variable points where. I used H for a heap address instead of making up real addresses, since the addresses can change every time the program runs.
1. stack_example.c
This one is about recursion and how each function call gets its own local variables.

main() calls walk_stack(0, 3). Each walk_stack() call has a marker equal to depth * 10, so the values are 0, 10, 20, and 30. The calls go down to depth 3, then return in reverse order.

The program also calls dump_frame() at the start and end of every depth. Inside that function, local_int is 100 + depth, local_buf is a 16-character array, and p_local points to local_int.
At the first call
STACK
+----------------------------------+
| dump_frame("enter", 0)           |
| local_int = 100                  |
| local_buf = "A" (16-byte array) |
| p_local ---> local_int          |
+----------------------------------+
| walk_stack(0, 3)                 |
| marker = 0                       |
+----------------------------------+
| main()                           |
+----------------------------------+

HEAP: nothing allocated
Only the first two bytes of local_buf get assigned ('A' and \0). The other bytes aren't given values by the code.
At the deepest call
STACK (most recent call on top)
+----------------------------------+
| dump_frame("enter", 3)           |
| local_int = 103                 |
| local_buf starts with "D"       |
| p_local ---> local_int         |
+----------------------------------+
| walk_stack(3, 3): marker = 30   |
+----------------------------------+
| walk_stack(2, 3): marker = 20   |
+----------------------------------+
| walk_stack(1, 3): marker = 10   |
+----------------------------------+
| walk_stack(0, 3): marker = 0    |
+----------------------------------+
| main()                          |
+----------------------------------+

HEAP: nothing allocated
One detail I had to be careful with: the older walk_stack() calls are still active, but the older dump_frame("enter", ...) calls have already finished. They don't all stay on the stack at once.

When depth 3 finishes, its marker stops existing. Then depth 2 continues, then depth 1, then depth 0. Each dump_frame("exit", ...) is another function call with new local variables, even if the printed addresses look familiar.

So the important thing here is that local variables only exist during their own function call. p_local points to local_int while dump_frame() is running, but that pointer isn't returned or saved anywhere.
2. aliasing_example.c
This one helped me understand that two pointers do not mean two different allocations.

make_numbers(5) uses malloc() to create space for five integers. It fills the array with 0, 11, 22, 33, 44 and returns the pointer. The local variable arr goes away when the function returns, but the heap memory stays allocated.
After b = a
STACK (main)
+-------------------------+
| n = 5                   |
| a --------+             |
| b --------+             |
+-----------|-------------+
            |
            v
HEAP        H: [0, 11, 22, 33, 44]
Here a and b are different pointer variables, but they both store the same address H. Before the free, a[2] and b[2] both read 22 from the same array.
After free(a)
STACK (main)
+--------------------------+
| a = H  (dangling)        |
| b = H  (dangling)        |
+------------|-------------+
             X  can't access H anymore
             |
HEAP         H: FREED
free(a) frees the array, not just the variable named a. It also does not automatically set b to NULL.

The program then tries to read b[2], write 1234 into b[3], and read b[3] again. All of those accesses happen after the allocation was freed, so they're use-after-free. The read and write are invalid even if the program happens to print a number or doesn't crash.

This is not a double-free in the code shown. The allocation is freed once; the problem is using it afterward. The heap array should only be freed after its last use.
3. heap_example.c (extra example)
This program makes two people, Alice and Bob. person_new() uses malloc() twice for each person: once for the Person structure and once for a separate copy of the name.
After both people are created
STACK (main)
  alice ----> Person { age = 30, name ----> "Alice" }
  bob ------> Person { age = 41, name ----> "Bob"   }

HEAP
  Alice's Person structure     allocated
  Alice's name (6 bytes)       allocated
  Bob's Person structure       allocated
  Bob's name (4 bytes)         allocated
The strings inside the heap are copies. The original string literals used when calling person_new() are separate and have static storage duration.
When the program cleans up
free(bob->name);       Bob's name is freed
free(bob);             Bob's structure is freed
person_free_partial(alice);
    free(alice);       Alice's structure is freed
    (Alice's name was NOT freed)
Alice's name still takes up heap memory, but the structure that held the pointer to it is already gone. The program has lost its way of freeing that string, so it leaks memory.

This showed me that freeing a structure does not also free everything its pointers refer to. If a structure owns separately allocated memory, that memory needs its own free() too. A similar leak can happen on some error paths because person_free_partial() only frees the structure.
4. Checking the AI explanation
One AI draft explanation I checked said:
After free(a), only a becomes invalid. b is a different pointer, so reading b[2] is still safe.

That is wrong. I checked the line b = a in aliasing_example.c. It copies the address, not the whole array. Both pointers lead to the same heap allocation. When free(a) runs, that allocation is gone for both pointers.

The corrected explanation is: a and b still exist as local variables in main(), but the array they pointed to has already been freed. The pointer variable being there does not mean the heap memory is still valid.

I also checked the recursion map. It's easy to draw every dump_frame() call as if it stays active, but that isn't what the code does. Each dump_frame() returns before walk_stack() goes deeper. Only the recursive walk_stack() calls stay active together.
What I learned
The stack and heap have different lifetimes. Local variables end when their function call finishes, while memory from malloc() stays allocated until it's freed. Copying a pointer doesn't copy the memory, and freeing one pointer's allocation affects every other pointer that refers to it.

I based these maps on stack_example.c, aliasing_example.c, and heap_example.c from the provided starter files. The drawings show the memory relationships, not exact addresses. For the aliasing example, any value read after free() is undefined behavior, so I wouldn't use its output as proof that the code is safe.
