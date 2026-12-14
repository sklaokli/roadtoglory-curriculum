.DEFAULT_GOAL := all

.PHONY: all test clean fclean

all test clean fclean:
	@$(MAKE) --no-print-directory -C courses/c/01-first-programs $@
