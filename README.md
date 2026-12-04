# codexion

## Status
Early work. The argument parser is done (src/parse.c and src/parse_fields.c). It checks the 8 arguments: the count, the digits on the number arguments, the number limits, the zero rules, and the scheduler name. Bad input prints the argument name and the value. The heap has push and pop, with the sift-down helpers in heap_utils.c, and a small test in tmp/heaptest.c pushes 3, 1, 2 and pops them back as 1, 2, 3. init.c has the coder and dongle setup, and init_mutexes sets up the log and state mutexes plus each dongle's mutex and cond var. get_time in utils.c uses CLOCK_MONOTONIC. The dongle, coder, log and monitor files are still empty, so the simulation doesn't run yet.

To build, run make. The Makefile puts the object files in obj/. Use make clean to remove them, make fclean to remove them and the program, and make re to rebuild.