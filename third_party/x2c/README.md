# X2C library sources (third-party)

The C sources of the X2C block libraries and of X2C's common controller code. The proofs in `test/cbmc/proofs`
compile the X2C-generated models in `mbd/*/generated` against them. With this copy, the proofs build from a clone of
this repository without an X2C installation.

- **Origin:** X2C Free by Linz Center of Mechatronics GmbH (LCM), https://x2c.lcm.at. The edition and version are in
  [VersionInfo.txt](VersionInfo.txt) (Edition=Free, Minor=6, Version=4297). The files are copied unchanged from the
  installation's `Controller/Common` and `Library/*/Controller/{src,inc}`, `.c` and `.h` files only. The installation's
  precompiled libraries, Scilab/Xcos blocks, Java tools and documentation are not included.
- **Licence:** every file carries LCM's copyright notice and the BSD 3-clause licence in its header; the text is in
  [LICENSE](LICENSE). The X2C licence terms (section 3.3.6) also allow the X2C standard libraries to be used under
  that BSD licence.
- **Using your own installation instead:** `make X2C_ROOT=/path/to/X2C ...` in a proof directory, or set `X2C_ROOT`
  in the environment.
