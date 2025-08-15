#!/bin/bash

source ~/.autotest.cfg

if ! source $AUTOTEST_HOME/bin/config
then
	exit 1
fi


if ! source $AUTOTEST_HOME/bin/db_queries
then
	exit 1
fi

sqlite3 $DBPATH "$AT_CREATE_QUEUE_TABLE;"
sqlite3 $DBPATH "$AT_CREATE_SORT_INDEX_OF_QUEUE_TABLE;"

sqlite3 $DBPATH "$AT_CREATE_RESULT_TABLE;"
sqlite3 $DBPATH "$AT_CREATE_RESULT_INDEX_OF_RESULT_TABLE;"




