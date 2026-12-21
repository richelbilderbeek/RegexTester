# Tests all classes and dialogs, used to measure the code coverage
include(RegexTesterDesktop.pro)
SOURCES -= qtmain.cpp
SOURCES += regextester_all_test.cpp regextesterconsole.cpp
HEADERS += regextesterconsole.h
LIBS += -lboost_program_options
