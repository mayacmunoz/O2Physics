#!/bin/bash
export O2_LOGLEVEL=error
export FAIRMQ_LOG_SEVERITY=error
export ROOT_LOG_LEVEL=Error
export FAIRMQ_NO_PROGRESS=true

#OPTION="-b --configuration json://myMuonConfig.json --shm-segment-size 10000000000"
OPTION="-b --aod-file aodfileslist.txt --shm-segment-size 10000000000"

o2-analysistutorial-mm-my-example-task ${OPTION} \
| o2-analysis-fwdtrackextension ${OPTION} \
| o2-analysis-timestamp ${OPTION}

