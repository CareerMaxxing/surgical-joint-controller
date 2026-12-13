# Project brief: what each stage is for

Read this before starting a stage. Each stage says what you are trying to achieve, why it matters in a real surgical-robot team, what to learn first, what you build, and how you know you are done. The short version of each pass test is also in `backlog.md`.

## The big picture

A surgical robot arm is a chain of joints. Each joint has an electric motor, and a small computer next to it runs a **controller**: many times a second it reads where the joint is, compares that with where it should be, and sets the motor voltage to close the gap.

In surgery, a joint that moves when it shouldn't can hurt the patient. So next to the controller sits a **safety monitor**: a separate piece of code that watches for anything wrong and stops the motor within one control cycle.

This project builds both for one joint, in C (the language most embedded medical software is written in), tests them in C and Python, writes the paperwork a medical-device company would need, and finally runs the same code on a real motor.

How the parts fit together once finished:

```
 Python planner (stage 5) ──UDP──▶ controller (stage 2) ──volts──▶ motor model (stage 1)
                                         ▲                             │ angle, speed
                                         └──── safety monitor (stage 3) ◀┘
 Python test tools (stage 4) drive all of this and write the test report.
 Stage 7 swaps the motor model for a real motor on a Raspberry Pi Pico 2.
```

Total: about 142 hours for the core. The hours are estimates.

## How to work on any stage

1. Pick the ticket in `backlog.md` and read its acceptance criteria.
2. Write a test that describes what the code should do. Run it and watch it **fail**.
3. Write the smallest code that makes it pass. Run all tests.
4. Tidy the code, run the tests again.
5. Go through `review-checklist.md`, then merge.

Steps 2–4 are called test-driven development. Stage 0b teaches it.

---

## Throughout: work like a team (5 h)

**Goal:** practise how software teams actually work, not just the coding.
**Why:** real teams plan work as tickets, work in two-week sprints, and merge code only after someone reviews it.
**What you do:** every piece of work is a ticket (T-xxx) with acceptance criteria. Plan sprints in a GitHub Project board. Merge only through pull requests, each checked against `review-checklist.md`. Ask a friend or an online forum to review some of them.
**Done when:** every merged change links to a ticket and a completed review list.

## Stage 0: kettle warm-up (14 h)

**Goal:** get used to every tool this project needs, on a smaller problem, before stage 1.
**Why:** you're familiar with programming and Python, though rusty; what's new is C and these specific tools. The exercises refresh the basics as they come up. Learning them by writing code against ready-made tests is faster than a general course.
**Where:** a separate practice project, `~/warmup-kettle`. You simulate an electric kettle and its thermostat in C, then drive, check, measure and report on it from Python. Its README lists seven exercises.
**Tools it covers:** C structs, pointers, `enum` and `switch`; Unity; CMake shared libraries; gcov and gcovr coverage; ctypes; pytest; NumPy; SciPy `solve_ivp`; python-control `step_info`; matplotlib; a requirements report built from test results.
**Done when:** all seven exercises pass (`ctest` and `pytest` green) and `python tools/report.py` shows 7 of 7 requirements passing.

## Stage 0b: learn test-first C (2 h)

**Goal:** write C the way safety-critical teams do: test first.
**Learn from:** James Grenning's free "Test-Driven Development" workshop, Embedded Online Conference 2023 (about 1 h 13 min; exercises run on his server).
**Done when:** you finish the workshop exercise test-first.
**In this repo:** look at `test/test_clamp.c` to see what a Unity test looks like.

## Stage 1: a motor in C (10 h)

**Goal:** simulate a real DC motor in C, so the controller has something to drive before you own any hardware.
**Why:** teams test control code against a model long before it touches a real robot. Every robot joint is a motor.
**The idea:** a motor turns voltage into torque; friction and inertia resist it. Each small time step (say 0.1 ms) you compute the new speed and angle from the old ones. This is called a time-stepped simulation.
**Numbers:** from the University of Michigan's Control Tutorials for MATLAB and Simulink, DC Motor Position: J = 3.2284×10⁻⁶ kg·m² (inertia), b = 3.5077×10⁻⁶ N·m·s (friction), K = 0.0274 (motor constant), R = 4 Ω, L = 2.75×10⁻⁶ H. Because L/R is about 0.7 µs, treat the current as instant; check that choice against a full model in Python.
**What you build:** `src/motor.c`, `src/motor.h`, `test/test_motor.c`, and a short Python script that runs the same model.
**Done when:** at 1 V the steady speed is within 1% of K·V ÷ (b·R + K²) ≈ 35.8 rad/s; the C and Python step responses agree; Unity tests pass.

## Stage 2: a position controller (12 h)

**Goal:** make the joint go to a commanded angle quickly and stay there.
**Why:** this is the core job of every joint controller.
**The idea:** a PID controller sets the voltage from the error (target minus actual): P reacts to the error now, I to the error built up over time, D to how fast the error is changing. The voltage is limited to what the driver can supply (`clamp()` from set-up), and "anti-windup" stops the I term growing while the voltage is limited.
**What you build:** `src/pid.c`, `src/pid.h` and tests, running at 1 kHz or faster.
**Done when:** for a 1-radian step: settles in under 0.040 s, overshoots under 16%, and has no steady-state error under a step disturbance. If the voltage limit makes that impossible, measure the trade-off and write it down.

