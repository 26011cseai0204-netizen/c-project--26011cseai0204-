# c-project--26011cseai0204-

C programming project repository containing a vendor unit-cost comparison tool.

## What It Does
`main.c` stores up to 100 vendor offers (`VendorOffer` struct), validates input, computes each offer's per-unit cost (`packPrice / unitsInPack`), filters by product name (case-insensitive), and sorts matches ascending by unit cost (ties broken alphabetically by vendor name) using `qsort` to mark the best deal.

## Input
Prompts interactively via `stdin`:
- Number of offers (`int` > 0, capped at `100`).
- Per offer: product name (non-empty, up to 29 chars), vendor name (non-empty, up to 29 chars), pack price (`float` >= `0.0`), units in pack (`int` > 0).
- Product name to compare (non-empty string, case-insensitive).

## Output
- Validation/retry messages for invalid or empty input, plus a cap notice if `n > 100`.
- `No offers found for "<query>".` if no match exists.
- Otherwise, a formatted table on `stdout` showing rank, vendor, price (2 decimals), units, unit cost (4 decimals), and `<-- BEST DEAL` on the lowest-unit-cost offer.

## Files
- `main.c` — main C source file

## Compile and Run
```bash
gcc -Wall -Wextra -std=c11 main.c -o main
./main
