# LowTierExecutable

This program is an executable that's sole purpose in life is to delete itself, NOW!

If you would like to try it yourself, try out the [latest release](https://github.com/Jetinat0r/LowTierExecutable/releases/latest).

## How Does It Work?

This program deletes itself by spawning a CMD instance that is commanded to delete the executable's path,
and completing execution before the CMD instruction executes so that Windows doesn't block it from deleting
(as Windows refuses to delete currently executing files).

## Compilation

This program can be compiled in 2 modes, UNICODE and ANSI (aka not Unicode).
In ANSI mode, not all valid filepaths will be recognized, and it is possible for program deletion to fail, so UNICODE is recommended.

If UNICODE is not available on the target machine, the program can be compiled by uncommenting the `#undef UNICODE` line at the top of `LowTierExecutable.cpp`.

Visual Studio: Open the .sln in VS, build from the dropdown or Ctrl+Shift+B, and find the executable in the Builds folder for your specified platform.

Other Options: Since it's such a simple program, other compilers should work just fine, so long as Windows.h can be found.
