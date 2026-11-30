# codexion

## Status
Early work. The argument parser is done (src/parse.c and src/parse_fields.c). It checks the 8 arguments: the count, the digits on the number arguments, the number limits, the zero rules, and the scheduler name. Bad input prints the argument name and the value. main.c calls it with the t_args struct. The dongle struct is in the header. The heap, init, dongle, coder, log and monitor files are still empty, and the Makefile is empty, so the simulation doesn't run yet.