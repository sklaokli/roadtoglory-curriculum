.DEFAULT_GOAL := all
MODULES := 01-first-programs 02-numbers-and-input 03-decisions 04-loops 05-functions

.PHONY: all compile clean fclean

all compile clean fclean:
	@status=0; for module in $(MODULES); do \
		$(MAKE) --no-print-directory -C modules/$$module $@ || status=1; \
	done; exit $$status
