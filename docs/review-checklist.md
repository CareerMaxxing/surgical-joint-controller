# Review checklist

Tick every line before a change is merged. If someone else reviews, they use the same list.

- [ ] The change does one thing and links to its ticket (T-xxx).
- [ ] It builds with no warnings (warnings are errors in this project).
- [ ] New or changed behaviour has a test, and the test failed before the change.
- [ ] All tests and the static analysis pass locally and in CI.
- [ ] Any new requirement or hazard is added to `requirements.md` or `hazards.md` and to `traceability.md`.
- [ ] Names and comments say why, not just what.
- [ ] No magic numbers: limits and constants are named, with units.
- [ ] The README or docs are updated if behaviour a reader would see has changed.
