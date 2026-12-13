# Surgical joint controller

A safety-checked controller for one joint of a surgical robot arm, written in C and tested in C and Python, documented the way medical-device software is.

> Status: set-up only. Nothing below "Set-up" has been built yet. Each section is filled in as its stage is finished.

## Goal

Drive one DC-motor joint to a commanded angle, and stop it safely within one control cycle when anything goes wrong: a joint limit, excess speed, a large following error, a missed command, or an invalid command.

## Start here

| File | What it tells you |
|---|---|
| `docs/project-brief.md` | The big picture, and for each stage: the goal, why it matters, what to learn first, what to build, and when it is done |
| `docs/backlog.md` | The to-do list: one ticket per piece of work, with its pass test |
| `docs/review-checklist.md` | What every change must pass before it is merged |
| `test/test_clamp.c` | The pattern every test file follows (commented line by line) |
| `CMakeLists.txt` | How the code is built; add each new file here |

## Stages

| Stage | What | Status |
|---|---|---|
| 0 | Warm-up: a kettle simulation in C and Python (separate practice project) | Not started |
| 0b | Test-first C (Grenning's TDD workshop) | Not started |
| 1 | DC motor model in C | Not started |
| 2 | Position controller (PID) | Not started |
| 3 | Safety monitor | Not started |
| 4 | Python test tools and CI | Not started |
| 5 | One joint under the simulated arm | Not started |
| 5b | Medical-software life cycle (IEC 62304, risk) | Not started |
| 6 | Requirements, hazards, traceability | Not started |
| 7 | Real hardware, manual test protocol, release | Not started |
| 8 | Fault investigations | Not started |
| 9 | This README finished for an employer | Not started |

The work is tracked as tickets in `docs/backlog.md`, and every change goes through the checklist in `docs/review-checklist.md`.

## Set-up

Needs Ubuntu (WSL is fine) with a C compiler, CMake and cppcheck:

```bash
sudo apt update && sudo apt install -y build-essential cmake cppcheck python3-venv
```

Build and run the tests:

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

CMake downloads the Unity test framework (v2.6.1, MIT licence) on the first build.

## Hardware

To be added in stage 7: Raspberry Pi Pico 2, micro metal gearmotor with encoder, DRV8833 driver. Wiring photo and diagram here.

## Results

To be added: step response, safety-fault timings, control-loop timing on the board, with the test conditions for each.

## Known limitations

To be added. This is a learning project, not medical-device software, and it is not developed under a certified quality system.

## What I wrote, and what came from elsewhere

| Part | Source |
|---|---|
| Unity test framework | ThrowTheSwitch/Unity, MIT licence |
| Motor parameters | University of Michigan, Control Tutorials for MATLAB and Simulink, DC Motor Position |
| `src/clamp.c` and its test | Set-up example written with an AI assistant, to check the toolchain works |
| Everything else | Me |

## Licence

To be decided (MIT suggested).
