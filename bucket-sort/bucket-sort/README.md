# Bucket Sort (Linked List Buckets)

A C implementation of bucket sort for strings, using linked lists for each bucket and insertion sort to keep each bucket ordered as items are added.

## How it works

- Buckets are defined by alphabetical ranges passed in as command-line arguments (must be given in sorted order)
- Words are read line-by-line from stdin, split on spaces
- Each word is routed to the correct bucket based on where it falls alphabetically, then inserted in sorted position within that bucket's linked list
- After each line, the current state of all non-empty buckets is printed

## Build & run

```bash
make
./bucketsort apple mango zebra
```
Then type lines of words at the prompt — each word gets sorted into the `apple`, `mango`, or `zebra` bucket depending on where it falls alphabetically.

## Files

- `bucketsort.c` — bucket structure, sorted linked-list insertion, main I/O loop
- `Makefile` — build configuration

## Notes

Manual memory management throughout (`malloc`/`free`, `strdup`) with cleanup on exit — no memory leaks on normal termination.