## Stage 3: a safety monitor (15 h)

**Goal:** stop the joint safely when anything goes wrong.
**Why:** this is what makes the software "safety-critical", and it is what medical-device regulators look at hardest.
**The idea:** a state machine with four states: start-up, ready, running, fault. In running, every cycle it checks: joint limits, a speed limit, following error (too far from where it should be), a 10 ms watchdog (commands stopped arriving), and invalid commands (NaN or out of range). Any fault → motor to 0 V, stay in fault until someone resets it.
**What you build:** `src/safety.c`, `src/safety.h`, tests, and the first entries in `hazards.md` and `requirements.md`.
**Done when:** every hazard has a test proving the fault triggers within one control cycle, and `gcov` shows 100% statement coverage of the safety code.

## Stage 4: Python test tools (15 h)

**Goal:** test the whole C system from Python and produce a report.
**Why:** teams write their test tooling mostly in Python, and regulators want evidence that each requirement was tested.
**The idea:** build the C code as a shared library, call it from Python with `ctypes`, and write system tests with `pytest`: steps, disturbances, every fault. A script turns the results into a requirement-by-requirement report.
**What you build:** `tools/` (Python), a `pytest` suite, CI updated to run it. Python packages go in a project `.venv`, never installed globally.
**Done when:** one command runs all the C and Python tests; GitHub Actions passes; the report lists every requirement with its result.

## Stage 5: one joint under the simulated arm (8 h)

**Goal:** run your controller as one joint of a full robot arm.
**Why:** joint controllers never work alone; a planner sends them targets over a network.
**The idea:** your controller runs as its own program. A Python planner uses the kinematics from portfolio project 1 (the simulated UR5e arm) to work out that joint's targets along a short path, and sends them over UDP, a simple network protocol.
**Needs first:** project 1's forward kinematics working.
**Done when:** the joint's tracking error is reported with and without motor dynamics, and a fault stops the joint within one cycle.

## Stage 5b: learn the medical-software life cycle (6 h)

**Goal:** understand the rules medical-device software is built under.
**Learn from:** the IEC 62304 and risk-management modules of Yale's free Coursera course "Introduction to Medical Software".
**Done when:** you can explain IEC 62304's software safety classes (A, B, C) and where each of this project's documents fits in its life cycle.

## Stage 6: requirements, hazards and traceability (10 h)

**Goal:** write the documents a medical-device company would need for this code.
**Why:** in regulated work, code without traceable requirements and tests cannot ship.
**The idea:** every hazard (what could hurt someone) leads to a requirement (what the software must do about it), which leads to a test (proof it does it). That chain is called traceability.
**Follow:** FDA's free 2023 guidance "Content of Premarket Submissions for Device Software Functions" (IEC 62304 itself is a paid standard).
**What you fill in:** `requirements.md`, `hazards.md`, `traceability.md`, plus a verification report.
**Done when:** every requirement traces to at least one test, every hazard to a requirement, and a reader can follow one hazard from start to finish.

## Stage 7: real hardware, tested by hand, released (30 h)

**Goal:** run the same C code on a real motor, test it by hand, and release it like a product.
**Why:** real teams do manual tests on the robot from design through release, and record every result against a software version.
**Parts (about £25, from The Pi Hut, checked 8 Dec 2026):** Raspberry Pi Pico 2 (£4.80), Pimoroni micro metal gearmotor with encoder (£9.90), Pololu DRV8833 driver (£9.80–£10.60), plus breadboard, wires and battery pack.
**What you do:** write a manual test protocol first (steps and expected results), run it by hand, record pass or fail against the version, then tag a release with release notes and a list of third-party software.
**Done when:** every protocol step has a recorded result tied to a tagged version, and the step response and watchdog fault are reproduced on the board.

## Stage 8: investigate faults you didn't write (5 h)

**Goal:** practise finding bugs in code you don't already understand perfectly.
**Why:** a big part of the job is investigating reported issues.
**What you do:** ask someone (or a script that changes your code at random) to plant bugs. For each, write: symptom, how you found it, root cause, fix, and the test that now catches it.
**Done when:** three investigations are written up, each ending in a regression test that fails before the fix and passes after.

## Stage 9: make it readable to an employer (10 h)

**Goal:** someone who has never seen the project can understand it in five minutes.
**What you do:** finish the README for a hiring manager (goal, hardware, wiring photo, build steps, tests, results, known limits, what you wrote vs libraries), add an architecture diagram, measured control-loop timing on the Pico with test conditions, a 2-minute demo video, and a one-page summary for your CV.
**Done when:** a stranger can build it, run the tests and see the results from the README alone, and you can talk through every design choice in five minutes.

## Optional extensions (36 h, after the core)

- Fix or extend an existing open-source C project and get it through its maintainers' review (15 h).
- Grow stage 5 to six joints moving through a keyhole pivot (12 h).
- The rest of the relevant Yale modules: requirements, construction and testing (6 h).
- Two more fault investigations (3 h).

## What this project won't do

It won't make you an embedded engineer by itself, teach real-time operating systems or certified toolchains, or teach the IEC 62304 standard in full. It is a learning project, not medical-device software.
