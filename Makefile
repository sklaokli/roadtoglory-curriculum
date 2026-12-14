.DEFAULT_GOAL := all
RUNNABLE_ARCS := 01-first-programs 02-numbers-and-input

.PHONY: all clean fclean

all clean fclean:
	@status=0; for arc in $(RUNNABLE_ARCS); do \
		$(MAKE) --no-print-directory -C courses/c/$$arc $@ || status=1; \
	done; exit $$status
