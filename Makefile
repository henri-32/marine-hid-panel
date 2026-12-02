.PHONY =\
sync_exam_docs\
targets


sync_exam_docs:
	@rsync system_design/projektdokumentation.pdf exam_relevant_docs/projektdokumentation.pdf && echo 'sync successful'

targets:
	@cat mk/targets.txt

