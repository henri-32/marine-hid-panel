.PHONY =\
sync_exam_docs\
targets


sync_exam_docs:
	@rsync system_design/projektdokumentation.pdf exam_relevant_docs/projektdokumentation.pdf && echo 'sync Projektdokumentation successful'
	@rsync system_design/anforderungsdokument.pdf exam_relevant_docs/anforderungsdokument.pdf && echo 'sync Anforderungsdokument successful'

targets:
	@cat mk/targets.txt

