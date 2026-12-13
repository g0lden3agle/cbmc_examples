# meowFlute's CBMC Examples

## Overview

This repo is a scratch space for learning. I've ordered a few textbooks through interlibrary loan, and want to explore the ideas of C bounded model checking over Christmas.

### Learning Outcomes

The main goals here are to understang:
- How is AWS and FreeRTOS using cbmc in their CI/CD pipelines in production to **prove** their code?
    - what are they proving?
    - what are they not proving?
    - what form do their final proofs take (including dashboards etc. to interpret results quickly)
- In the case of a significant code refactoring (i.e. from model-based design aka MBD to hand-coded C), how can I used CBMC to **prove** the functional equivalence of the refactored code for every possible input and output?
    - Is it possible to be certain enough of their equivalence to be certain all the same behavior exists? (good or bad, bugs and all?)
    - Does it matter or make a difference when the C code is being compiled for a specific target?

## Disclaimer

None of this code is necessarily "done" -- I plan to basially abandon this repo without finishing it when I'm satisfied I understand what I set out to understand and then leave it here as a reminder with notes in the markdown files.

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

I hope to become intamitely familiar with all of the above!

### AI use

I feel like the biggest elephant in the room with any project like this these days is "what parts did you use AI for?" -- allow me to digress on that topic:

#### Where do I approve of AI use? Why?

AI is really good at getting a working example of something with no thought. It is really bad at helping you learn. Allow me to illustrate where that might be of value in this project with a story: 

> One year during COVID I decided to grow 80 square feet of wheat in my back yard, cut it down when
> white are ready to harvest, and then I threshed and winnowed it by hand, ground and sifted it into flour and bran, and then baked a loaf
> of bread with it. It was amazing for two reasons: 
> 1. My loaf of bread kind of objectively sucked. I did just about every stage sub-optimally. Grew bad wheat, did a bad job threshing it, did a bad job grinding it, and did a bad job baking it.
> 2. I loved the entire process. It wasn't about the loaf of bread at the end or impressing anyone on the internet. I learned and saw things for myself that I never would have otherwise, and I'm better for it.

So in a nutshell, I approve of AI use only where the experience of making from scratch doesn't add value to what I want to do with learning about `cbmc`:
- building up a couple of mbd examples
- the blinky and throttle models, 
- the simulator boards to test and run things,
- etc.

#### Where do I not approve of AI use?

From the above you might guess that I don't want to use it in planning the repo (this README was written by me), and in exploring with CBMC and hand-code conversion.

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
- `mbd/throttle-control/`: This will be the model-based generated c of the controller of the throttle body model
- `model/throttle/`: This is the model of the throttle that can run with either the generated C as the controller, the model of the controller, or the hand-coded C of the controller
- `model/blinky/`: This is a model that the compiled code for the blinky examples can run on
- `hand-code/blinky/`: Hand code conversion of the Blinky Arduino Due
- `hand-code/throttle-control/`: This is the output of this project mostly. Hand code example of the throttle body controller, following the style documented in `doc/` BUT functionally identical for every possible input and output to the generated model code

