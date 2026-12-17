# meowFlute's CBMC Examples

## Overview

This repo is a scratch space for learning. I've ordered a few textbooks through interlibrary loan, and want to explore the ideas of C bounded model checking over Christmas 2026.

### Learning Outcomes

#### Stated Goals Before I Started
The main goals here are to understang:
- How is AWS and FreeRTOS using cbmc in their CI/CD pipelines in production to **prove** their code?
    - what are they proving?
    - what are they not proving?
    - what form do their final proofs take (including dashboards etc. to interpret results quickly)
- In the case of a significant code refactoring (i.e. from model-based design aka MBD to hand-coded C), how can I used CBMC to **prove** the functional equivalence of the refactored code for every possible input and output?
    - Is it possible to be certain enough of their equivalence to be certain all the same behavior exists? (good or bad, bugs and all?)
    - Does it matter or make a difference when the C code is being compiled for a specific target?

#### Retrospective of Goals After Finishing `uav`
I think my main goals were certainly completed. 
- I'm familiar enough with the format standardized by AWS that I can replicate and benefit from it
- It is possible to prove a refactor exactly like I wanted to

Now I'd like to explore the mathematical foundations further and prep a fork of the `cbmc` code for a pull request. During this process I ended up coming up with some changes to that repo that appear to be beneficial
to the state of the art (not that I claim to be up to speed on the state of the art)

#### Mathematical Foundations
I'm going to deep dive this first in a markdown file then in a LaTeX file --> PDF (for the formulas and such) in `doc/foundations` -- not done yet

## Disclaimer
None of this code is necessarily "done" -- I plan to basially abandon this repo without finishing it when I'm satisfied I understand what I set out to understand and then leave it here as a reminder with notes in the markdown files. Use it at your own risk.

That being said, the blinky blinks, the UAV flies, etc.

## Tools Used

The main thing I don't want to do with this project is spend any money, so I plan to only use FOSS tools for things like MBD. This
means that I won't be using MathWorks products at all. Some FOSS tools are good enough to get me a simple simulation of something like
a throttle body, generate ugly C code that no software developer would ever want to read or maintain, then I'll refactor it to something
that is approaching MISRA compliant, and following some free/open standard like BARR-C:2018.

### CBMC-related Tools

I followed the guide [here](https://model-checking.github.io/cbmc-training/installation.html) which suggested on Ubuntu I install the following:
- `cbmc`: the main attraction! (I happen to be on version 6.6.0)
- `litani`: I'm on the latest version (1.29.0) of what is known as the ["AWS Build Accumulator"](https://github.com/awslabs/aws-build-accumulator) (a dashboard system AWS's CI/CD pipeline uses I'm assuming which could help visualize cbmc results? we'll see)
- `cbmc-viewer` and `cbmc-starter-kit`: I grabbed both of these from pip. ["CBMC Viewer is a tool that scans the output of CBMC and produces a browsable summary of its findings."](https://pypi.org/project/cbmc-viewer/) and the starter kit [seems to be an initialization tool based on this overview](https://model-checking.github.io/cbmc-training/starter-kit/overview/index.html)
- `universal-ctags`: I have used this to write c programs and make them searchable in `vim` off and on for years. Very nice when you need it. The installation documentation linked above says "The installation of ctags is optional, but without ctags, cbmc-viewer will fail to link some symbols appearing in error traces to their definitions in the source code. The ctags tool has a long history. The original ctags was replaced by exuberant ctags which was replaced by universal ctags. Any version will work better than none, but we recommend universal ctags."
- `cadical`: I experimented with results of different SAT solvers (this one and the built-in MiniSAT)

I hope to become intamitely familiar with all of the above!

### AI use

AI was used in development of most of this repo. The idea behind it was exploring how cbmc can be used to create better guardrails and 
steering mechanisms for LLMs, so it shouldn't be surprising. The models are based on projects that I've already completed, so there isn't
a lot of value in me porting them to X2C, generating ugly code, and then porting that to nice-looking hand code.

### Free MBD Tools Used for MBD model design and C generation

For this project I'm using: 
- `X2C Free 6.6, build 4297, from July 2026`: which based on it's getting started docs is built for SciLab 6.1.1
- `SciLab 6.1.1`: installed from a tarball (a bit old but that's what the X2C Free said to use so whatever)
- `gtkwave`: I just used this one to view .vcd files that are output from simulator runs

### Style and Formatting Tools

I tend to use the default-ish Microsoft style in `clang-format` when I want to format projects, along with `snake_case_naming`.

I'll leave behind the necessary files to interpret that too in the `doc/` folder

## Subfolder Descriptions

In this repo I'll have a few folders, each of which will carry a detailed README.md. 
- `doc/`: Central spot for a few subfolders of general documentation like clang-format file(s) and notes on intended hand-coded c style and such
- `doc/notes`: I'll put some notes as I study cbmc's documentation. Not really for any reason other than transcribing helps me think and process things. Might never look in here again
- `mbd/blinky/`: The X2C Blinky Arduino Due example generated in blinky example to get started before in
- `mbd/uav/`: This is a tweaked autopilot controller project from [the book by BYU professors Randy Beard and Tim McLain *Small Unmanned Aircraft: Theory and Practice*](https://github.com/byu-magicc/mavsim_public)
- `model/blinky/`: This is a model that the compiled code for the blinky examples can run on
- `model/uav/`: This is a tweaked physics simulator project from [the book by BYU professors Randy Beard and Tim McLain *Small Unmanned Aircraft: Theory and Practice*](https://github.com/byu-magicc/mavsim_public)
- `hand-code/blinky/`: Hand code conversion of the Blinky Arduino Due
- `hand-code/uav/`: Hand code conversion of the 32-bit floating point autopilot module in `mbd/uav/`
- `test/cbmc/`: Proofs of mbd to hand code equivalence (and hand code superiority due to fixes pointed out by `cbmc` during refactor)
- `test/mutation/`: These intentionally break small edge cases in the proofs to make sure he proofs don't just pass no matter what, for example by turning a `>` symbol into a `>=` symbol in the proof
- `test/uav_diff/`: This is a fuzzing module created as a sanity check for the `uav` mbd vs. hand code. The proofs suggest you should be able to start with any state and inputs and get the same outputs, this does so with random numbers for 2,000,000 steps
