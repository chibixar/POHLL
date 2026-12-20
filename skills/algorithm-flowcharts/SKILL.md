---
name: algorithm-flowcharts
description: Create or review programming flowcharts with bsuir-core using the student's approved construction and wording conventions.
---

# Algorithm flowcharts

Use for programming flowcharts, not numbered textual algorithms. Follow the current assignment and the student's instructions. In this project use Belarusian (`lang: "be"`) and the report's normal typeface for identifiers; do not use Typst backtick markup.

## Sources and algorithm

Before drawing, read the current `bsuir-core/src/block-schemes/construction-style.md`, `writing-style.md`, the constructors in `lib.typ`, and relevant examples: `tree-insertion.typ` and `product-menu.typ` for calls and comments, `loop-example.typ` and `continuation.typ` for loops and connectors. Paths are relative to the marketplace project root. The practice report `../studing-practice/main.typ` refers to the student's original `scheme1.svg` and `scheme2.svg` drawings. Current library constraints take precedence over old dimensions in a project drawing.

Read the whole method and related types, or the agreed design when implementation is unfinished. Trace inputs, outputs, state changes, conditions, iterations, calls and exceptional paths. Identify the method depicted. Ask about behavior that affects scope or has not been agreed; do not silently settle it. Distinguish existing code from provisional design in project notes, including unresolved signatures, ownership, return values, persistence and failure handling.

For this student's course project the instructor expects most substantive actions to be calls shown as predefined processes; ordinary process blocks are mainly for initial data and simple assignments. When implementation is unfinished, propose coherent helper functions as part of the design and document their purpose and provisional status. Their names and decomposition should be practical for future implementation; avoid claiming they already exist or creating wrappers solely to fill blocks. When implementation exists, match its actual calls and behavior and discuss any mismatch instead of inventing calls.

## Wording and detail

- Show the meaningful initialization, conditions, branches, iteration, operations, calls and result of the chosen method. Do not hide essential behavior in ellipses or copy whole source fragments.
- Start with an initial variables comment (`Ув.:`, `Пр.:`, `Вых.:`) attached to the first substantive block (never to the `Канец` terminal). Describe each variable with its meaning and type in the same style as the stepwise algorithms. Keep identifiers and types in the normal typeface and use the exact same identifiers inside action, loop, and decision blocks.
- For all loops, ALWAYS use paired GOST 19.701-90 loop-limit symbols (`loop-start` and `loop-end`), not a decision diamond with a manual back-arrow. Every loop must have its own distinct parameter matching the source code (e.g., `i`, `cat_line`, `id`, `rec_line`): start block `Цыкл з параметрам <param>\n<умова/дыяпазон>`, end block `Канец цыклу па <param>`.
- Per the assignment note, main algorithms chosen for flowcharts must NOT be trivial container add/delete/view methods (prefer multi-stage business logic such as `sorted` or `load_all`).
- Do not put redundant stage labels (e.g., «Этап 2») in side comments; keep comment text focused on what the block does.
- For calls use the predefined-process symbol and «ф. name()» followed by the purpose or result. Preserve actual names and case; identify the owning class in the block or an attached comment when needed. Explain important arguments and returns. Proposed function names must be recorded as provisional.
- Write conditions without question marks; label every outgoing branch next to its line and show all applicable paths. Keep pointer depth, types, bounds and data relationships consistent with the code or agreed draft. Use one language for prose.

## Layout and verification

- Plan the flow and every exit before placing nodes. Prefer a compact top-to-bottom main path and one common end. Put related nodes close enough to avoid excessive empty space and long lines, leaving room for labels, loops and comments. Do not stretch a scheme just to fill the page; select a suitable canvas and sheet, respecting reserved frame space.
- Respect the GOST aspect ratio `height = width / 2` for all standard blocks (`process`, `decision`, `predefined`, `loop-start`, `loop-end`: `2 * unit × unit`, e.g., `36 × 18 mm` on the A3 `10 × 11` grid; terminals `2 * unit × unit / 2`, e.g., `36 × 9 mm`). Keep blocks aligned to grid column centers without arbitrary horizontal offsets.
- **Strict top-input / bottom-output ports**: for every non-decision block (`process`, `predefined`, `loop-start`, `loop-end`, `terminal`), control-flow lines must enter ONLY from the top edge (`side: "top"`) and exit ONLY from the bottom edge (`side: "bottom"`). Never enter or exit any non-decision block from its left or right side. Only `decision` diamonds may use left/right vertices for outgoing labeled branches (`Так`/`Не`), while their input still enters strictly from the top vertex. Dashed comment leaders (not control-flow lines) may attach to left or right sides.
- Arrowheads are placed ONLY where a flow line enters a block — never where a line merges into another line at a T-junction. When multiple flows converge into any block (including every `loop-end` and the `Канец` terminal), merge all alternative/exception lines into the vertical trunk cleanly above the block so that ONLY ONE common arrow enters its top center without overlapping the arrowhead.
- Zone grid (`drawing-sheet`): flowcharts use `grid: true, grid-subrows: false` with thick axes (`1.2mm`), outward-only ticks (`tick-in: 0mm, tick-out: 2.5mm`), and axis ends padded by `tick-stroke / 2` so outer ticks meet the axes flush. Class diagrams use `grid: false`.
- Use library comment facilities: a solid open bracket and dashed attachment line, never a control-flow line, and never attach a comment to the `Канец` terminal. Do not add captions under appendix drawings when project rules prohibit them.
## Required second pass

After laying out the scheme, compile the complete report. Review the rendered pages as if seeing the drawing for the first time.

1. Count the connector symbols on each drawing. The marketplace limit is two symbols bearing the same letter, with one incoming and one outgoing transition. Follow every branch from its label to the destination, including both loop exits and error paths, and compare with the original algorithm.
2. Inspect the whole page for alignment and large empty gaps, then zoom in to check that text fits inside each shape, comments fit the text closely and sit clear of routes, and arrows and branch labels are unambiguous. Compare the data block with the legend line by line. Verify that each variable includes its type after its meaning and that the loop return arrows point into the correct junctions. Look for adjacent calls separated by a connector, routes that unnecessarily wrap around the drawing, and branches that could share a line.
3. Fix any issue found. Recompile and repeat these checks on the changed pages before handing off. Log provisional behavior in project notes. A clean build alone cannot establish that the drawing is legible or that it matches the algorithm.
