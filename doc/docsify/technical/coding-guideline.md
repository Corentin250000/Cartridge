# GBDK Coding Guidelines (Practical Summary)

Source: https://gbdk.org/docs/api/docs_coding_guidelines.html#autotoc_md64

This document is a project-oriented summary of the GBDK coding guidelines, adapted for day-to-day Game Boy development in C with SDCC.

## 1. Learn C with Embedded Constraints

- Build strong C fundamentals first.
- Learn embedded C constraints: small RAM, small ROM, limited CPU, strict timing.
- Practice with Game Boy specific resources (Pan Docs and gbdev references) to understand hardware limits early.

## 2. Understand Hardware Behavior

- Know what the hardware does efficiently (tile/sprite workflows) and what is expensive.
- Be aware of memory accessibility windows, especially VRAM constraints depending on LCD mode.
- Design data flow around hardware, not around desktop programming habits.

## 3. Write Efficient C for GBDK + SDCC

### 3.1 Tools and Asset Export

- Prefer modern/maintained tooling for assets.
- Ensure generated arrays that are read-only are declared with `const`.
- Missing `const` on large data causes avoidable RAM usage, extra ROM initialization data, and slower builds.

### 3.2 VRAM Access

- Avoid reading from VRAM in gameplay logic when possible.
- VRAM reads can stall until access is allowed by current video mode.
- Keep working copies of needed state in general RAM and treat VRAM as a render target.
- **CAUTION**: stopping LCD operation (changing Bit 7 from 1 to 0) must be done during VBlank only. Disabling the display outside VBlank may damage the hardware by burning in a black horizontal line similar to the one seen when the Game Boy is turned off. Nintendo is reported to reject games that do not follow this rule.

### 3.3 Variables and Data Types

- Prefer 8-bit types when possible (`uint8_t`, `int8_t`) for speed and compactness.
- Prefer unsigned math unless signed values are actually required.
- Use explicit fixed-width types from `stdint.h`.
- Consider global/static locals for frequently used state to reduce stack pressure.
- Keep function argument counts small to limit stack overhead.
- Use `const` aggressively for immutable data (arrays, lookup tables, configuration blocks).

Pointer constness reminders:

- pointer to const: `const uint8_t *p;`
- const pointer: `uint8_t * const p = ...;`
- const pointer to const: `const uint8_t * const p = ...;`

### 3.4 Precompute and Lookup

- Precompute values that do not change at runtime.
- Use lookup tables in ROM (`const`) to trade tiny memory for faster runtime.
- In hot loops over structs, pointer-walk patterns are often cheaper than repeated indexing.

### 3.5 Interrupt-Sensitive Data

- If shared state is modified in both main code and ISR, protect updates in critical sections (`__critical { ... }`).
- Keep critical sections short.

### 3.6 Literals and Numeric Suffixes

- Use suffixes intentionally: `u`, `l`, `ul`.
- Be explicit about signedness in constants to avoid implicit conversion surprises.

### 3.7 Fixed Point over Floating Point

- Prefer fixed-point strategies for sub-pixel or fractional movement.
- Floating point is not the normal path in GBDK workflows; fixed-point is usually faster and smaller.

## 4. Code Structure Guidelines

- Do not include `.c` files from other `.c` files.
- Keep interfaces in headers and implementations in source files.
- Avoid blocking timing patterns (`delay()` in core loops).
- Prefer frame-based logic (counters/timers) and wait for frame boundaries with `vsync()`.
- Avoid recursion.
- Use `inline` only for short, hot functions where call overhead matters.

Arithmetic considerations:

- Multiplication, modulo, and division (non power-of-two) are expensive on this target.
- Power-of-two operations can often be rewritten as shifts and masks.
- Consider BCD helpers when decimal behavior is required.

## 5. GBDK API Usage Patterns

- Avoid `stdio.h` / `printf` unless needed (can consume tiles/resources and code size).
- Prefer tile/tilemap driven rendering over framebuffer-style drawing for performance.
- Avoid busy-wait input helpers that spin CPU continuously.
- Poll input with `joypad()` once per frame and gate on `vsync()` for efficient loops.

## 6. Toolchain and Optimization Workflow

- Profile and inspect generated assembly regularly.
- Compare alternate implementations in hot paths.
- Use SDCC optimization settings intentionally.
- For larger projects, high `--max-allocs-per-node` values can improve optimization outcomes.
- Keep SDCC/GBDK versions current and verify behavior when upgrading.

## 7. Signedness, Constants, and Overflow Safety

- Most warning-prone bugs come from mixed signed/unsigned expressions and implicit conversions.
- Use explicit unsigned constants (`127u`, `255u`) when targeting unsigned variables.
- Validate macro constants against destination type ranges.
- Treat compiler overflow warnings as design feedback, not noise.

## 8. Varargs and Char Promotion (Important)

- For vararg functions (`printf`, `sprintf`, etc.), cast arguments explicitly.
- Char and small integer handling can differ from desktop expectations depending on calling convention/settings.
- Explicit casts prevent incorrect output caused by implicit promotion/interpretation mismatches.

Example pattern:

```c
uint8_t v = 0x5A;
printf("%hx", (uint8_t)v);
```

## 9. When C Is Not Fast Enough

- Keep most code in C first; optimize hotspots only.
- For critical routines, assembly can be appropriate.
- Prefer full assembly routines instead of heavily mixing inline ASM and C in complex paths.
- In inline ASM, use reusable local labels carefully to avoid scope/label conflicts.
- Learn memory segments/areas and calling conventions (especially banked calls) before writing advanced ASM integrations.

## 10. Banked Call Mental Model

For banked functions, think in stages:

1. Caller pushes args and target bank/address setup.
2. Trampoline saves current bank and switches.
3. Callee executes with stack offset conventions.
4. Trampoline restores caller bank.
5. Caller resumes and cleans stack.

Understanding this flow helps debug hard crashes and calling-convention mismatches.

## Team Checklist (Recommended)

- Use explicit fixed-width integer types everywhere.
- Mark immutable data as `const`.
- Keep game loop frame-based (`vsync`/timers), avoid blocking delays.
- Minimize stack usage in hot code.
- Handle signedness explicitly in constants and expressions.
- Cast varargs arguments explicitly.
- Verify hotspots in generated ASM before micro-optimizing.
