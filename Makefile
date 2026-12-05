.PHONY =\
sync_exam_docs\
targets

SHELL := /bin/bash

sync_exam_docs:
	@rsync system_design/projektdokumentation.pdf exam_relevant_docs/projektdokumentation.pdf && echo 'sync Projektdokumentation successful'
	@rsync system_design/anforderungsdokument.pdf exam_relevant_docs/anforderungsdokument.pdf && echo 'sync Anforderungsdokument successful'

activate_idf:
	@source /home/henri-32/esp/esp-idf/export.sh

targets:
	@cat mk/targets.txt

