COURSE ?= c-foundations

.PHONY: verify export clean fclean

verify:
	@PYTHONDONTWRITEBYTECODE=1 python3 tools/verify-course.py

export:
	@PYTHONDONTWRITEBYTECODE=1 python3 tools/export-course.py $(COURSE)

clean fclean:
	@$(MAKE) --no-print-directory -C courses/$(COURSE)/student $@
