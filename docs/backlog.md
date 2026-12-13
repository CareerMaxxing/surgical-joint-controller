# Backlog

One ticket per piece of work. A ticket is done only when its acceptance criteria pass and its change has gone through `review-checklist.md`. Move tickets to GitHub Issues and a GitHub Project board once the repository is on GitHub.

| ID | Stage | Ticket | Acceptance criteria | Status |
|---|---|---|---|---|
| T-001 | Set-up | Toolchain works | `ctest` passes the 3 clamp tests on your machine | DONE |
| T-002 | Set-up | Repository on GitHub with CI | The `ci` workflow passes on GitHub | DONE |
| T-010 | 0 | Kettle warm-up (`~/warmup-kettle`) | All 7 exercises pass; `python tools/report.py` shows 7 of 7 requirements | To do |
| T-011 | 0b | Grenning TDD workshop | Workshop exercise finished test-first | To do |
| T-020 | 1 | Motor model in C | Steady speed at 1 V within 1% of K·V ÷ (b·R + K²) ≈ 35.8 rad/s; C and Python step responses agree | To do |
| T-030 | 2 | PID position controller | 1-rad step: settling < 0.040 s, overshoot < 16%, no steady-state error under a step disturbance, or the trade-off measured and written down | To do |
| T-040 | 3 | Safety monitor | Each hazard trips within one control cycle; 100% statement coverage of the safety code (gcov) | To do |
| T-050 | 4 | Python test tools | One command runs C and Python tests; report lists every requirement with its result | To do |
| T-060 | 5 | One joint under the arm | Tracking error reported with and without motor dynamics; a fault stops the joint within one cycle | To do |
| T-065 | 5b | Medical-software life cycle | Can explain IEC 62304 safety classes and where each project document fits | To do |
| T-070 | 6 | Requirements, hazards, traceability | Every requirement traces to a test, every hazard to a requirement | To do |
| T-080 | 7 | Hardware, manual protocol, release | Every protocol step recorded against a tagged version | To do |
| T-090 | 8 | Three fault investigations | Each ends in a regression test that fails before the fix and passes after | To do |
| T-100 | 9 | Employer-ready README | A stranger can build, test and read the results from the README alone | To do |
