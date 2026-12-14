.DEFAULT_GOAL := all
RUNNABLE_ARCS := 01-first-programs 02-numbers-and-input 03-decisions 04-loops 05-functions

.PHONY: all clean fclean

all clean fclean:
	@status=0; for arc in $(RUNNABLE_ARCS); do \
		$(MAKE) --no-print-directory -C courses/c/$$arc $@ || status=1; \
	done; exit $$status
