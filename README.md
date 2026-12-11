# codexion

## Status
Work in progress. The argument parser, the heap, the dongle logic and the init functions are done. Coders run in threads and print their state: taking a dongle, compiling, debugging and refactoring. The monitor thread (monitor.c) checks for burnout and for the compile target, stops the sim, and prints the burnout line. The log goes through a mutex. Still to do: fix the Norm in log.c and main.c, and test the sample runs and the burnout timing.

To build, run make. The Makefile puts the object files in obj/. Use make clean to remove them, make fclean to remove them and the program, and make re to rebuild.