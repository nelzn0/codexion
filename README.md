# codexion

## Status
Work in progress. The argument parser, the heap, the dongle logic and the init functions are done. Coders run in threads: compile, debug_and_refactor and start_thread are written, and main creates the threads, joins them and frees everything. The monitor (monitor.c) and the log (log.c) are still empty, so the sim never stops on its own yet and running it will hang on the join.

To build, run make. The Makefile puts the object files in obj/. Use make clean to remove them, make fclean to remove them and the program, and make re to rebuild.