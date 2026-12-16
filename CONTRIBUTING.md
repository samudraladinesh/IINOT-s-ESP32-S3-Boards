# Contributing

Thanks for testing a board and/or improving these docs. A few ways to help:

## Reporting test results

Use the **Test Report** issue template (Issues → New Issue → Test Report). It's structured (board batch/serial, which test, pass/fail, measurements, photos) so results across all 10 boards stay comparable. Please don't fold test results into a general comment on an unrelated issue.

## Reporting a bug or hardware defect

Use the **Bug Report** issue template. Include what you expected, what happened, your Arduino IDE board settings (Board, USB CDC On Boot, USB Mode, Flash Size, PSRAM), and photos if it's a hardware/visual issue (e.g. a reversed LED, a cold solder joint).

## Fixing or improving the docs

The docs are plain Markdown under `/docs`, built with MkDocs. If you spot an error or want to improve an explanation:

1. Fork the repo.
2. Edit the relevant `.md` file under `docs/` (or the example `.ino` files under `examples/`).
3. Open a pull request describing what you changed and why (if it's a factual correction, say how you confirmed it — a schematic reference, a measurement, a datasheet citation).

Small clarity fixes (typos, broken links, formatting) are welcome without much ceremony. Anything that changes a stated pin number, voltage, or pass/fail criterion should say how you verified it, since this page is the thing other hobbyists will wire their boards against.

## Improving an example sketch

If you've got a cleaner or more robust version of one of the `/examples` sketches, open a PR. Keep each example minimal and focused on demonstrating one thing clearly — these are meant to be a starting point to copy from, not a complete application.

## Code of conduct

Be kind, assume good faith, and keep feedback focused on the work rather than the person. This is a small hobbyist project — a little patience goes a long way.
